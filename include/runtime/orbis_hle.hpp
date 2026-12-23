#pragma once

#include "runtime/cpu_context.hpp"

namespace ps4::runtime::orbis {

void sceKernelUsleep(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetProcessTime(CpuContext& ctx, MemorySpace& mem);
void sceVideoOutOpen(CpuContext& ctx, MemorySpace& mem);
void scePadInit(CpuContext& ctx, MemorySpace& mem);
void sceGnmSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem);
void orbis_syscall(CpuContext& ctx, MemorySpace& mem);

} // namespace ps4::runtime::orbis
