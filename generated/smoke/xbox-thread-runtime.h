#pragma once
#include "guest-arena.h"
#include "guest-virtual-memory.h"
#include "runtime-services.h"
#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <thread>

namespace f1_thread_runtime {
using Clock = runtime_services::Clock;
using WaitResult = runtime_services::WaitResult;

class Waitable {
public:
    virtual ~Waitable() = default;
    virtual WaitResult wait_until(Clock::time_point deadline, uint32_t waiter,
                                  uint32_t& status) = 0;
};

class EventObject final : public Waitable {
    runtime_services::Event event_;
public:
    EventObject(bool manual_reset, bool initially_signaled)
        : event_(manual_reset, initially_signaled) {}
    bool set() { return event_.set(); }
    bool reset() { return event_.reset(); }
    bool is_set() const { return event_.is_set(); }
    WaitResult wait_until(Clock::time_point deadline, uint32_t, uint32_t&) override {
        return event_.wait_until(deadline) ? WaitResult::ready : WaitResult::timeout;
    }
};

class SemaphoreObject final : public Waitable {
public:
    enum class ReleaseResult { released, invalid_adjustment, limit_exceeded };
private:
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    uint32_t count_;
    const uint32_t limit_;
public:
    SemaphoreObject(uint32_t count, uint32_t limit) : count_(count), limit_(limit) {}

    WaitResult wait_until(Clock::time_point deadline, uint32_t, uint32_t&) override {
        std::unique_lock lock(mutex_);
        if (!cv_.wait_until(lock, deadline, [this] { return count_ != 0; }))
            return WaitResult::timeout;
        --count_;
        return WaitResult::ready;
    }

    uint32_t count() const {
        std::lock_guard lock(mutex_);
        return count_;
    }
    ReleaseResult release(uint32_t adjustment, uint32_t& previous) {
        if (!adjustment) return ReleaseResult::invalid_adjustment;
        {
            std::lock_guard lock(mutex_);
            if (adjustment > limit_ - count_) return ReleaseResult::limit_exceeded;
            previous = count_;
            count_ += adjustment;
        }
        cv_.notify_all();
        return ReleaseResult::released;
    }
};

class NotifyListenerObject final : public Waitable {
public:
    struct Notification { uint32_t id; uint32_t data; };
private:
    const uint64_t mask_;
    const uint32_t max_version_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<Notification> notifications_;
public:
    NotifyListenerObject(uint64_t mask, uint32_t max_version)
        : mask_(mask), max_version_(max_version) {}

    uint64_t mask() const { return mask_; }

    bool enqueue(uint32_t id, uint32_t data) {
        const uint32_t mask_index = (id >> 25) & 0x3fu;
        const uint32_t version = (id >> 16) & 0x1ffu;
        if (!(mask_ & (uint64_t{1} << mask_index)) || version > max_version_)
            return false;
        {
            std::lock_guard lock(mutex_);
            notifications_.push_back({id, data});
        }
        cv_.notify_all();
        return true;
    }

    bool empty() const {
        std::lock_guard lock(mutex_);
        return notifications_.empty();
    }
    bool dequeue(uint32_t match_id, Notification& notification) {
        std::lock_guard lock(mutex_);
        auto it = notifications_.begin();
        if (match_id) {
            it = std::find_if(notifications_.begin(), notifications_.end(),
                [match_id](const Notification& item) { return item.id == match_id; });
            if (it == notifications_.end()) return false;
        } else if (it == notifications_.end()) {
            return false;
        }
        notification = *it;
        notifications_.erase(it);
        return true;
    }

