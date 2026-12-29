#include "runtime/sync_manager.hpp"

#include <algorithm>
#include <vector>

namespace ps4::runtime {

namespace {
thread_local uint64_t guest_thread_id = 0;
thread_local std::unordered_map<uint32_t, uint64_t> guest_key_values;
constexpr uint64_t default_affinity = 0x3f;
}

SyncManager& SyncManager::instance() {
    static SyncManager mgr;
    return mgr;
}

SyncManager::~SyncManager() {
    std::unordered_map<uint64_t, std::unique_ptr<ThreadState>> leftover;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        leftover.swap(threads_);
    }
    for (auto& [id, ts] : leftover) {
        (void)id;
        if (ts && ts->worker.joinable()) {
            ts->worker.join();
        }
    }
}

int32_t SyncManager::create_key(uint32_t& key, uint64_t destructor) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    if (next_key_ == UINT32_MAX) return 35;
    key = next_key_++;
    keys_[key] = destructor;
    return 0;
}

int32_t SyncManager::delete_key(uint32_t key) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    if (!keys_.erase(key)) return 22;
    guest_key_values.erase(key);
    return 0;
}

int32_t SyncManager::set_key(uint32_t key, uint64_t value) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    if (!keys_.contains(key)) return 22;
    guest_key_values[key] = value;
    return 0;
}

uint64_t SyncManager::get_key(uint32_t key) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    if (!keys_.contains(key)) return 0;
    const auto it = guest_key_values.find(key);
    return it == guest_key_values.end() ? 0 : it->second;
}

void SyncManager::run_key_destructors(CpuContext& ctx, MemorySpace& mem) {
    for (int pass = 0; pass < 4; ++pass) {
        std::vector<std::pair<uint64_t, uint64_t>> pending;
        {
            std::lock_guard<std::mutex> lk(table_mtx_);
            for (auto& [key, value] : guest_key_values) {
                const auto it = keys_.find(key);
                if (value && it != keys_.end() && it->second) {
                    pending.emplace_back(it->second, value);
                    value = 0;
                }
            }
        }
        if (pending.empty()) break;
        for (const auto& [addr, value] : pending) {
            if (const auto fn = find_function(addr)) {
                ctx.rdi() = value;
                mem.push64(ctx, 0);
                fn(ctx, mem);
                (void)mem.pop64(ctx);
            }
        }
    }
    guest_key_values.clear();
}

uint64_t SyncManager::create_mutex() {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    mutexes_[id] = std::make_unique<std::mutex>();
    return id;
}

bool SyncManager::has_mutex(uint64_t handle) const {
    std::lock_guard<std::mutex> lk(table_mtx_);
    return mutexes_.contains(handle);
}

int32_t SyncManager::lock_mutex(uint64_t handle) {
    std::mutex* target = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = mutexes_.find(handle);
        if (it == mutexes_.end()) return -1;
        const auto owner = mutex_owners_.find(handle);
        if (owner != mutex_owners_.end() && owner->second == std::this_thread::get_id()) return 35;
        target = it->second.get();
    }
    target->lock();
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        mutex_owners_[handle] = std::this_thread::get_id();
    }
    return 0;
}

int32_t SyncManager::try_lock_mutex(uint64_t handle) {
    std::mutex* target = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        const auto it = mutexes_.find(handle);
        if (it == mutexes_.end()) return -1;
        const auto owner = mutex_owners_.find(handle);
        if (owner != mutex_owners_.end() && owner->second == std::this_thread::get_id()) return 16;
        target = it->second.get();
    }
    if (!target->try_lock()) return 16; // POSIX EBUSY
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        mutex_owners_[handle] = std::this_thread::get_id();
    }
    return 0;
}

int32_t SyncManager::unlock_mutex(uint64_t handle) {
    std::mutex* target = nullptr;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = mutexes_.find(handle);
        if (it == mutexes_.end()) return -1;
        const auto owner = mutex_owners_.find(handle);
        if (owner == mutex_owners_.end() || owner->second != std::this_thread::get_id()) return -1;
        target = it->second.get();
        mutex_owners_.erase(owner);
    }
    target->unlock();
    return 0;
}

int32_t SyncManager::destroy_mutex(uint64_t handle) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    if (mutex_owners_.find(handle) != mutex_owners_.end() || mutex_waiters_.count(handle)) return -1;
    return mutexes_.erase(handle) > 0 ? 0 : -1;
}

