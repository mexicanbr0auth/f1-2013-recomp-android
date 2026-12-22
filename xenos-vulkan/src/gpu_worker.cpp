#include "xenos_vk/gpu_worker.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <thread>
#include <new>
#include <utility>

namespace xenos_vk {

GpuCommandWorker::GpuCommandWorker(PacketHandler type3_handler,
                                   size_t max_outstanding_batches,
                                   size_t max_batch_dwords,
                                   CompletionHandler completion_handler,
                                   ReadGpuDword read_gpu_dword,
                                   CommandProcessor::WriteGpuDword write_gpu_dword)
    : type3_handler_(std::move(type3_handler)),
      completion_handler_(std::move(completion_handler)),
      read_gpu_dword_(std::move(read_gpu_dword)),
      write_gpu_dword_(std::move(write_gpu_dword)),
      max_outstanding_batches_(max_outstanding_batches),
      max_batch_dwords_(max_batch_dwords),
      worker_([this] { run(); }) {}

GpuCommandWorker::~GpuCommandWorker() { shutdown(); }

bool GpuCommandWorker::submit(std::span<const uint32_t> dwords,
                              uint64_t& ticket, std::string& error) {
    if (dwords.empty() || dwords.size() > max_batch_dwords_) {
        error = "GPU command batch is empty or exceeds its configured bound";
        return false;
    }
    std::vector<uint32_t> snapshot;
    try {
        snapshot.assign(dwords.begin(), dwords.end());
    } catch (const std::bad_alloc&) {
        error = "could not allocate immutable GPU command snapshot";
        return false;
    }
    return enqueue(std::move(snapshot), ticket, error);
}

bool GpuCommandWorker::submit(std::vector<uint32_t>&& snapshot,
                              uint64_t& ticket, std::string& error) {
    if (snapshot.empty() || snapshot.size() > max_batch_dwords_) {
        error = "GPU command batch is empty or exceeds its configured bound";
        return false;
    }
    return enqueue(std::move(snapshot), ticket, error);
}

bool GpuCommandWorker::submit(std::vector<uint32_t>&& snapshot,
                              uint64_t& ticket, std::string& error,
                              TicketHandler after_fence) {
    if (snapshot.empty() || snapshot.size() > max_batch_dwords_) {
        error = "GPU command batch is empty or exceeds its configured bound";
        return false;
    }
    std::lock_guard lock(queue_mutex_);
    if (stopping_ || faulted_ || !max_outstanding_batches_ ||
        outstanding_batches_ >= max_outstanding_batches_ || !next_ticket_) {
        error = stopping_ ? "GPU command worker is stopped" : faulted_
            ? "GPU command worker is faulted: " + fault_error_
            : !next_ticket_ ? "GPU command ticket space exhausted"
                            : "GPU command queue is full";
        return false;
    }
    const uint64_t assigned_ticket = next_ticket_;
    try {
        Batch batch{};
        batch.ticket = assigned_ticket;
        batch.dwords = std::move(snapshot);
        batch.after_fence = std::move(after_fence);
        queue_.push_back(std::move(batch));
    } catch (const std::bad_alloc&) {
        error = "could not enqueue GPU command snapshot";
        return false;
    }
    ++next_ticket_;
    ticket = assigned_ticket;
    ++outstanding_batches_;
    queue_cv_.notify_one();
    return true;
}

bool GpuCommandWorker::submit_async(std::vector<uint32_t>&& snapshot,
                                    uint64_t& ticket, std::string& error,
                                    TicketHandler after_fence) {
    if (snapshot.empty() || snapshot.size() > max_batch_dwords_) {
        error = "GPU command batch is empty or exceeds its configured bound";
        return false;
    }
    std::lock_guard lock(queue_mutex_);
    if (stopping_ || faulted_ || !max_outstanding_batches_ ||
        outstanding_batches_ >= max_outstanding_batches_ || !next_ticket_) {
        error = stopping_ ? "GPU command worker is stopped" : faulted_
            ? "GPU command worker is faulted: " + fault_error_
            : !next_ticket_ ? "GPU command ticket space exhausted"
                            : "GPU command queue is full";
        return false;
    }
    const uint64_t assigned_ticket = next_ticket_;
    try {
        Batch batch{};
        batch.ticket = assigned_ticket;
        batch.dwords = std::move(snapshot);
        batch.after_fence = std::move(after_fence);
        batch.auto_collect = true;
        queue_.push_back(std::move(batch));
    } catch (const std::bad_alloc&) {
        error = "could not enqueue GPU command snapshot";
        return false;
    }
    ++next_ticket_;
    ticket = assigned_ticket;
    ++outstanding_batches_;
    queue_cv_.notify_one();
    return true;
}

size_t GpuCommandWorker::outstanding_batches() const {
    std::lock_guard lock(queue_mutex_);
    return outstanding_batches_;
}

bool GpuCommandWorker::wait_for_space(size_t max_outstanding) {
    std::unique_lock lock(queue_mutex_);
    completion_cv_.wait(lock, [&] {
        return stopping_ || faulted_ ||
               outstanding_batches_ < max_outstanding;
    });
    return !stopping_ && !faulted_;
}

bool GpuCommandWorker::submit_register_write(uint32_t index, uint32_t value,
                                              uint64_t& ticket,
                                              std::string& error,
                                              bool auto_collect) {
    if (index >= CommandProcessor::kRegisterCount) {
        error = "GPU register index is out of range";
        return false;
    }
    std::lock_guard lock(queue_mutex_);
    if (stopping_ || faulted_ || !max_outstanding_batches_ ||
        outstanding_batches_ >= max_outstanding_batches_ || !next_ticket_) {
        error = stopping_ ? "GPU command worker is stopped" : faulted_
            ? "GPU command worker is faulted: " + fault_error_
            : !next_ticket_ ? "GPU command ticket space exhausted"
                            : "GPU command queue is full";
        return false;
    }
    const uint64_t assigned_ticket = next_ticket_;
    try {
        Batch batch{};
        batch.ticket = assigned_ticket;
        batch.register_index = index;
        batch.register_value = value;
        batch.has_register_write = true;
        batch.auto_collect = auto_collect;
        queue_.push_back(std::move(batch));
    } catch (const std::bad_alloc&) {
        error = "could not enqueue GPU register write";
        return false;
    }
    ++next_ticket_;
    ticket = assigned_ticket;
    ++outstanding_batches_;
    queue_cv_.notify_one();
    return true;
}

bool GpuCommandWorker::enqueue(std::vector<uint32_t>&& snapshot,
                               uint64_t& ticket, std::string& error) {
    std::lock_guard lock(queue_mutex_);
    if (stopping_) {
        error = "GPU command worker is stopped";
        return false;
    }
    if (faulted_) {
        error = "GPU command worker is faulted: " + fault_error_;
        return false;
    }
    if (!max_outstanding_batches_ || outstanding_batches_ >= max_outstanding_batches_) {
        error = "GPU command queue is full";
        return false;
    }
    if (!next_ticket_) {
        error = "GPU command ticket space exhausted";
        return false;
    }
    const uint64_t assigned_ticket = next_ticket_;
    try {
        Batch batch{};
        batch.ticket = assigned_ticket;
        batch.dwords = std::move(snapshot);
        queue_.push_back(std::move(batch));
    } catch (const std::bad_alloc&) {
        error = "could not enqueue GPU command snapshot";
        return false;
    }
    ++next_ticket_;
    ticket = assigned_ticket;
    ++outstanding_batches_;
    queue_cv_.notify_one();
    return true;
}

WorkerCompletion GpuCommandWorker::wait(uint64_t ticket,
                                        std::chrono::milliseconds timeout) {
    std::unique_lock lock(queue_mutex_);
    if (!completion_cv_.wait_for(lock, timeout, [&] {
            return completions_.contains(ticket) ||
                   (stopping_ && outstanding_batches_ == 0);
        })) {
        return {WorkerStatus::timed_out, ticket, {}, "GPU completion wait timed out"};
    }
    auto it = completions_.find(ticket);
    if (it == completions_.end())
        return {WorkerStatus::stopped, ticket, {}, "worker stopped before ticket completed"};
    WorkerCompletion result = std::move(it->second);
    completions_.erase(it);
    --outstanding_batches_;
    completion_cv_.notify_all();
    return result;
}

bool GpuCommandWorker::read_register(uint32_t index, uint32_t& value) {
    if (index >= CommandProcessor::kRegisterCount) return false;
    std::lock_guard lock(processor_mutex_);
    value = processor_.read_register(index);
    return true;
}

void GpuCommandWorker::shutdown() {
    {
        std::lock_guard lock(queue_mutex_);
        if (stopping_) {
            // The joining thread below still has to collect the worker exactly once.
        } else {
            stopping_ = true;
            queue_cv_.notify_all();
            completion_cv_.notify_all();
        }
    }
    if (worker_.joinable()) worker_.join();
}

void GpuCommandWorker::run() {
    for (;;) {
        Batch batch{};
        std::string prior_fault;
        {
            std::unique_lock lock(queue_mutex_);
            queue_cv_.wait(lock, [&] { return stopping_ || !queue_.empty(); });
            if (queue_.empty() && stopping_) return;
            batch = std::move(queue_.front());
            queue_.pop_front();
            if (faulted_) prior_fault = fault_error_;
        }

        WorkerCompletion completion{};
        completion.ticket = batch.ticket;
        if (!prior_fault.empty()) {
            completion.status = WorkerStatus::failed;
            completion.error = "GPU command worker is faulted: " + prior_fault;
        } else {
            std::string callback_error;
            bool handler_threw = false;
            static const bool diag_timing =
                std::getenv("F1_DIAG_TIMING") != nullptr;
            static uint64_t t_process_ns = 0, t_completion_ns = 0,
                            t_after_ns = 0, batch_n = 0;
            const auto tw0 = std::chrono::steady_clock::now();
            // rodada31 frente B diag (F1_R31B_WORKER_DELAY_MS=N, so VM):
            // atrasa cada batch p/ reproduzir lag worker>produtor do
            // device (sink_resolve lento) e o backlog de segmento.
            static const int r31b_delay_ms = [] {
                const char* e = std::getenv("F1_R31B_WORKER_DELAY_MS");
                return e ? std::atoi(e) : 0;
            }();
            if (r31b_delay_ms > 0)
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(r31b_delay_ms));
            try {
                std::lock_guard lock(processor_mutex_);
                if (batch.has_register_write) {
                    completion.parse.code = processor_.write_register(
                        batch.register_index, batch.register_value)
                        ? ParseCode::complete : ParseCode::out_of_memory;
                } else {
                    completion.parse = processor_.process(batch.dwords, type3_handler_,
                                                          read_gpu_dword_,
                                                          write_gpu_dword_);
                }
            } catch (const std::exception& exception) {
                handler_threw = true;
                callback_error = exception.what();
            } catch (...) {
                handler_threw = true;
                callback_error = "unknown exception from PM4 packet handler";
            }
            const auto tw1 = std::chrono::steady_clock::now();
            if (handler_threw) {
                completion.status = WorkerStatus::failed;
                completion.error = "PM4 handler exception: " + callback_error;
            } else if (completion.parse.code == ParseCode::complete) {
                bool completed = true;
                if (!batch.has_register_write && completion_handler_) {
                    try {
                        completed = completion_handler_(callback_error);
                    } catch (const std::exception& exception) {
                        completed = false;
                        callback_error = exception.what();
                    } catch (...) {
                        completed = false;
                        callback_error = "unknown exception from GPU completion handler";
                    }
                }
                const auto tw2 = std::chrono::steady_clock::now();
                if (completed && batch.after_fence) {
                    try {
                        completed = batch.after_fence(callback_error);
                    } catch (const std::exception& exception) {
                        completed = false;
                        callback_error = exception.what();
                    } catch (...) {
                        completed = false;
                        callback_error = "unknown exception from ticket completion callback";
                    }
                }
                if (diag_timing) {
                    const auto tw3 = std::chrono::steady_clock::now();
                    auto ns = [](auto a, auto b) {
                        return uint64_t(std::chrono::duration_cast<
                            std::chrono::nanoseconds>(b - a).count());
                    };
                    t_process_ns += ns(tw0, tw1);
                    t_completion_ns += ns(tw1, tw2);
                    t_after_ns += ns(tw2, tw3);
                    if (++batch_n % 1000 == 0)
                        std::fprintf(stderr,
                            "DIAG_TIMING_WORKER batches=%llu process_ms=%llu "
                            "completion_ms=%llu after_fence_ms=%llu\n",
                            (unsigned long long)batch_n,
                            (unsigned long long)(t_process_ns / 1000000),
                            (unsigned long long)(t_completion_ns / 1000000),
                            (unsigned long long)(t_after_ns / 1000000));
                }
                if (completed) {
                    completion.status = WorkerStatus::completed;
                } else {
                    completion.status = WorkerStatus::failed;
                    completion.error = callback_error.empty()
                        ? "GPU batch completion callback failed"
                        : "GPU completion failure: " + callback_error;
                }
            } else {
                completion.status = WorkerStatus::failed;
                completion.error = "PM4 processing failed at header 0x";
                constexpr char digits[] = "0123456789abcdef";
                const uint32_t header = completion.parse.offending_header;
                for (int shift = 28; shift >= 0; shift -= 4)
                    completion.error.push_back(digits[(header >> shift) & 0xFu]);
                if (!completion.parse.error.empty())
                    completion.error += ": " + completion.parse.error;
            }
        }
        {
            std::lock_guard lock(queue_mutex_);
            if (completion.status == WorkerStatus::failed && !faulted_) {
                faulted_ = true;
                fault_error_ = completion.error;
            }
            if (batch.auto_collect) {
                if (completion.status == WorkerStatus::failed)
                    std::fprintf(stderr,
                        "PM4_ASYNC_BATCH_FAILED ticket=%llu error=%s\n",
                        (unsigned long long)completion.ticket,
                        completion.error.c_str());
                if (outstanding_batches_) --outstanding_batches_;
            } else {
                completions_.emplace(completion.ticket,
                                     std::move(completion));
            }
            completion_cv_.notify_all();
        }
    }
}

}  // namespace xenos_vk
