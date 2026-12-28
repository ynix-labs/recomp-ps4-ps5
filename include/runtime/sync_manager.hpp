#pragma once

#include "runtime/cpu_context.hpp"
#include <condition_variable>
#include <chrono>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>

namespace ps4::runtime {

/// Gerenciador de primitivas de sincronização (mutexes e semáforos) do Orbis OS.
class SyncManager {
public:
    static SyncManager& instance();

    /// Cria um novo mutex e retorna seu identificador (> 0).
    uint64_t create_mutex();
    bool has_mutex(uint64_t handle) const;
    int32_t lock_mutex(uint64_t handle);
    int32_t try_lock_mutex(uint64_t handle);
    int32_t unlock_mutex(uint64_t handle);
    int32_t destroy_mutex(uint64_t handle);
    uint64_t create_condition();
    int32_t destroy_condition(uint64_t handle);
    int32_t notify_condition(uint64_t handle, bool all);
    int32_t wait_condition(uint64_t condition, uint64_t mutex,
                           const std::chrono::nanoseconds* timeout = nullptr);

    int32_t create_key(uint32_t& key, uint64_t destructor);
    int32_t delete_key(uint32_t key);
    int32_t set_key(uint32_t key, uint64_t value);
    uint64_t get_key(uint32_t key);
    void run_key_destructors(CpuContext& ctx, MemorySpace& mem);

    /// Cria um semáforo com contagem inicial e máxima.
    uint64_t create_sema(int32_t init_count, int32_t max_count);
    int32_t wait_sema(uint64_t handle, int32_t need_count);
    int32_t try_wait_sema(uint64_t handle);
    int32_t signal_sema(uint64_t handle, int32_t signal_count);
    int32_t delete_sema(uint64_t handle);

    uint64_t create_event_flag(uint32_t attributes, uint64_t initial_bits);
    int32_t get_event_flag_bits(uint64_t handle, uint64_t& bits) const;
    int32_t set_event_flag(uint64_t handle, uint64_t bits);

    /// Cria uma thread real do sistema operacional e retorna seu handle (> 0).
    using RecompFn = void(*)(CpuContext&, MemorySpace&);
    void register_function(uint64_t vaddr, RecompFn fn);
    RecompFn find_function(uint64_t vaddr) const;

    uint64_t create_thread(std::function<uint64_t()> entry);
    int32_t join_thread(uint64_t handle, uint64_t* out_ret = nullptr);
    void join_all_threads();
    uint64_t current_thread_id();
    int32_t get_thread_affinity(uint64_t handle, uint64_t& mask);
    int32_t set_thread_affinity(uint64_t handle, uint64_t mask);
    int32_t get_thread_priority(uint64_t handle, int32_t& priority);
    int32_t set_thread_priority(uint64_t handle, int32_t priority);

    void reset_for_tests();

private:
    SyncManager() = default;
    ~SyncManager();

    struct SemaphoreState {
        std::mutex mtx;
        std::condition_variable cv;
        int32_t count = 0;
        int32_t max_count = 1;
        size_t waiters = 0;
    };

    struct EventFlagState {
        uint32_t attributes = 0;
        uint64_t bits = 0;
    };

    struct ThreadState {
        std::thread worker;
        uint64_t return_value = 0;
    };

    mutable std::mutex table_mtx_;
    uint64_t next_handle_ = 1;
    uint32_t next_key_ = 0;
    std::unordered_map<uint32_t, uint64_t> keys_;
    std::unordered_map<uint64_t, RecompFn> functions_;
    std::unordered_map<uint64_t, std::unique_ptr<std::mutex>> mutexes_;
    std::unordered_map<uint64_t, std::thread::id> mutex_owners_;
    std::unordered_map<uint64_t, std::shared_ptr<std::condition_variable>> conditions_;
    std::unordered_map<uint64_t, size_t> condition_waiters_, mutex_waiters_;
    std::unordered_map<uint64_t, std::shared_ptr<SemaphoreState>> semas_;
    std::unordered_map<uint64_t, EventFlagState> event_flags_;
    std::unordered_map<uint64_t, std::unique_ptr<ThreadState>> threads_;
    std::unordered_map<uint64_t, uint64_t> thread_affinities_;
    std::unordered_map<uint64_t, int32_t> thread_priorities_;
};

} // namespace ps4::runtime
