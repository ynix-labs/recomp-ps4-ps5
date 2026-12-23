#pragma once

namespace ps4::runtime::gpu {

/// Tipos de instruções AMD GCN decodificadas pelo runtime.
enum class GcnOpKind {
    Unknown,
    S_Nop,
    S_EndPgm,
    V_MovB32,
    V_AddF32,
    V_MulF32,
    Export
};

} // namespace ps4::runtime::gpu
