#include "runtime/orbis_hle.hpp"
#include "runtime/audio_backend.hpp"
#include "runtime/gpu_backend.hpp"
#include "runtime/pad_backend.hpp"
#include "runtime/heap_allocator.hpp"
#include "runtime/logger.hpp"
#include "runtime/module_manager.hpp"
#include "runtime/sync_manager.hpp"
#include "runtime/vfs_device.hpp"

#include <array>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>

namespace ps4::runtime::orbis {

namespace {

uint64_t g_next_direct_phys = 0x10000000ULL;
uint64_t g_next_direct_vaddr = 0x00800000ULL;
std::mutex g_cxa_guard_mutex;
std::condition_variable g_cxa_guard_cv;
std::unordered_map<uint64_t, uint8_t> g_cxa_guard_states;

} // namespace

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

void sceKernelClockGettime(CpuContext& ctx, MemorySpace& mem) {
    // rdi = clock_id, rsi = SceKernelTimespec* { int64_t tv_sec; int64_t tv_nsec; }
    RuntimeLogger::instance().record_hle_call("sceKernelClockGettime");
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    const auto secs = std::chrono::duration_cast<std::chrono::seconds>(now);
    const auto nsecs = std::chrono::duration_cast<std::chrono::nanoseconds>(now - secs);
    if (ctx.rsi() != 0) {
        mem.write64(ctx.rsi(), static_cast<uint64_t>(secs.count()));
        mem.write64(ctx.rsi() + 8, static_cast<uint64_t>(nsecs.count()));
    }
    ctx.rax() = 0;
}

void sceKernelGettimeofday(CpuContext& ctx, MemorySpace& mem) {
    // rdi = SceKernelTimeval* { int64_t tv_sec; int64_t tv_usec; }
    RuntimeLogger::instance().record_hle_call("sceKernelGettimeofday");
    const auto now = std::chrono::system_clock::now().time_since_epoch();
    const auto secs = std::chrono::duration_cast<std::chrono::seconds>(now);
    const auto usecs = std::chrono::duration_cast<std::chrono::microseconds>(now - secs);
    if (ctx.rdi() != 0) {
        mem.write64(ctx.rdi(), static_cast<uint64_t>(secs.count()));
        mem.write64(ctx.rdi() + 8, static_cast<uint64_t>(usecs.count()));
    }
    ctx.rax() = 0;
}

void sceKernelOpen(CpuContext& ctx, MemorySpace& mem) {
    std::string path;
    const uint64_t path_ptr = ctx.rdi();
    if (path_ptr != 0) {
        for (size_t i = 0; i < 1024; ++i) {
            uint8_t ch = 0;
            mem.read_bytes(path_ptr + i, &ch, 1);
            if (ch == 0) break;
            path.push_back(static_cast<char>(ch));
        }
    }
    const int32_t fd = VfsDevice::instance().open(path);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(fd));
}

void sceKernelRead(CpuContext& ctx, MemorySpace& mem) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const uint64_t dst_ptr = ctx.rsi();
    const size_t nbytes = static_cast<size_t>(ctx.rdx());

    std::vector<uint8_t> buf;
    const int64_t nread = VfsDevice::instance().read(fd, buf, nbytes);
    if (nread > 0 && dst_ptr != 0) {
        mem.write_bytes(dst_ptr, buf.data(), static_cast<size_t>(nread));
    }
    ctx.rax() = static_cast<uint64_t>(nread);
}

void sceKernelLseek(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const int64_t offset = static_cast<int64_t>(ctx.rsi());
    const int32_t whence = static_cast<int32_t>(ctx.rdx());
    ctx.rax() = static_cast<uint64_t>(VfsDevice::instance().lseek(fd, offset, whence));
}

void sceKernelClose(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(VfsDevice::instance().close(fd)));
}

