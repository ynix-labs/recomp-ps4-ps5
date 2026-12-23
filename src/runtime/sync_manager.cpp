#include "runtime/sync_manager.hpp"

#include <algorithm>

namespace ps4::runtime {

SyncManager& SyncManager::instance() {
    static SyncManager mgr;
    return mgr;
}

uint64_t SyncManager::create_mutex() {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    mutexes_[id] = std::make_unique<std::mutex>();
    return id;
}

int32_t SyncManager::lock_mutex(uint64_t handle) {
    std::mutex* target = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = mutexes_.find(handle);
        if (it == mutexes_.end()) return -1;
        target = it->second.get();
    }
    target->lock();
    return 0;
}

int32_t SyncManager::unlock_mutex(uint64_t handle) {
    std::mutex* target = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = mutexes_.find(handle);
        if (it == mutexes_.end()) return -1;
        target = it->second.get();
    }
    target->unlock();
    return 0;
}

int32_t SyncManager::destroy_mutex(uint64_t handle) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    return mutexes_.erase(handle) > 0 ? 0 : -1;
}

uint64_t SyncManager::create_sema(int32_t init_count, int32_t max_count) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    auto s = std::make_unique<SemaphoreState>();
    s->count = init_count;
    s->max_count = std::max(1, max_count);
    semas_[id] = std::move(s);
    return id;
}

int32_t SyncManager::wait_sema(uint64_t handle, int32_t need_count) {
    SemaphoreState* s = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = semas_.find(handle);
        if (it == semas_.end()) return -1;
        s = it->second.get();
    }
    std::unique_lock<std::mutex> slk(s->mtx);
    s->cv.wait(slk, [&]() { return s->count >= need_count; });
    s->count -= need_count;
    return 0;
}

int32_t SyncManager::signal_sema(uint64_t handle, int32_t signal_count) {
    SemaphoreState* s = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = semas_.find(handle);
        if (it == semas_.end()) return -1;
        s = it->second.get();
    }
    {
        std::lock_guard<std::mutex> slk(s->mtx);
        s->count = std::min(s->max_count, s->count + signal_count);
    }
    s->cv.notify_all();
    return 0;
}

int32_t SyncManager::delete_sema(uint64_t handle) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    return semas_.erase(handle) > 0 ? 0 : -1;
}

void SyncManager::reset_for_tests() {
    std::lock_guard<std::mutex> lk(table_mtx_);
    mutexes_.clear();
    semas_.clear();
    next_handle_ = 1;
}

} // namespace ps4::runtime
