#pragma once

#include "xenos_vk/pm4.h"

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <mutex>
#include <span>
#include <string>
#include <thread>
#include <vector>

namespace xenos_vk {

enum class WorkerStatus : uint8_t { completed, timed_out, failed, stopped };

struct WorkerCompletion {
    WorkerStatus status{WorkerStatus::failed};
    uint64_t ticket{};
    ParseResult parse{};
    std::string error;
};

// A single GPU-side owner for PM4/register state. submit() copies the producer's
// immutable host-order snapshot before publishing it through the queue mutex;
// the worker never reads guest memory. Callers must serialize each guest ring's
// producer and submit only after its write pointer has been published.
class GpuCommandWorker {
public:
    using PacketHandler = CommandProcessor::PacketHandler;
    // If PM4 handlers enqueue asynchronous Vulkan work, this callback must
    // wait for the batch fence and return true only when that work completes.
    using CompletionHandler = std::function<bool(std::string& error)>;
    using TicketHandler = std::function<bool(std::string& error)>;
    using ReadGpuDword = CommandProcessor::ReadGpuDword;

    explicit GpuCommandWorker(PacketHandler type3_handler = {},
                              size_t max_outstanding_batches = 64,
                              size_t max_batch_dwords = 1u << 20,
                              CompletionHandler completion_handler = {},
                              ReadGpuDword read_gpu_dword = {},
                CommandProcessor::WriteGpuDword write_gpu_dword = {});
    ~GpuCommandWorker();
    GpuCommandWorker(const GpuCommandWorker&) = delete;
    GpuCommandWorker& operator=(const GpuCommandWorker&) = delete;

    bool submit(std::span<const uint32_t> dwords, uint64_t& ticket,
                std::string& error);
    bool submit(std::vector<uint32_t>&& snapshot, uint64_t& ticket,
                std::string& error);
    bool submit(std::vector<uint32_t>&& snapshot, uint64_t& ticket,
                std::string& error, TicketHandler after_fence);
    // rodada12: doorbell assincrono (modelo GPU real). O batch ja e
    // snapshot imutavel (ring+IB expandidos na submissao); conclusao e
    // auto-coletada pelo worker (sem wait do produtor), after_fence so
    // roda apos processar + fence Vulkan. Falha loga e faulta o worker:
    // proxima submissao retorna erro. Backpressure via wait_for_space().
    bool submit_async(std::vector<uint32_t>&& snapshot, uint64_t& ticket,
                      std::string& error, TicketHandler after_fence = {});
    bool submit_register_write(uint32_t index, uint32_t value,
                               uint64_t& ticket, std::string& error,
                               bool auto_collect = false);
    size_t outstanding_batches() const;
    // Espera outstanding < max_outstanding (ou stopping/faulted).
    // Retorna true se ha espaco e o worker nao faultou.
    bool wait_for_space(size_t max_outstanding);
    WorkerCompletion wait(uint64_t ticket,
                          std::chrono::milliseconds timeout);
    bool read_register(uint32_t index, uint32_t& value);
    void set_system_command_buffer_page(uint32_t physical) noexcept {
        processor_.set_system_command_buffer_page(physical);
    }
    // v193 integração: leitura p/ o PacketHandler, que já roda na worker
    // thread sob processor_mutex_ (run()). Não relocka: o chamador garante
    // que está dentro do handler. Fora dele, use read_register().
    uint32_t read_register_from_handler(uint32_t index) const noexcept {
        return processor_.read_register(index);
    }
    // Rodada53 frente B: bulk do handler (ver pm4.h).
    void read_registers_bulk_from_handler(
        std::span<const uint32_t> indices,
        std::span<uint32_t> out) const noexcept {
        processor_.read_registers_bulk(indices, out);
    }
    void shutdown();

private:
    struct Batch {
        uint64_t ticket;
        std::vector<uint32_t> dwords;
        uint32_t register_index{};
        uint32_t register_value{};
        bool has_register_write{};
        bool auto_collect{};
        TicketHandler after_fence;
    };
    bool enqueue(std::vector<uint32_t>&& snapshot, uint64_t& ticket,
                 std::string& error);
    void run();

    PacketHandler type3_handler_;
    CompletionHandler completion_handler_;
    ReadGpuDword read_gpu_dword_;
    CommandProcessor::WriteGpuDword write_gpu_dword_;
    const size_t max_outstanding_batches_;
    const size_t max_batch_dwords_;
    mutable std::mutex queue_mutex_;
    std::condition_variable queue_cv_;
    std::condition_variable completion_cv_;
    std::deque<Batch> queue_;
    std::map<uint64_t, WorkerCompletion> completions_;
    uint64_t next_ticket_{1};
    size_t outstanding_batches_{};
    bool stopping_{};
    bool faulted_{};
    std::string fault_error_;
    // v193 integração: recursivo p/ o handler poder reler registradores via
    // read_register() na mesma thread sem deadlock (o caminho preferido é
    // read_register_from_handler, sem lock nenhum).
    mutable std::recursive_mutex processor_mutex_;
    CommandProcessor processor_;
    std::thread worker_;
};

}  // namespace xenos_vk
