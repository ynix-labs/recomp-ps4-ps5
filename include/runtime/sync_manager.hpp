#pragma once

#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>

namespace ps4::runtime {

/// Gerenciador de primitivas de sincronização (mutexes e semáforos) do Orbis OS.
class SyncManager {
public:
    static SyncManager& instance();

    /// Cria um novo mutex e retorna seu identificador (> 0).
    uint64_t create_mutex();
    int32_t lock_mutex(uint64_t handle);
    int32_t unlock_mutex(uint64_t handle);
    int32_t destroy_mutex(uint64_t handle);

    /// Cria um semáforo com contagem inicial e máxima.
    uint64_t create_sema(int32_t init_count, int32_t max_count);
    int32_t wait_sema(uint64_t handle, int32_t need_count);
    int32_t signal_sema(uint64_t handle, int32_t signal_count);
    int32_t delete_sema(uint64_t handle);

    void reset_for_tests();

private:
    SyncManager() = default;

    struct SemaphoreState {
        std::mutex mtx;
        std::condition_variable cv;
        int32_t count = 0;
        int32_t max_count = 1;
    };

    std::mutex table_mtx_;
    uint64_t next_handle_ = 1;
    std::unordered_map<uint64_t, std::unique_ptr<std::mutex>> mutexes_;
    std::unordered_map<uint64_t, std::unique_ptr<SemaphoreState>> semas_;
};

} // namespace ps4::runtime
