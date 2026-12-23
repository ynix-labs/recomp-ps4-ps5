#pragma once

#include <cstdint>
#include <unordered_map>

namespace ps4::runtime::gpu {

/// Estado dos registradores de contexto da GPU (AMD GCN / PS4 GNM).
struct GpuContextState {
    static constexpr uint32_t kContextRegBase = 0xA000;

    std::unordered_map<uint32_t, uint32_t> context_regs;

    void set_context_reg(uint32_t reg_offset, uint32_t value) {
        context_regs[kContextRegBase + reg_offset] = value;
    }

    uint32_t get_context_reg(uint32_t reg_offset, uint32_t default_val = 0) const {
        auto it = context_regs.find(kContextRegBase + reg_offset);
        return (it != context_regs.end()) ? it->second : default_val;
    }
};

} // namespace ps4::runtime::gpu
