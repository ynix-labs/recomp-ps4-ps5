#pragma once

#include "runtime/cpu_context.hpp"

namespace ps4::runtime::orbis {

// libkernel
void sceKernelUsleep(CpuContext& ctx, MemorySpace& mem);
void sceKernelGetProcessTime(CpuContext& ctx, MemorySpace& mem);
void orbis_syscall(CpuContext& ctx, MemorySpace& mem);

// libSceSysmodule
void sceSysmoduleLoadModule(CpuContext& ctx, MemorySpace& mem);

// libSceUserService
void sceUserServiceInitialize(CpuContext& ctx, MemorySpace& mem);
void sceUserServiceGetInitialUser(CpuContext& ctx, MemorySpace& mem);

// libSceNet
void sceNetInit(CpuContext& ctx, MemorySpace& mem);

// libSceVideoOut / libScePad / libSceGnmDriver
void sceVideoOutOpen(CpuContext& ctx, MemorySpace& mem);
void scePadInit(CpuContext& ctx, MemorySpace& mem);
void sceGnmSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem);

// libc
void scec_puts(CpuContext& ctx, MemorySpace& mem);
void scec_strlen(CpuContext& ctx, MemorySpace& mem);

} // namespace ps4::runtime::orbis
