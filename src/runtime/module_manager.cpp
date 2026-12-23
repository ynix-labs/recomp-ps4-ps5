#include "runtime/module_manager.hpp"
#include "runtime/logger.hpp"

namespace ps4::runtime {

ModuleManager& ModuleManager::instance() {
    static ModuleManager mgr;
    return mgr;
}

int32_t ModuleManager::load_module(const std::string& path) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [h, mod] : modules_) {
        if (mod.active && mod.path == path) {
            return h;
        }
    }
    const int32_t handle = next_handle_++;
    LoadedModule mod;
    mod.handle = handle;
    mod.path = path;
    mod.active = true;
    modules_[handle] = std::move(mod);

    RuntimeLogger::instance().log(
        LogLevel::Info,
        "ModuleManager",
        "Modulo carregado: " + path + " (handle=" + std::to_string(handle) + ")");
    return handle;
}

int32_t ModuleManager::unload_module(int32_t handle) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = modules_.find(handle);
    if (it == modules_.end() || !it->second.active) {
        return -1;
    }
    it->second.active = false;
    modules_.erase(it);
    return 0;
}

void ModuleManager::register_symbol(int32_t handle, const std::string& symbol_name, uint64_t addr) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = modules_.find(handle);
    if (it != modules_.end() && it->second.active) {
        it->second.symbols[symbol_name] = addr;
    }
}

bool ModuleManager::resolve_symbol(int32_t handle, const std::string& symbol_name, uint64_t& out_addr) const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (handle > 0) {
        auto it = modules_.find(handle);
        if (it == modules_.end() || !it->second.active) {
            return false;
        }
        auto sym_it = it->second.symbols.find(symbol_name);
        if (sym_it == it->second.symbols.end()) {
            return false;
        }
        out_addr = sym_it->second;
        return true;
    }

    for (const auto& [h, mod] : modules_) {
        if (!mod.active) continue;
        auto sym_it = mod.symbols.find(symbol_name);
        if (sym_it != mod.symbols.end()) {
            out_addr = sym_it->second;
            return true;
        }
    }
    return false;
}

bool ModuleManager::is_loaded(int32_t handle) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = modules_.find(handle);
    return it != modules_.end() && it->second.active;
}

void ModuleManager::reset_for_tests() {
    std::lock_guard<std::mutex> lock(mutex_);
    modules_.clear();
    next_handle_ = 1;
}

} // namespace ps4::runtime
