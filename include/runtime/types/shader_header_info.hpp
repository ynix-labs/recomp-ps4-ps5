#pragma once

#include "runtime/enums/shader_stage.hpp"
#include <cstdint>

namespace ps4::runtime::gpu {

struct ShaderHeaderInfo {
    ShaderStage stage = ShaderStage::Pixel;
    uint32_t sgpr_count = 0;
    uint32_t vgpr_count = 0;
    uint32_t code_size_bytes = 0;
    bool is_pssl_sb = false;
};

} // namespace ps4::runtime::gpu