uint64_t SyncManager::create_condition() {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    conditions_[id] = std::make_shared<std::condition_variable>();
    return id;
}

int32_t SyncManager::destroy_condition(uint64_t handle) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    if (condition_waiters_.count(handle)) return -1;
    return conditions_.erase(handle) ? 0 : -1;
}

int32_t SyncManager::notify_condition(uint64_t handle, bool all) {
    std::shared_ptr<std::condition_variable> condition;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        const auto it = conditions_.find(handle);
        if (it == conditions_.end()) return -1;
        condition = it->second;
    }
    if (all) condition->notify_all(); else condition->notify_one();
    return 0;
}

int32_t SyncManager::wait_condition(uint64_t condition, uint64_t mutex,
                                     const std::chrono::nanoseconds* timeout) {
    std::shared_ptr<std::condition_variable> cv;
    std::mutex* target;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        const auto c = conditions_.find(condition);
        const auto m = mutexes_.find(mutex);
        const auto owner = mutex_owners_.find(mutex);
        if (c == conditions_.end() || m == mutexes_.end() || owner == mutex_owners_.end()
            || owner->second != std::this_thread::get_id()) return -1;
        cv = c->second;
        target = m->second.get();
        mutex_owners_.erase(owner);
        ++condition_waiters_[condition];
        ++mutex_waiters_[mutex];
    }
    std::unique_lock<std::mutex> lock(*target, std::adopt_lock);
    const bool expired = timeout && cv->wait_for(lock, *timeout) == std::cv_status::timeout;
    if (!timeout) cv->wait(lock);
    lock.release();
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        mutex_owners_[mutex] = std::this_thread::get_id();
        if (--condition_waiters_[condition] == 0) condition_waiters_.erase(condition);
        if (--mutex_waiters_[mutex] == 0) mutex_waiters_.erase(mutex);
    }
    return expired ? 1 : 0;
}

uint64_t SyncManager::create_sema(int32_t init_count, int32_t max_count) {
    const int32_t effective_max = std::max(1, max_count);
    const int32_t effective_init = init_count < 0 || init_count > effective_max ? 0 : init_count;
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    auto s = std::make_shared<SemaphoreState>();
    s->count = effective_init;
    s->max_count = effective_max;
    semas_[id] = std::move(s);
    return id;
}

int32_t SyncManager::wait_sema(uint64_t handle, int32_t need_count) {
    std::shared_ptr<SemaphoreState> s;
    std::unique_lock<std::mutex> slk;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = semas_.find(handle);
        if (it == semas_.end() || need_count <= 0) return -1;
        s = it->second;
        slk = std::unique_lock<std::mutex>(s->mtx);
        ++s->waiters;
    }
    s->cv.wait(slk, [&]() { return s->count >= need_count; });
    --s->waiters;
    s->count -= need_count;
    return 0;
}

int32_t SyncManager::try_wait_sema(uint64_t handle) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = semas_.find(handle);
    if (it == semas_.end()) return -1;
    std::lock_guard<std::mutex> slk(it->second->mtx);
    if (it->second->count == 0) return 16;
    --it->second->count;
    return 0;
}

int32_t SyncManager::signal_sema(uint64_t handle, int32_t signal_count) {
    std::shared_ptr<SemaphoreState> s;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = semas_.find(handle);
        if (it == semas_.end()) return -1;
        s = it->second;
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
    const auto it = semas_.find(handle);
    if (it == semas_.end()) return -1;
    auto state = it->second;
    std::lock_guard<std::mutex> slk(state->mtx);
    if (state->waiters) return 16;
    semas_.erase(it);
    return 0;
}

uint64_t SyncManager::create_event_flag(uint32_t attributes, uint64_t initial_bits) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    event_flags_.emplace(id, EventFlagState{attributes, initial_bits});
    return id;
}

int32_t SyncManager::get_event_flag_bits(uint64_t handle, uint64_t& bits) const {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = event_flags_.find(handle);
    if (it == event_flags_.end()) return 3;
    bits = it->second.bits;
    return 0;
}

int32_t SyncManager::set_event_flag(uint64_t handle, uint64_t bits) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = event_flags_.find(handle);
    if (it == event_flags_.end()) return 3;
    it->second.bits |= bits;
    return 0;
}

void SyncManager::register_function(uint64_t vaddr, RecompFn fn) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    functions_[vaddr] = fn;
}