void sceKernelWrite(CpuContext& ctx, MemorySpace& mem) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const uint64_t src_ptr = ctx.rsi();
    const size_t nbytes = static_cast<size_t>(ctx.rdx());
    // Permite escrita em stdout (1) e stderr (2); VFS de jogo é somente leitura.
    if (fd != 1 && fd != 2) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-1));
        return;
    }
    if (src_ptr != 0 && nbytes > 0) {
        std::string text(nbytes, '\0');
        mem.read_bytes(src_ptr, text.data(), nbytes);
        RuntimeLogger::instance().log(LogLevel::Info, "OrbisStdout", text);
    }
    ctx.rax() = static_cast<uint64_t>(nbytes);
}

namespace {

/// Preenche struct stat compatível com Orbis OS / FreeBSD (120 bytes; st_mode @ +8, st_size @ +72).
void write_orbis_stat(MemorySpace& mem, uint64_t sb_ptr, uint64_t file_size) {
    if (sb_ptr == 0) return;
    std::array<uint8_t, 120> sb{};
    const uint16_t mode = 0100644; // S_IFREG | 0644
    std::memcpy(sb.data() + 8, &mode, sizeof(mode));
    const int64_t sz = static_cast<int64_t>(file_size);
    std::memcpy(sb.data() + 72, &sz, sizeof(sz));
    mem.write_bytes(sb_ptr, sb.data(), sb.size());
}

std::string read_cstr_from_mem(MemorySpace& mem, uint64_t ptr) {
    std::string out;
    if (ptr == 0) return out;
    for (size_t i = 0; i < 1024; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(ptr + i, &ch, 1);
        if (ch == 0) break;
        out.push_back(static_cast<char>(ch));
    }
    return out;
}

} // namespace

void sceKernelStat(CpuContext& ctx, MemorySpace& mem) {
    const std::string path = read_cstr_from_mem(mem, ctx.rdi());
    const uint64_t sb_ptr = ctx.rsi();
    uint64_t sz = 0;
    if (!VfsDevice::instance().stat(path, sz)) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-2)); // -ENOENT
        return;
    }
    write_orbis_stat(mem, sb_ptr, sz);
    ctx.rax() = 0;
}

void sceKernelFstat(CpuContext& ctx, MemorySpace& mem) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const uint64_t sb_ptr = ctx.rsi();
    uint64_t sz = 0;
    if (!VfsDevice::instance().fstat(fd, sz)) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-9)); // -EBADF
        return;
    }
    write_orbis_stat(mem, sb_ptr, sz);
    ctx.rax() = 0;
}

void sceKernelLoadStartModule(CpuContext& ctx, MemorySpace& mem) {
    // System V AMD64 ABI: rdi=path, rsi=args, rdx=argp, rcx=flags, r8=opts, r9=resOut
    const std::string path = read_cstr_from_mem(mem, ctx.rdi());
    const uint64_t res_out_ptr = ctx.regs[9];
    const int32_t handle = ModuleManager::instance().load_module(path);
    if (res_out_ptr != 0) {
        const uint32_t zero = 0;
        mem.write_bytes(res_out_ptr, &zero, sizeof(zero));
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(handle));
}

void sceKernelStopUnloadModule(CpuContext& ctx, MemorySpace& mem) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint64_t res_out_ptr = ctx.regs[9];
    const int32_t status = ModuleManager::instance().unload_module(handle);
    if (res_out_ptr != 0) {
        const uint32_t zero = 0;
        mem.write_bytes(res_out_ptr, &zero, sizeof(zero));
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(status));
}

void sceKernelDlsym(CpuContext& ctx, MemorySpace& mem) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const std::string sym = read_cstr_from_mem(mem, ctx.rsi());
    const uint64_t addr_out_ptr = ctx.rdx();
    uint64_t addr = 0;
    if (!ModuleManager::instance().resolve_symbol(handle, sym, addr)) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-2));
        return;
    }
    if (addr_out_ptr != 0) {
        mem.write64(addr_out_ptr, addr);
    }
    ctx.rax() = 0;
}

void sceSaveDataInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
    if (VfsDevice::instance().savedata_root().empty()) {
        VfsDevice::instance().mount_savedata("savedata0");
    }
    ctx.rax() = 0;
}

