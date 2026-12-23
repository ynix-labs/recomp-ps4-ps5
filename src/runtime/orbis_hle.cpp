#include "runtime/orbis_hle.hpp"

#include <chrono>
#include <iostream>
#include <thread>

namespace ps4::runtime::orbis {

void sceKernelUsleep(CpuContext& ctx, MemorySpace& /*mem*/) {
    const uint32_t microseconds = static_cast<uint32_t>(ctx.rdi());
    std::this_thread::sleep_for(std::chrono::microseconds(microseconds));
    ctx.rax() = 0;
}

void sceKernelGetProcessTime(CpuContext& ctx, MemorySpace& /*mem*/) {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    ctx.rax() = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(now).count());
}

void sceVideoOutOpen(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] sceVideoOutOpen(userId=" << ctx.rdi() << ")\n";
    ctx.rax() = 1;
}

void scePadInit(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] scePadInit()\n";
    ctx.rax() = 0;
}

void sceGnmSubmitCommandBuffers(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] sceGnmSubmitCommandBuffers(count=" << ctx.rdi() << ")\n";
    ctx.rax() = 0;
}

void orbis_syscall(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] syscall num=" << ctx.rax() << "\n";
    ctx.rax() = 0;
}

} // namespace ps4::runtime::orbis