SyncManager::RecompFn SyncManager::find_function(uint64_t vaddr) const {
    std::lock_guard<std::mutex> lk(table_mtx_);
    auto it = functions_.find(vaddr);
    return (it != functions_.end()) ? it->second : nullptr;
}

uint64_t SyncManager::create_thread(std::function<uint64_t()> entry) {
    const uint64_t parent = current_thread_id();
    std::lock_guard<std::mutex> lk(table_mtx_);
    const uint64_t id = next_handle_++;
    auto ts = std::make_unique<ThreadState>();
    ThreadState* raw = ts.get();
    thread_affinities_[id] = thread_affinities_.at(parent);
    thread_priorities_[id] = thread_priorities_.at(parent);
    try {
        ts->worker = std::thread([raw, id, fn = std::move(entry)]() {
            guest_thread_id = id;
            if (fn) raw->return_value = fn();
        });
    } catch (...) {
        thread_affinities_.erase(id);
        thread_priorities_.erase(id);
        throw;
    }
    threads_[id] = std::move(ts);
    return id;
}

int32_t SyncManager::join_thread(uint64_t handle, uint64_t* out_ret) {
    std::unique_ptr<ThreadState> ts;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        auto it = threads_.find(handle);
        if (it == threads_.end()) return -1;
        ts = std::move(it->second);
        threads_.erase(it);
    }
    if (ts && ts->worker.joinable()) {
        ts->worker.join();
    }
    if (out_ret && ts) {
        *out_ret = ts->return_value;
    }
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        thread_affinities_.erase(handle);
        thread_priorities_.erase(handle);
    }
    return 0;
}

void SyncManager::join_all_threads() {
    for (;;) {
        std::unordered_map<uint64_t, std::unique_ptr<ThreadState>> pending;
        {
            std::lock_guard<std::mutex> lk(table_mtx_);
            if (threads_.empty()) return;
            pending.swap(threads_);
        }
        for (auto& [id, ts] : pending) {
            if (ts && ts->worker.joinable()) ts->worker.join();
            std::lock_guard<std::mutex> lk(table_mtx_);
            thread_affinities_.erase(id);
            thread_priorities_.erase(id);
        }
    }
}

uint64_t SyncManager::current_thread_id() {
    if (guest_thread_id) return guest_thread_id;
    std::lock_guard<std::mutex> lk(table_mtx_);
    guest_thread_id = next_handle_++;
    thread_affinities_[guest_thread_id] = default_affinity;
    thread_priorities_[guest_thread_id] = 700;
    return guest_thread_id;
}

int32_t SyncManager::get_thread_affinity(uint64_t handle, uint64_t& mask) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = thread_affinities_.find(handle);
    if (it == thread_affinities_.end()) return 3;
    mask = it->second;
    return 0;
}

int32_t SyncManager::set_thread_affinity(uint64_t handle, uint64_t mask) {
    if (!mask) return 22;
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = thread_affinities_.find(handle);
    if (it == thread_affinities_.end()) return 3;
    it->second = mask;
    return 0;
}

int32_t SyncManager::get_thread_priority(uint64_t handle, int32_t& priority) {
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = thread_priorities_.find(handle);
    if (it == thread_priorities_.end()) return 3;
    priority = it->second;
    return 0;
}

int32_t SyncManager::set_thread_priority(uint64_t handle, int32_t priority) {
    if (priority < 0x100 || priority > 0x2ff) return 22;
    std::lock_guard<std::mutex> lk(table_mtx_);
    const auto it = thread_priorities_.find(handle);
    if (it == thread_priorities_.end()) return 3;
    it->second = priority;
    return 0;
}

void SyncManager::reset_for_tests() {
    std::unordered_map<uint64_t, std::unique_ptr<ThreadState>> leftover;
    {
        std::lock_guard<std::mutex> lk(table_mtx_);
        mutexes_.clear();
        mutex_owners_.clear();
        conditions_.clear();
        condition_waiters_.clear();
        mutex_waiters_.clear();
        semas_.clear();
        event_flags_.clear();
        functions_.clear();
        leftover.swap(threads_);
        thread_affinities_.clear();
        thread_priorities_.clear();
        keys_.clear();
        next_key_ = 0;
        guest_key_values.clear();
        guest_thread_id = 0;
        next_handle_ = 1;
    }
    for (auto& [id, ts] : leftover) {
        (void)id;
        if (ts && ts->worker.joinable()) {
            ts->worker.join();
        }
    }
}

} // namespace ps4::runtime