void sceSaveDataMount(CpuContext& ctx, MemorySpace& mem) {
    // System V AMD64 ABI: rdi=mountParam, rsi=mountResult (char mountPoint[16] @ +0)
    const std::string root = VfsDevice::instance().savedata_root().empty()
        ? "savedata0"
        : VfsDevice::instance().savedata_root();
    VfsDevice::instance().mount_savedata(root);
    const uint64_t mount_res_ptr = ctx.rsi();
    if (mount_res_ptr != 0) {
        std::array<char, 16> mp{};
        std::memcpy(mp.data(), "/savedata0", 11);
        mem.write_bytes(mount_res_ptr, mp.data(), mp.size());
    }
    ctx.rax() = 0;
}

void sceSaveDataUmount(CpuContext& ctx, MemorySpace& /*mem*/) {
    VfsDevice::instance().umount_savedata();
    ctx.rax() = 0;
}

void sceSaveDataDelete(CpuContext& ctx, MemorySpace& /*mem*/) {
    VfsDevice::instance().delete_savedata();
    ctx.rax() = 0;
}

void sceKernelAllocateDirectMemory(CpuContext& ctx, MemorySpace& mem) {
    // System V AMD64 ABI: rdi=searchStart, rsi=searchEnd, rdx=len, rcx=alignment, r8=memoryType, r9=physAddrOut
    const uint64_t len = ctx.rdx();
    const uint64_t align = (ctx.rcx() > 0) ? ctx.rcx() : 0x4000ULL;
    const uint64_t phys_out_ptr = ctx.regs[9];

    g_next_direct_phys = (g_next_direct_phys + align - 1) & ~(align - 1);
    const uint64_t allocated_phys = g_next_direct_phys;
    g_next_direct_phys += len;

    if (phys_out_ptr != 0) {
        mem.write64(phys_out_ptr, allocated_phys);
    }
    ctx.rax() = 0; // SCE_OK
}

void sceKernelMapDirectMemory(CpuContext& ctx, MemorySpace& mem) {
    // System V AMD64 ABI: rdi=addrInOut*, rsi=len, rdx=prot, rcx=flags, r8=directMemoryStart, r9=alignment
    const uint64_t addr_inout_ptr = ctx.rdi();
    const uint64_t len = ctx.rsi();
    const uint64_t align = (ctx.regs[9] > 0) ? ctx.regs[9] : 0x4000ULL;

    g_next_direct_vaddr = (g_next_direct_vaddr + align - 1) & ~(align - 1);
    const uint64_t mapped_vaddr = g_next_direct_vaddr;
    g_next_direct_vaddr += len;

    if (addr_inout_ptr != 0) {
        mem.write64(addr_inout_ptr, mapped_vaddr);
    }
    ctx.rax() = 0; // SCE_OK
}

void scePthreadMutexInit(CpuContext& ctx, MemorySpace& mem) {
    // rdi = ScePthreadMutex*
    const uint64_t handle = SyncManager::instance().create_mutex();
    if (ctx.rdi() != 0) {
        mem.write64(ctx.rdi(), handle);
    }
    ctx.rax() = 0;
}

void scePthreadMutexLock(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = (ctx.rdi() != 0) ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(SyncManager::instance().lock_mutex(handle)));
}

void scePthreadMutexUnlock(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = (ctx.rdi() != 0) ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(SyncManager::instance().unlock_mutex(handle)));
}

void scePthreadMutexDestroy(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = (ctx.rdi() != 0) ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(SyncManager::instance().destroy_mutex(handle)));
}

void sceKernelCreateSema(CpuContext& ctx, MemorySpace& mem) {
    // rdi = SceKernelSema*, rdx = initCount, rcx = maxCount
    const uint64_t handle = SyncManager::instance().create_sema(
        static_cast<int32_t>(ctx.rdx()), static_cast<int32_t>(ctx.rcx()));
    if (ctx.rdi() != 0) {
        mem.write64(ctx.rdi(), handle);
    }
    ctx.rax() = 0;
}

