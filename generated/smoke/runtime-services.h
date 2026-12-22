#pragma once
// Host-side services for standalone, title-independent runtime fixtures.
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <exception>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <thread>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <utility>

namespace runtime_services {
using Clock = std::chrono::steady_clock;

template<class F> std::exception_ptr dispatch(F&& call) noexcept {
    try { std::forward<F>(call)(); return {}; }
    catch (...) { return std::current_exception(); }
}

enum class WaitResult { ready, timeout, stopped };

// NDK r27d lacks C++20 stop_source. Register only internal wait notifiers,
// never arbitrary callbacks. Lock order is registry, then wait-object mutex.
class StopSignal {
    std::atomic<bool> requested{false};
    mutable std::mutex registry;

public:
    class Registration {
        friend class StopSignal;
        const StopSignal* signal;
        std::mutex& wait_mutex;
        std::condition_variable& cv;
        Registration* next = nullptr;
    public:
        Registration(const StopSignal* stop, std::mutex& mutex, std::condition_variable& condition)
            : signal(stop), wait_mutex(mutex), cv(condition) {
            if (!signal) return;
            std::lock_guard lock(signal->registry);
            if (signal->load()) { signal = nullptr; return; }
            next = signal->first;
            signal->first = this;
        }
        Registration(const Registration&) = delete;
        Registration& operator=(const Registration&) = delete;
        ~Registration() {
            if (!signal) return;
            std::lock_guard lock(signal->registry);
            auto** slot = &signal->first;
            while (*slot != this) slot = &(*slot)->next;
            *slot = next;
        }
    };

    bool load() const noexcept { return requested.load(std::memory_order_acquire); }
    bool request_stop() {
        std::lock_guard lock(registry);
        if (requested.exchange(true, std::memory_order_acq_rel)) return false;
        for (auto* waiter = first; waiter; waiter = waiter->next) {
            // Serialize the wake with the predicate check and atomic CV wait.
            std::lock_guard wait_lock(waiter->wait_mutex);
            waiter->cv.notify_all();
        }
        return true;
    }

private:
    mutable Registration* first = nullptr;
};

class Event {
    mutable std::mutex mutex;
    std::condition_variable cv;
    const bool manual;
    bool ready = false;
public:
    explicit Event(bool manual_reset, bool initially_set = false)
        : manual(manual_reset), ready(initially_set) {}
    bool set() {
        std::lock_guard lock(mutex);
        const bool previous = ready;
        ready = true;
        cv.notify_all();
        return previous;
    }
    bool reset() {
        std::lock_guard lock(mutex);
        const bool previous = ready;
        ready = false;
        return previous;
    }
    bool is_set() const {
        std::lock_guard lock(mutex);
        return ready;
    }
    bool wait_until(Clock::time_point deadline) { return wait_until(deadline, nullptr) == WaitResult::ready; }
    WaitResult wait_until(Clock::time_point deadline, const StopSignal* stop) {
        StopSignal::Registration registration(stop, mutex, cv);
        std::unique_lock lock(mutex);
        cv.wait_until(lock, deadline, [&] { return ready || (stop && stop->load()); });
        if (stop && stop->load()) return WaitResult::stopped;
        if (!ready) return WaitResult::timeout;
        if (!manual) ready = false;
        return WaitResult::ready;
    }
};

class Semaphore {
    std::mutex mutex;
    std::condition_variable cv;
    const uint32_t capacity;
    uint32_t count;
public:
    explicit Semaphore(uint32_t maximum, uint32_t initial = 0) : capacity(maximum), count(initial) {
        if (!maximum || initial > maximum) throw std::invalid_argument("invalid semaphore capacity or count");
    }
    bool release(uint32_t amount = 1) {
        std::lock_guard lock(mutex);
        if (!amount || amount > capacity - count) return false;
        count += amount;
        cv.notify_all();
        return true;
    }
    bool acquire_until(Clock::time_point deadline) { return acquire_until(deadline, nullptr) == WaitResult::ready; }
    WaitResult acquire_until(Clock::time_point deadline, const StopSignal* stop) {
        StopSignal::Registration registration(stop, mutex, cv);
        std::unique_lock lock(mutex);
        cv.wait_until(lock, deadline, [&] { return count || (stop && stop->load()); });
        if (stop && stop->load()) return WaitResult::stopped;
        if (!count) return WaitResult::timeout;
        --count;
        return WaitResult::ready;
    }
};

// Recursive, owner-aware dispatcher mutant. The caller supplies its guest
// thread ID; abandonment is transferred to the next successful acquirer.
class Mutant {
    mutable std::mutex mutex;
    std::condition_variable cv;
    uint32_t owner = 0;
    uint32_t recursion = 0;
    bool abandoned = false;
public:
    explicit Mutant(uint32_t initial_owner = 0)
        : owner(initial_owner), recursion(initial_owner ? 1u : 0u) {}
    enum class AcquireResult { acquired, timeout, invalid_owner };
    AcquireResult acquire_until(uint32_t thread_id, Clock::time_point deadline,
                                bool& was_abandoned) {
        was_abandoned = false;
        if (!thread_id) return AcquireResult::invalid_owner;
        std::unique_lock lock(mutex);
        if (!cv.wait_until(lock, deadline, [&] { return !owner || owner == thread_id; }))
            return AcquireResult::timeout;
        if (!owner) {
            owner = thread_id;
            recursion = 1;
            was_abandoned = std::exchange(abandoned, false);
        } else {
            ++recursion;
        }
        return AcquireResult::acquired;
    }
    bool release(uint32_t thread_id, uint32_t& previous_recursion) {
        std::lock_guard lock(mutex);
        if (!thread_id || owner != thread_id || !recursion) return false;
        previous_recursion = recursion;
        if (--recursion == 0) {
            owner = 0;
            cv.notify_one();
        }
        return true;
    }
    void state(uint32_t& owner_out, uint32_t& recursion_out) const {
        std::lock_guard lock(mutex);
        owner_out = owner;
        recursion_out = recursion;
    }
    void abandon(uint32_t thread_id) {
        std::lock_guard lock(mutex);
        if (owner == thread_id && recursion) {
            owner = 0;
            recursion = 0;
            abandoned = true;
            cv.notify_one();
        }
    }
};

class Thread {
    StopSignal stopped;
    std::exception_ptr failure;
    Event completed{true};
    std::thread worker;
public:
    template<class F> explicit Thread(F&& body)
        : worker([this, task = std::forward<F>(body)]() mutable {
              failure = dispatch([&] { task(std::as_const(stopped)); });
              completed.set();
          }) {}
    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;
    // Single-owner control and cooperative stop; the worker must honor it.
    ~Thread() { request_stop(); if (worker.joinable()) worker.join(); }
    bool request_stop() { return stopped.request_stop(); }
    // Readiness means the callable finished, not that the native thread was joined.
    bool wait_until(Clock::time_point deadline) { return completed.wait_until(deadline); }
    WaitResult wait_until(Clock::time_point deadline, const StopSignal* stop) {
        return completed.wait_until(deadline, stop);
    }
    std::exception_ptr join() { if (worker.joinable()) worker.join(); return failure; }
};

class Timer {
    std::mutex mutex;
    std::condition_variable cv;
    std::optional<Clock::time_point> due;
    Clock::duration period{};
public:
    void arm(Clock::time_point when) {
        std::lock_guard lock(mutex);
        due = when;
        period = Clock::duration::zero();
        cv.notify_all();
    }
    bool arm_periodic(Clock::time_point first, Clock::duration interval) {
        if (interval <= Clock::duration::zero()) return false;
        std::lock_guard lock(mutex);
        due = first;
        period = interval;
        cv.notify_all();
        return true;
    }
    void cancel() {
        std::lock_guard lock(mutex);
        due.reset();
        cv.notify_all();
    }
    struct WaitStats {
        uint32_t notified_or_spurious = 0;
        uint32_t timed_out = 0;
    };