    WaitResult wait_until(Clock::time_point deadline, uint32_t,
                          uint32_t&) override {
        std::unique_lock lock(mutex_);
        return cv_.wait_until(lock, deadline,
            [this] { return !notifications_.empty(); })
            ? WaitResult::ready : WaitResult::timeout;
    }
};

class MutantObject final : public Waitable {
    runtime_services::Mutant mutant_;
public:
    explicit MutantObject(uint32_t initial_owner = 0) : mutant_(initial_owner) {}
    WaitResult wait_until(Clock::time_point deadline, uint32_t waiter,
                          uint32_t& status) override {
        bool abandoned = false;
        const auto result = mutant_.acquire_until(waiter, deadline, abandoned);
        if (result == runtime_services::Mutant::AcquireResult::timeout)
            return WaitResult::timeout;
        if (result != runtime_services::Mutant::AcquireResult::acquired)
            return WaitResult::stopped;
        status = abandoned ? 0x00000080u : 0; // STATUS_ABANDONED_WAIT_0 / SUCCESS
        return WaitResult::ready;
    }
    bool release(uint32_t owner, uint32_t& previous) {
        return mutant_.release(owner, previous);
    }
    void abandon(uint32_t owner) { mutant_.abandon(owner); }
    void state(uint32_t& owner, uint32_t& recursion) const {
        mutant_.state(owner, recursion);
    }
};

struct ThreadServices {
    GuestArena& arena;
    GuestVirtualMemory& pages4k;
    uint8_t* guest_base;
    uint32_t tls_slots;
    uint32_t tls_data_size;
    uint32_t tls_raw_address;
    uint32_t tls_raw_size;
    uint32_t (*dispatch)(uint32_t address, PPCContext& context, uint8_t* guest_base);
    void (*thread_enter)(PPCContext* context, uint32_t thread_id);
    void (*thread_leave)();
};

class GuestThread final : public Waitable,
                          public std::enable_shared_from_this<GuestThread> {
    ThreadServices& services_;
    const uint32_t id_;
    const uint32_t stack_size_;
    const uint32_t xapi_startup_;
    const uint32_t start_address_;
    const uint32_t start_context_;
    const uint32_t initial_r4_;
    const uint32_t creation_flags_;
    const uint32_t thread_record_;
    const uint32_t pcr_record_;
    const uint32_t tls_record_;
    const uint32_t stack_reservation_;
    const uint64_t stack_reservation_size_;
    const uint32_t stack_limit_;
    const uint32_t stack_base_;
    PPCContext context_{};
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    uint32_t suspend_count_;
    uint32_t exit_status_ = 0x103; // STATUS_PENDING until completion
    bool running_ = false;
    bool parked_ = false;
    bool completed_ = false;
    bool terminate_requested_ = false;
    std::atomic<int32_t> base_priority_{0};
    std::atomic<uint32_t> affinity_mask_{1};
    std::atomic<uint32_t> current_cpu_{0};

    GuestThread(ThreadServices& services, uint32_t id, uint32_t stack_size,
                uint32_t xapi_startup, uint32_t start_address,
                uint32_t start_context, uint32_t creation_flags,
                uint32_t initial_r4, uint32_t thread_record,
                uint32_t pcr_record, uint32_t tls_record,
                uint32_t stack_reservation, uint64_t stack_reservation_size,
                uint32_t stack_limit, uint32_t stack_base)
        : services_(services), id_(id), stack_size_(stack_size),
          xapi_startup_(xapi_startup), start_address_(start_address),
          start_context_(start_context), initial_r4_(initial_r4),
          creation_flags_(creation_flags),
          thread_record_(thread_record), pcr_record_(pcr_record),
          tls_record_(tls_record), stack_reservation_(stack_reservation),
          stack_reservation_size_(stack_reservation_size), stack_limit_(stack_limit),
          stack_base_(stack_base), suspend_count_((creation_flags & 1u) ? 1u : 0u) {}

    static bool allocate_page(GuestVirtualMemory& pages, uint32_t& address) {
        const auto value = pages.reserve(0x1000, 0x1000);
        if (!value || !pages.commit(*value, 0x1000)) return false;
        address = *value;
        return true;
    }

    bool initialize_guest_state() {
        if (!services_.pages4k.commit(stack_limit_, stack_size_)) return false;
        if (services_.tls_raw_size > services_.tls_data_size ||
            services_.tls_data_size + uint64_t(services_.tls_slots) * 4 > 0x1000 ||
            (services_.tls_raw_size && !services_.arena.is_accessible(
                services_.tls_raw_address, services_.tls_raw_size, PROT_READ))) return false;
        if (services_.tls_data_size)
            std::memcpy(services_.arena.base() + tls_record_,
                        services_.arena.base() + services_.tls_raw_address,
                        services_.tls_raw_size);
        auto* memory = services_.arena.base();
        // The fields below are the KTHREAD/PCR values consumed by the title's
        // current startup path, using a distinct record set for every guest thread.
        guest_store32(memory + thread_record_ + 0x5c, stack_base_);
        guest_store32(memory + thread_record_ + 0x60, stack_limit_);
        guest_store32(memory + thread_record_ + 0x68, tls_record_);
        guest_store32(memory + thread_record_ + 0xB0, 0); // KTHREAD APC disable depth
        guest_store32(memory + thread_record_ + 0x14c, id_);
        guest_store32(memory + thread_record_ + 0x150, start_address_);
        guest_store32(memory + thread_record_ + 0x160, 0);
        guest_store32(memory + pcr_record_ + 0x00, tls_record_);
        guest_store32(memory + pcr_record_ + 0x30, pcr_record_);
        guest_store32(memory + pcr_record_ + 0x70, stack_base_);
        guest_store32(memory + pcr_record_ + 0x74, stack_limit_);
        guest_store32(memory + pcr_record_ + 0x100, thread_record_);
        memory[pcr_record_ + 0x10c] = 0;
        guest_store32(memory + pcr_record_ + 0x150, 0);
        context_.r1.u64 = uint64_t(stack_base_) - 32;
        context_.r13.u64 = pcr_record_;
        return true;
    }

    static void guest_store32(uint8_t* address, uint32_t value) {
        value = __builtin_bswap32(value);
        std::memcpy(address, &value, sizeof(value));
    }

    void run() {
        uint32_t result = 0;
        {
            std::unique_lock lock(mutex_);
            cv_.wait(lock, [&] { return suspend_count_ == 0 || terminate_requested_; });
            if (terminate_requested_) {
                completed_ = true;
                cv_.notify_all();
                const uint32_t status = exit_status_;
                lock.unlock();
                guest_store32(services_.arena.base() + thread_record_ + 4, 1);
                (void)status; // Exit status stays in the host waitable until its guest ABI field is verified.
                return;
            }
            running_ = true;
        }
        set_current(this);
        set_current_thread_id(id_);
        services_.thread_enter(&context_, id_);
        try {
            // XapiThreadStartup is a real guest trampoline: it performs the
            // title's TLS notifications and calls StartRoutine(StartContext).
            if (xapi_startup_) {
                context_.r3.u64 = start_address_;
                context_.r4.u64 = start_context_;
                result = services_.dispatch(xapi_startup_, context_, services_.guest_base);
            } else {
                context_.r3.u64 = start_context_;
                context_.r4.u64 = initial_r4_;
                result = services_.dispatch(start_address_, context_, services_.guest_base);
            }
            (void)result;
            result = uint32_t(context_.r3.u32);
        } catch (const ThreadTermination& termination) {
            result = termination.status;
        } catch (...) {
            result = 0xC0000005u; // STATUS_ACCESS_VIOLATION for host-side dispatch failure
        }
        services_.thread_leave();
        set_current(nullptr);
        set_current_thread_id(1);
        guest_store32(services_.arena.base() + thread_record_ + 4, 1);
        {
            std::lock_guard lock(mutex_);
            exit_status_ = result;
            completed_ = true;
            running_ = false;
            parked_ = false;
            cv_.notify_all();
        }
    }

public:
    struct ThreadTermination { uint32_t status; };

    static std::shared_ptr<GuestThread> create(ThreadServices& services, uint32_t id,
            uint32_t requested_stack_size, uint32_t xapi_startup, uint32_t start_address,
            uint32_t start_context, uint32_t creation_flags,
            uint32_t initial_r4 = 0) {
        const uint64_t raw_stack_size = std::max(requested_stack_size, 0x4000u);
        if (raw_stack_size > 0x10000000u - 0x2000u) return {};
        const uint32_t stack_size = uint32_t((raw_stack_size + 0xFFFu) & ~uint64_t(0xFFFu));
        const uint64_t reservation_size = uint64_t(stack_size) + 0x2000;
        const auto reservation = services.pages4k.reserve(reservation_size, 0x10000);
        if (!reservation) return {};
        const uint32_t limit = *reservation + 0x1000;
        const uint32_t base = limit + stack_size;
        if (!services.pages4k.commit(limit, stack_size)) {
            services.pages4k.release(*reservation);
            return {};
        }
        uint32_t thread_record = 0, pcr_record = 0, tls_record = 0;
        if (!allocate_page(services.pages4k, thread_record) ||
            !allocate_page(services.pages4k, pcr_record) ||
            !allocate_page(services.pages4k, tls_record)) {
            if (thread_record) services.pages4k.release(thread_record);
            if (pcr_record) services.pages4k.release(pcr_record);
            if (tls_record) services.pages4k.release(tls_record);
            services.pages4k.release(*reservation);
            return {};
        }
        auto thread = std::shared_ptr<GuestThread>(new GuestThread(services, id, stack_size,
            xapi_startup, start_address, start_context, creation_flags, initial_r4,
            thread_record,
            pcr_record, tls_record, *reservation, reservation_size, limit, base));
        if (!thread->initialize_guest_state()) return {};
        try {
            std::thread host([thread] { thread->run(); });
            host.detach();
        } catch (...) {
            return {};
        }
        return thread;
    }

    ~GuestThread() override {
        if (thread_record_) services_.pages4k.release(thread_record_);
        if (pcr_record_) services_.pages4k.release(pcr_record_);
        if (tls_record_) services_.pages4k.release(tls_record_);
        if (stack_reservation_) services_.pages4k.release(stack_reservation_);
    }

    uint32_t id() const { return id_; }
    uint32_t tls_dynamic_address() const { return tls_record_ + services_.tls_data_size; }
    uint32_t exit_status() const {
        std::lock_guard lock(mutex_);
        return exit_status_;
    }
    bool completed() const {
        std::lock_guard lock(mutex_);
        return completed_;
    }
    uint32_t suspend_count() const {
        std::lock_guard lock(mutex_);
        return suspend_count_;
    }
    bool resume(uint32_t& previous) {
        std::lock_guard lock(mutex_);
        previous = suspend_count_;
        if (!suspend_count_ || completed_) return false;
        --suspend_count_;
        if (!suspend_count_) cv_.notify_all();
        return true;
    }
    bool suspend(uint32_t& previous) {
        std::unique_lock lock(mutex_);
        previous = suspend_count_;
        if (completed_) return false;
        ++suspend_count_;
        if (!running_ || current_thread_id() == id_) return true;
        cv_.wait_for(lock, std::chrono::milliseconds(250), [&] { return parked_ || completed_; });
        if (parked_ || completed_) return true;
        --suspend_count_;
        if (!suspend_count_) cv_.notify_all();
        return false;
    }
    bool request_termination(uint32_t status) {
        std::lock_guard lock(mutex_);
        if (completed_) return false;
        terminate_requested_ = true;
        exit_status_ = status;
        cv_.notify_all();
        return true;
    }
    bool terminate(uint32_t status) {
        std::unique_lock lock(mutex_);
        if (completed_) return false;
        terminate_requested_ = true;
        exit_status_ = status;
        cv_.notify_all();
        if (current_thread_id() == id_) return true;
        if (cv_.wait_for(lock, std::chrono::milliseconds(250), [&] { return completed_; }))
            return true;
        terminate_requested_ = false;
        return false;
    }
    void checkpoint() {
        std::unique_lock lock(mutex_);
        if (terminate_requested_) throw ThreadTermination{exit_status_};
        if (!suspend_count_) return;
        parked_ = true;
        cv_.notify_all();
        cv_.wait(lock, [&] { return !suspend_count_ || terminate_requested_; });
        parked_ = false;
        cv_.notify_all();
        if (terminate_requested_) throw ThreadTermination{exit_status_};
    }
    WaitResult wait_until(Clock::time_point deadline, uint32_t,
                          uint32_t& status) override {
        std::unique_lock lock(mutex_);
        if (!cv_.wait_until(lock, deadline, [&] { return completed_; }))
            return WaitResult::timeout;
        status = 0; // Waiting on a signaled thread object returns STATUS_SUCCESS.
        return WaitResult::ready;
    }

    int32_t set_base_priority(int32_t priority) {
        return base_priority_.exchange(priority, std::memory_order_acq_rel);
    }
    int32_t base_priority() const { return base_priority_.load(std::memory_order_acquire); }
    bool set_affinity(uint32_t mask, uint32_t& previous) {
        if (!mask || (mask & (mask - 1)) || (mask & ~0x3fu)) return false;
        previous = affinity_mask_.exchange(mask, std::memory_order_acq_rel);
        const uint32_t cpu = std::countr_zero(mask);
        current_cpu_.store(cpu, std::memory_order_release);
        guest_store32(services_.arena.base() + pcr_record_ + 0x150, cpu);
        // rodada10: PCR+0x10c e o numero da CPU (byte lido pelo handler de
        // interrupt grafico p/ limpar o bit da sua CPU na pagina do system
        // command buffer). Sem isso o handler limpava o bit 0 e o
        // WAIT_REG_MEM +0==0 nunca passava.
        services_.arena.base()[pcr_record_ + 0x10c] =
            static_cast<uint8_t>(cpu);
        return true;
    }
    uint32_t affinity_mask() const { return affinity_mask_.load(std::memory_order_acquire); }
    uint32_t thread_record() const { return thread_record_; }
    uint32_t current_cpu() const { return current_cpu_.load(std::memory_order_acquire); }

    static uint32_t current_thread_id() { return current_id_; }
    static void set_current_thread_id(uint32_t id) { current_id_ = id; }
    static GuestThread* current() { return current_; }
    static void set_current(GuestThread* thread) { current_ = thread; }

private:
    inline static thread_local uint32_t current_id_ = 1;
    inline static thread_local GuestThread* current_ = nullptr;
};

} // namespace f1_thread_runtime