void sceKernelWaitSema(CpuContext& ctx, MemorySpace& /*mem*/) {
    // rdi = SceKernelSema, rsi = needCount
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(
        SyncManager::instance().wait_sema(ctx.rdi(), static_cast<int32_t>(ctx.rsi()))));
}

void sceKernelSignalSema(CpuContext& ctx, MemorySpace& /*mem*/) {
    // rdi = SceKernelSema, rsi = signalCount
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(
        SyncManager::instance().signal_sema(ctx.rdi(), static_cast<int32_t>(ctx.rsi()))));
}

void sceKernelDeleteSema(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(
        SyncManager::instance().delete_sema(ctx.rdi())));
}

void scePthreadCreate(CpuContext& ctx, MemorySpace& mem) {
    // rdi = ScePthread*, rdx = start_routine (vaddr), rcx = arg
    RuntimeLogger::instance().record_hle_call("scePthreadCreate");
    const uint64_t start_vaddr = ctx.rdx();
    const uint64_t arg = ctx.rcx();
    const auto fn = SyncManager::instance().find_function(start_vaddr);
    const uint64_t stack_top = mem.base() + mem.size() - 0x10000ULL;

    const uint64_t handle = SyncManager::instance().create_thread([fn, arg, stack_top, &mem]() -> uint64_t {
        if (!fn) {
            return arg;
        }
        CpuContext thread_ctx{};
        thread_ctx.rdi() = arg;
        thread_ctx.rsp() = stack_top;
        fn(thread_ctx, mem);
        return thread_ctx.rax();
    });
    if (ctx.rdi() != 0) {
        mem.write64(ctx.rdi(), handle);
    }
    ctx.rax() = 0;
}

void scePthreadJoin(CpuContext& ctx, MemorySpace& mem) {
    // rdi = ScePthread, rsi = void** value_ptr
    uint64_t ret_val = 0;
    const int32_t rc = SyncManager::instance().join_thread(ctx.rdi(), &ret_val);
    if (rc == 0 && ctx.rsi() != 0) {
        mem.write64(ctx.rsi(), ret_val);
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(rc));
}

void scePthreadSelf(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = SyncManager::instance().current_thread_id();
}

void sceSysmoduleLoadModule(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = 0;
}

void sceUserServiceInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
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
    ctx.rax() = 0;
}

void sceVideoOutOpen(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceVideoOutOpen");
    ctx.rax() = static_cast<uint64_t>(
        gpu::VideoOutDevice::instance().open(static_cast<int32_t>(ctx.rdi())));
}

void sceVideoOutRegisterBuffers(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint32_t start_idx = static_cast<uint32_t>(ctx.rsi());
    const uint32_t count = static_cast<uint32_t>(ctx.rcx());
    ctx.rax() = static_cast<uint64_t>(
        gpu::VideoOutDevice::instance().register_buffers(handle, start_idx, count));
}

void sceVideoOutSubmitFlip(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint32_t buf_idx = static_cast<uint32_t>(ctx.rsi());
    ctx.rax() = static_cast<uint64_t>(
        gpu::VideoOutDevice::instance().submit_flip(handle, buf_idx));
}

void sceGnmSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceGnmSubmitCommandBuffers");
    const uint32_t count = static_cast<uint32_t>(ctx.rdi());
    const uint64_t cmd_addrs_ptr = ctx.rsi();
    const uint64_t cmd_sizes_ptr = ctx.rdx();
    gpu::VideoOutDevice::instance().submit_gnm_commands(mem, count, cmd_addrs_ptr, cmd_sizes_ptr);
    ctx.rax() = 0;
}

void sceAgcInit(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceAgcInit");
    gpu::VideoOutDevice::instance().set_graphics_api(gpu::GraphicsApiKind::ProsperoAgc);
    ctx.rax() = 0;
}

void sceAgcDriverSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceAgcDriverSubmitCommandBuffers");
    const uint32_t count = static_cast<uint32_t>(ctx.rdi());
    const uint64_t cmd_addrs_ptr = ctx.rsi();
    const uint64_t cmd_sizes_ptr = ctx.rdx();
    gpu::VideoOutDevice::instance().submit_agc_commands(mem, count, cmd_addrs_ptr, cmd_sizes_ptr);
    ctx.rax() = 0;
}