    // One waiter consumes each expiry. Periodic timers schedule the next
    // expiry from consumption; missed ticks are not queued. Optional stats
    // are caller-owned and count returns from the underlying CV wait.
    bool wait_until(Clock::time_point deadline) { return wait_until(deadline, nullptr) == WaitResult::ready; }
    WaitResult wait_until(Clock::time_point deadline, const StopSignal* stop, WaitStats* stats = nullptr) {
        StopSignal::Registration registration(stop, mutex, cv);
        std::unique_lock lock(mutex);
        for (;;) {
            if (stop && stop->load()) return WaitResult::stopped;
            const auto now = Clock::now();
            if (due && *due <= now && *due <= deadline) {
                if (period > Clock::duration::zero() && now <= Clock::time_point::max() - period)
                    due = now + period;
                else
                    due.reset();
                cv.notify_all();
                return WaitResult::ready;
            }
            if (now >= deadline) return WaitResult::timeout;
            const auto status = cv.wait_until(lock, due && *due < deadline ? *due : deadline);
            if (stats) {
                if (status == std::cv_status::timeout) ++stats->timed_out;
                else ++stats->notified_or_spurious;
            }
        }
    }
};

class Handles {
    struct Entry { std::type_index type; std::shared_ptr<void> object; };
    std::mutex mutex;
    std::unordered_map<uint32_t, Entry> entries;
    uint64_t next = 1;
    const size_t capacity;
    bool closed = false;

    // Caller holds mutex; use the same allocation path for insert and duplicate.
    uint32_t add(const Entry& entry) {
        if (closed || entries.size() >= capacity || next > std::numeric_limits<uint32_t>::max()) return 0;
        const auto id = static_cast<uint32_t>(next);
        entries.emplace(id, entry);
        ++next;
        return id;
    }
public:
    explicit Handles(size_t maximum_entries = std::numeric_limits<uint32_t>::max())
        : capacity(maximum_entries) {}

    // Terminal: detach every entry atomically; existing references stay valid.
    size_t shutdown() {
        decltype(entries) removed;
        {
            std::lock_guard lock(mutex);
            closed = true;
            removed.swap(entries);
        }
        return removed.size();
    }

    template<class T> requires (std::is_object_v<T> && !std::is_array_v<T> &&
                                std::is_same_v<T, std::remove_cv_t<T>>)
    uint32_t insert(std::shared_ptr<T> object) {
        if (!object) return 0;
        const Entry entry{typeid(T), std::move(object)};
        std::lock_guard lock(mutex);
        return add(entry);
    }
    uint32_t duplicate(uint32_t id) {
        std::lock_guard lock(mutex);
        const auto it = entries.find(id);
        return it == entries.end() ? 0 : add(it->second);
    }
    template<class T> std::shared_ptr<T> get(uint32_t id) {
        std::lock_guard lock(mutex);
        const auto it = entries.find(id);
        if (it == entries.end() || it->second.type != typeid(T)) return {};
        return std::static_pointer_cast<T>(it->second.object);
    }
    bool close(uint32_t id) {
        decltype(entries)::node_type removed;
        {
            std::lock_guard lock(mutex);
            removed = entries.extract(id);
        }
        return !removed.empty(); // Destroy outside the table lock.
    }
};
} // namespace runtime_services
