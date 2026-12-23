#include "runtime/orbis_hle.hpp"

#include <chrono>
#include <iostream>
#include <string>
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

void sceSysmoduleLoadModule(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] sceSysmoduleLoadModule(id=0x" << std::hex << ctx.rdi() << std::dec << ")\n";
    ctx.rax() = 0;
}

void sceUserServiceInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] sceUserServiceInitialize()\n";
    ctx.rax() = 0;
}

void sceUserServiceGetInitialUser(CpuContext& ctx, MemorySpace& mem) {
    if (ctx.rdi() != 0) {
        const uint32_t default_user_id = 1;
        mem.write_bytes(ctx.rdi(), &default_user_id, sizeof(default_user_id));
    }
    ctx.rax() = 0;
}

void sceNetInit(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] sceNetInit()\n";
    ctx.rax() = 0;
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

void scec_puts(CpuContext& ctx, MemorySpace& mem) {
    std::string s;
    uint64_t addr = ctx.rdi();
    for (size_t i = 0; i < 4096; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(addr + i, &ch, 1);
        if (ch == 0) break;
        s.push_back(static_cast<char>(ch));
    }
    std::cout << s << "\n";
    ctx.rax() = s.size();
}

void scec_strlen(CpuContext& ctx, MemorySpace& mem) {
    size_t len = 0;
    uint64_t addr = ctx.rdi();
    for (; len < 65536; ++len) {
        uint8_t ch = 0;
        mem.read_bytes(addr + len, &ch, 1);
        if (ch == 0) break;
    }
    ctx.rax() = len;
}

void orbis_syscall(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::cout << "[OrbisHLE] syscall num=" << ctx.rax() << "\n";
    ctx.rax() = 0;
}

} // namespace ps4::runtime::orbis