void scePadInit(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(pad::PadDevice::instance().init()));
}

void scePadOpen(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t h = pad::PadDevice::instance().open(
        static_cast<int32_t>(ctx.rdi()),
        static_cast<int32_t>(ctx.rsi()),
        static_cast<int32_t>(ctx.rdx()));
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(h));
}

void scePadReadState(CpuContext& ctx, MemorySpace& mem) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint64_t data_ptr = ctx.rsi();
    const int32_t res = pad::PadDevice::instance().read_state(handle, mem, data_ptr);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(res));
}

void sceAudioOutOpen(CpuContext& ctx, MemorySpace& /*mem*/) {
    // System V AMD64 ABI: rdi=userId, rsi=type, rdx=index, rcx=len, r8=freq, r9=param
    const int32_t h = audio::AudioOutDevice::instance().open(
        static_cast<int32_t>(ctx.rdi()),
        static_cast<int32_t>(ctx.rsi()),
        static_cast<int32_t>(ctx.rdx()),
        static_cast<uint32_t>(ctx.rcx()),
        static_cast<uint32_t>(ctx.regs[8]),
        static_cast<uint32_t>(ctx.regs[9]));
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(h));
}

void sceAudioOutOutput(CpuContext& ctx, MemorySpace& mem) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint64_t pcm_ptr = ctx.rsi();
    const int32_t res = audio::AudioOutDevice::instance().output(handle, mem, pcm_ptr);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(res));
}

void sceAudioOutClose(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const int32_t res = audio::AudioOutDevice::instance().close(handle);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(res));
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

void scec_malloc(CpuContext& ctx, MemorySpace& mem) {
    ctx.rax() = HeapAllocator::instance().alloc(mem, static_cast<size_t>(ctx.rdi()));
}

void scec_free(CpuContext& ctx, MemorySpace& /*mem*/) {
    HeapAllocator::instance().free(ctx.rdi());
    ctx.rax() = 0;
}

void scec_calloc(CpuContext& ctx, MemorySpace& mem) {
    ctx.rax() = HeapAllocator::instance().calloc(
        mem, static_cast<size_t>(ctx.rdi()), static_cast<size_t>(ctx.rsi()));
}

void scec_realloc(CpuContext& ctx, MemorySpace& mem) {
    ctx.rax() = HeapAllocator::instance().realloc(
        mem, ctx.rdi(), static_cast<size_t>(ctx.rsi()));
}

void scec_memcpy(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t src = ctx.rsi();
    const size_t n = static_cast<size_t>(ctx.rdx());
    if (n > 0 && dst != 0 && src != 0) {
        std::vector<uint8_t> tmp(n);
        mem.read_bytes(src, tmp.data(), n);
        mem.write_bytes(dst, tmp.data(), n);
    }
    ctx.rax() = dst;
}

void scec_memset(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint8_t val = static_cast<uint8_t>(ctx.rsi() & 0xFF);
    const size_t n = static_cast<size_t>(ctx.rdx());
    if (n > 0 && dst != 0) {
        std::vector<uint8_t> buf(n, val);
        mem.write_bytes(dst, buf.data(), n);
    }
    ctx.rax() = dst;
}

void scec_memcmp(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t s1 = ctx.rdi();
    const uint64_t s2 = ctx.rsi();
    const size_t n = static_cast<size_t>(ctx.rdx());
    if (n == 0) {
        ctx.rax() = 0;
        return;
    }
    std::vector<uint8_t> b1(n), b2(n);
    mem.read_bytes(s1, b1.data(), n);
    mem.read_bytes(s2, b2.data(), n);
    int32_t res = 0;
    for (size_t i = 0; i < n; ++i) {
        if (b1[i] != b2[i]) {
            res = (b1[i] < b2[i]) ? -1 : 1;
            break;
        }
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(res));
}

