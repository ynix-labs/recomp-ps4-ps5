#pragma once

namespace ps4::runtime::gpu {

/// Estágios de shader suportados pelo pipeline gráfico GCN/Vulkan.
enum class ShaderStage {
    Vertex,
    Pixel,
    Compute,
    Geometry
};

} // namespace ps4::runtime::gpu