void scec_strcmp(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t s1 = ctx.rdi();
    const uint64_t s2 = ctx.rsi();
    int32_t res = 0;
    for (size_t i = 0; i < 65536; ++i) {
        uint8_t c1 = 0, c2 = 0;
        mem.read_bytes(s1 + i, &c1, 1);
        mem.read_bytes(s2 + i, &c2, 1);
        if (c1 != c2) {
            res = (c1 < c2) ? -1 : 1;
            break;
        }
        if (c1 == 0) break;
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(res));
}

void scec_strncmp(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t s1 = ctx.rdi();
    const uint64_t s2 = ctx.rsi();
    const size_t n = static_cast<size_t>(ctx.rdx());
    int32_t result = 0;
    for (size_t i = 0; i < n; ++i) {
        uint8_t c1 = 0, c2 = 0;
        mem.read_bytes(s1 + i, &c1, 1);
        mem.read_bytes(s2 + i, &c2, 1);
        if (c1 != c2) { result = c1 < c2 ? -1 : 1; break; }
        if (c1 == 0) break;
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(result));
}

void scec_strcpy(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t src = ctx.rsi();
    for (size_t i = 0; i < 65536; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(src + i, &ch, 1);
        mem.write_bytes(dst + i, &ch, 1);
        if (ch == 0) break;
    }
    ctx.rax() = dst;
}

void scec_cxa_guard_acquire(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t guard = ctx.rdi();
    uint8_t initialized = 0;
    mem.read_bytes(guard, &initialized, 1);
    if (initialized != 0) { ctx.rax() = 0; return; }
    std::unique_lock<std::mutex> lock(g_cxa_guard_mutex);
    auto& state = g_cxa_guard_states[guard]; // 0=uninitialized, 1=initializing, 2=initialized
    g_cxa_guard_cv.wait(lock, [&state] { return state != 1; });
    if (state == 2) { ctx.rax() = 0; return; }
    state = 1;
    ctx.rax() = 1;
}

void scec_cxa_guard_release(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t guard = ctx.rdi();
    const uint8_t initialized = 1;
    mem.write_bytes(guard, &initialized, 1);
    {
        std::lock_guard<std::mutex> lock(g_cxa_guard_mutex);
        g_cxa_guard_states[guard] = 2;
    }
    g_cxa_guard_cv.notify_all();
    ctx.rax() = 0;
}

void scec_memalign(CpuContext& ctx, MemorySpace& mem) {
    const size_t align = static_cast<size_t>(ctx.rdi());
    const size_t size = static_cast<size_t>(ctx.rsi());
    ctx.rax() = HeapAllocator::instance().alloc(mem, size, align);
}

void scec_reallocalign(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t old_ptr = ctx.rdi();
    const size_t size = static_cast<size_t>(ctx.rsi());
    const size_t align = static_cast<size_t>(ctx.rdx());
    ctx.rax() = HeapAllocator::instance().realloc_aligned(mem, old_ptr, size, align);
}

void scec_atan2f(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.xmm[0].f32[0] = std::atan2(ctx.xmm[0].f32[0], ctx.xmm[1].f32[0]);
}

void scec_atan2(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.xmm[0].f64[0] = std::atan2(ctx.xmm[0].f64[0], ctx.xmm[1].f64[0]);
}

void orbis_syscall(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t num = ctx.rax();
    switch (num) {
        case 3:   sceKernelRead(ctx, mem); break;          // sys_read
        case 4:   sceKernelWrite(ctx, mem); break;         // sys_write
        case 5:   sceKernelOpen(ctx, mem); break;          // sys_open
        case 6:   sceKernelClose(ctx, mem); break;         // sys_close
        case 188: sceKernelStat(ctx, mem); break;          // sys_stat
        case 189: sceKernelFstat(ctx, mem); break;         // sys_fstat
        case 232: sceKernelClockGettime(ctx, mem); break;  // sys_clock_gettime
        case 478: sceKernelLseek(ctx, mem); break;         // sys_lseek
        default:
            RuntimeLogger::instance().record_unknown_syscall(num);
            ctx.rax() = 0;
            break;
    }
}

} // namespace ps4::runtime::orbis
