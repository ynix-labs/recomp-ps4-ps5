#include "runtime/cpu_context.hpp"
#include "runtime/audio_backend.hpp"
#include "runtime/gcn_shader.hpp"
#include "runtime/gpu_backend.hpp"
#include "runtime/heap_allocator.hpp"
#include "runtime/spirv_emitter.hpp"
#include "runtime/logger.hpp"
#include "runtime/module_manager.hpp"
#include "runtime/orbis_hle.hpp"
#include "runtime/sync_manager.hpp"
#include "runtime/pad_backend.hpp"
#include "runtime/sync_manager.hpp"
#include "runtime/vfs_device.hpp"

#include <cassert>
#include <atomic>
#include <thread>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::vector<uint64_t> g_exit_order;
void guest_exit_first(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace&) {
    g_exit_order.push_back(ctx.rdi());
}
void guest_exit_second(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace&) {
    g_exit_order.push_back(ctx.rdi());
}
uint64_t g_exception_destructor_arg = 0;
uint32_t g_once_callback_calls = 0;
void guest_exception_destructor(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace&) {
    g_exception_destructor_arg = ctx.rdi();
}
void guest_once_callback(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace& mem) {
    ++g_once_callback_calls;
    assert(ctx.rsp() == 0x0040EFF8);
    mem.write64(ctx.rdi(), 42);
    ctx.rax() = 1;
}

uint32_t make_pm4_type3(uint8_t opcode, uint16_t payload_dwords) {
    return (3u << 30) | (static_cast<uint32_t>(payload_dwords - 1) << 16) |
           (static_cast<uint32_t>(opcode) << 8);
}

} // namespace

int main() {
    {
        ps4::runtime::CpuContext ctx{};
        assert(ctx.rflags() == 0x2);
        ctx.cf = true;
        ctx.pf = true;
        ctx.zf = true;
        ctx.sf = true;
        ctx.of = true;
        assert(ctx.rflags() == 0x8C7);
    }

    {
        using namespace ps4::runtime;
        MemorySpace mem(0x10000, 0);
        mem.configure_dynamic_range(0x1000, 0xF000);
        const uint64_t tls = mem.map_dynamic(0x1000, 0x1000, 3, 0);
        assert(tls == 0x1000);
        CpuContext ctx{};
        ctx.fs_base = tls + 0x800;
        mem.write32(ctx.fs_base - 24, 7);
        assert(mem.read32(ctx.fs_base - 24) == 7);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x10000, 0);
        CpuContext ctx{};
        ctx.fs_base = 0x3000;
        ctx.rdi() = 0x100;
        mem.write64(ctx.rdi(), 0);
        mem.write64(ctx.rdi() + 8, 0x1F0);
        orbis::tls_get_addr(ctx, mem);
        assert(ctx.rax() == 0x31F0);

        mem.write64(ctx.rdi(), 2);
        bool rejected_module = false;
        try {
            orbis::tls_get_addr(ctx, mem);
        } catch (const std::runtime_error& error) {
            rejected_module = std::string(error.what()).find("TLS module 2") != std::string::npos;
        }
        assert(rejected_module);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x10000, 0x400000);
        mem.add_region({0x401000, 0x405000, 0, 5, 0, 0x10});
        mem.add_region({0x408000, 0x40A000, 0, 3, 0, 0x10});
        CpuContext ctx{};
        ctx.rdi() = 0x402000;
        ctx.rsi() = 1;
        ctx.rdx() = 0x406000;
        orbis::sceKernelGetModuleInfoFromAddr(ctx, mem);
        assert(ctx.rax() == 0);
        assert(mem.read64(ctx.rdx()) == 424);
        char name[10]{};
        mem.read_bytes(ctx.rdx() + 8, name, 9);
        assert(std::string(name) == "eboot.bin");
        assert(mem.read32(ctx.rdx() + 416) == 2);
        assert(mem.read64(ctx.rdx() + 352) == 0x401000);
        assert(mem.read32(ctx.rdx() + 360) == 0x4000);
        assert(mem.read64(ctx.rdx() + 368) == 0x408000);

        ctx.rsi() = 3;
        orbis::sceKernelGetModuleInfoFromAddr(ctx, mem);
        assert(ctx.rax() == 0x80020016);
        ctx.rsi() = 0;
        ctx.rdx() = 0;
        orbis::sceKernelGetModuleInfoFromAddr(ctx, mem);
        assert(ctx.rax() == 0x8002000E);
        ctx.rdx() = 0x406000;
        ctx.rdi() = 0x700000;
        orbis::sceKernelGetModuleInfoFromAddr(ctx, mem);
        assert(ctx.rax() == 0x80020003);
    }
    {
        ps4::runtime::CpuContext ctx{};
        ps4::runtime::MemorySpace mem(0x1000, 0);
        ctx.rax() = 0xFFFFFFFFFFFFFFFFULL;
        ps4::runtime::orbis::is_signal_return(ctx, mem);
        assert(ctx.rax() == 0);
    }
    {
        ps4::runtime::CpuContext ctx{};
        ps4::runtime::MemorySpace mem(0x1000, 0);
        ctx.rdi() = 0xA0020008;
        ps4::runtime::orbis::sceKernelDebugRaiseExceptionOnReleaseMode(ctx, mem);
        assert(ctx.rax() == 0);
    }
    {
        ps4::runtime::CpuContext ctx{};
        ps4::runtime::MemorySpace mem(0x1000, 0);
        ctx.rdi() = 0xA0020008;
        ctx.rax() = 0xFFFFFFFFFFFFFFFFULL;
        ps4::runtime::orbis::sceKernelDebugRaiseException(ctx, mem);
        assert(ctx.rax() == 0);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x10000, 0x400000);
        mem.add_region({0x401000, 0x405000, 0, 3, 0, 0x10});
        CpuContext ctx{};
        ctx.rdi() = 0x402123;
        ctx.rsi() = 0x1000;
        ctx.rdx() = 1; // MS_ASYNC
        orbis::msync(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = 0x402123;
        ctx.rsi() = 0;
        ctx.rdx() = 0; // MS_SYNC, flush the containing region
        orbis::msync(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = 0x402000;
        ctx.rsi() = 0x1000;
        ctx.rdx() = 3; // MS_ASYNC | MS_INVALIDATE is invalid
        orbis::msync(ctx, mem);
        assert(ctx.rax() == 22);
        ctx.rdx() = 4; // Unknown flag
        orbis::msync(ctx, mem);
        assert(ctx.rax() == 22);
        ctx.rdx() = 0;
        ctx.rdi() = 0x404000;
        ctx.rsi() = 0x2000; // Crosses the mapped region end
        orbis::msync(ctx, mem);
        assert(ctx.rax() == 12);
        ctx.rdi() = UINT64_MAX - 7;
        ctx.rsi() = 16;
        orbis::msync(ctx, mem);
        assert(ctx.rax() == 22);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x1000, 0);
        CpuContext ctx{};
        ctx.rdi() = 0x100;
        orbis::sigfillset(ctx, mem);
        assert(ctx.rax() == 0);
        std::array<uint8_t, 16> signal_set{};
        mem.read_bytes(ctx.rdi(), signal_set.data(), signal_set.size());
        for (const uint8_t byte : signal_set) assert(byte == 0xFF);

        ctx.rdi() = 0;
        orbis::sigfillset(ctx, mem);
        assert(ctx.rax() == 22);
    }
    {
        ps4::runtime::CpuContext ctx{};
        ps4::runtime::MemorySpace mem(0x1000, 0);
        ps4::runtime::orbis::getpagesize(ctx, mem);
        assert(ctx.rax() == 0x1000);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x10000, 0);
        CpuContext ctx{};
        ctx.rdi() = 0;
        ctx.rsi() = 0x1000;
        ctx.rdx() = 3;
        ctx.rcx() = 0x1002; // MAP_PRIVATE | MAP_ANON
        ctx.regs[8] = UINT64_MAX; // fd = -1
        ctx.regs[9] = 0;
        orbis::mmap(ctx, mem);
        assert(ctx.rax() != UINT64_MAX && (ctx.rax() & 0xFFF) == 0);
        mem.write64(ctx.rax(), 0x123456789ABCDEF0ULL);
        assert(mem.read64(ctx.rax()) == 0x123456789ABCDEF0ULL);

        ctx.rdi() = 0;
        ctx.rsi() = 0x1000;
        ctx.rdx() = 3;
        ctx.rcx() = 0x1001; // Unsupported shared mapping
        ctx.regs[8] = UINT64_MAX;
        ctx.regs[9] = 0;
        orbis::mmap(ctx, mem);
        assert(ctx.rax() == UINT64_MAX);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x1000, 0);
        CpuContext ctx{};
        std::array<uint8_t, 16> requested{};
        requested.fill(0xFF);
        mem.write_bytes(0x100, requested.data(), requested.size());
        ctx.rdi() = 3; // SIG_SETMASK
        ctx.rsi() = 0x100;
        ctx.rdx() = 0x200;
        orbis::sigprocmask(ctx, mem);
        assert(ctx.rax() == 0);
        std::array<uint8_t, 16> old_mask{};
        mem.read_bytes(0x200, old_mask.data(), old_mask.size());
        for (const uint8_t byte : old_mask) assert(byte == 0);
        for (size_t i = 0; i < ctx.signal_mask.size(); ++i) {
            const uint8_t expected = (i == 1 || i == 2) ? 0xFE : 0xFF;
            assert(ctx.signal_mask[i] == expected);
        }

        ctx.rdi() = 1; // SIG_BLOCK
        ctx.rsi() = 0x100;
        ctx.rdx() = 0;
        orbis::sigprocmask(ctx, mem);
        assert(ctx.rax() == 0 && ctx.signal_mask[0] == 0xFF);

        ctx.rdi() = 9; // Invalid action
        ctx.rsi() = 0x100;
        orbis::sigprocmask(ctx, mem);
        assert(ctx.rax() == 22);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(0x4000, 0);
        CpuContext ctx{};
        ctx.x87_control_word = 0x027F;
        ctx.x87_status_word = 0x1234;
        ctx.x87_tag_word = 0x81;
        ctx.x87_opcode = 0x456;
        ctx.x87_instruction_pointer = 0x1122334455667788ULL;
        ctx.x87_data_pointer = 0x8877665544332211ULL;
        ctx.mxcsr = 0x1FA0;
        ctx.x87_st[3][7] = 0xA5;
        ctx.xmm[7].u8[15] = 0x5A;
        mem.fxsave(ctx, 0x1000);
        uint16_t saved_control = 0;
        mem.read_bytes(0x1000, &saved_control, sizeof(saved_control));
        assert(saved_control == 0x027F);
        assert(mem.read32(0x1018) == 0x1FA0);
        assert(mem.read64(0x1000 + 160 + 7 * 16 + 8) == 0x5A00000000000000ULL);

        ctx.x87_control_word = 0;
        ctx.x87_status_word = 0;
        ctx.mxcsr = 0;
        ctx.x87_st[3][7] = 0;
        ctx.xmm[7].u8[15] = 0;
        mem.fxrstor(ctx, 0x1000);
        assert(ctx.x87_control_word == 0x027F && ctx.x87_status_word == 0x1234);
        assert(ctx.x87_opcode == 0x456 && ctx.x87_tag_word == 0x81);
        assert(ctx.x87_instruction_pointer == 0x55667788ULL);
        assert(ctx.x87_data_pointer == 0x44332211ULL);
        assert(ctx.mxcsr == 0x1FA0 && ctx.x87_st[3][7] == 0xA5 && ctx.xmm[7].u8[15] == 0x5A);
    }
    {
        ps4::runtime::MemorySpace mem(8, 0x1000);
        mem.set_guest_pc(0x1234);
        uint8_t byte = 0;
        bool diagnosed = false;
        try {
            mem.read_bytes(0x1008, &byte, 1);
        } catch (const std::out_of_range& error) {
            const std::string message = error.what();
            diagnosed = message.find("read caller=") != std::string::npos &&
                        message.find("guest_pc=0x1234") != std::string::npos &&
                        message.find("size=1") != std::string::npos;
        }
        assert(diagnosed);
    }
    {
        using namespace ps4::runtime;
        MemorySpace mem(4096, 0);
        CpuContext ctx{};
        ctx.rbp() = 256;
        mem.write64(ctx.rbp() - 32, 0xABCDEF);
        ctx.rsp() = 128;
        mem.write64(ctx.rsp(), 0x12345678);
        ctx.rdi() = 64;
        orbis::scePthreadMutexLock(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(64) != 0);
        orbis::scePthreadMutexUnlock(ctx, mem);
        assert(ctx.rax() == 0);
        orbis::scePthreadMutexDestroy(ctx, mem);
        assert(ctx.rax() == 0);
        bool failed = false;
        try { orbis::scec_stack_chk_fail(ctx, mem); }
        catch (const std::runtime_error& error) {
            const std::string message = error.what();
            failed = message.find("saved_at_RBP_minus_32=11259375") != std::string::npos &&
                     message.find("return=0x12345678") != std::string::npos &&
                     message.find("guest_stack=[0x12345678") != std::string::npos;
        }
        assert(failed);
    }

    {
        using namespace ps4::runtime;
        MemorySpace mem(4096, 0);
        CpuContext ctx{};
        ctx.rdi() = 64;
        orbis::pthread_key_create(ctx, mem);
        assert(ctx.rax() == 0);
        const uint32_t key = mem.read32(64);
        auto& sync = SyncManager::instance();
        assert(sync.set_key(key, 123) == 0);
        std::thread worker([&] {
            assert(sync.get_key(key) == 0);
            assert(sync.set_key(key, 456) == 0);
            assert(sync.get_key(key) == 456);
        });
        worker.join();
        assert(sync.get_key(key) == 123);
        ctx.rdi() = key;
        orbis::pthread_getspecific(ctx, mem);
        assert(ctx.rax() == 123);
        orbis::pthread_key_delete(ctx, mem);
        assert(ctx.rax() == 0 && sync.get_key(key) == 0);
        assert(sync.set_key(key, 1) == 22);
        assert(sync.delete_key(key) == 22);
    }

    {
        using namespace ps4::runtime;
        MemorySpace mem(4096, 0);
        CpuContext ctx{};
        ctx.rdi() = 64;
        orbis::libc_cnd_init(ctx, mem);
        assert(ctx.rax() == 0);
        const auto condition = mem.read64(64);
        auto& sync = SyncManager::instance();
        const auto mutex = sync.create_mutex();
        assert(sync.lock_mutex(mutex) == 0);
        assert(sync.lock_mutex(mutex) == 35); // EDEADLK: same thread cannot relock a normal mutex.
        assert(sync.unlock_mutex(mutex) == 0);
        std::atomic<bool> ready{false};
        std::thread waiter([&] {
            assert(sync.lock_mutex(mutex) == 0);
            ready.store(true);
            const std::chrono::nanoseconds timeout = std::chrono::seconds(5);
            assert(sync.wait_condition(condition, mutex, &timeout) == 0);
            assert(sync.unlock_mutex(mutex) == 0);
        });
        while (!ready.load()) std::this_thread::yield();
        assert(sync.lock_mutex(mutex) == 0);
        assert(sync.notify_condition(condition, true) == 0);
        assert(sync.unlock_mutex(mutex) == 0);
        waiter.join();
        assert(sync.destroy_mutex(mutex) == 0);
        ctx.rdi() = 64;
        orbis::libc_cnd_destroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(64) == 0);
        ctx.rdi() = 72;
        orbis::pthread_cond_init(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(72) != 0);
        orbis::pthread_cond_signal(ctx, mem);
        assert(ctx.rax() == 0);
        orbis::pthread_cond_destroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(72) == 0);
        ctx.rdi() = 0;
        ctx.rsi() = 0;
        ctx.rdx() = 0;
        orbis::scePthreadCondInit(ctx, mem);
        assert(ctx.rax() == 0x80020016);
        ctx.rdi() = 80;
        orbis::scePthreadCondInit(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(80) != 0);
        assert(ps4::runtime::SyncManager::instance().destroy_condition(mem.read64(80)) == 0);
    }
    {
        ps4::runtime::MemorySpace mem(4096, 0);
        mem.write64(64, 7);
        assert(mem.atomic_alu(64, 5, 8, 0) == 7 && mem.read64(64) == 12);
        assert(mem.atomic_alu(64, 3, 8, 5) == 12 && mem.read64(64) == 9);
        assert(mem.atomic_alu(64, 0xff, 1, 6) == 9 && mem.read64(64) == 246);
        assert(mem.atomic_compare_exchange(64, 246, 42, 4) == 246 && mem.read64(64) == 42);
        assert(mem.atomic_compare_exchange(64, 7, 99, 4) == 42 && mem.read64(64) == 42);
        uint64_t expected_low = 0x1122334455667788ULL;
        uint64_t expected_high = 0x99AABBCCDDEEFF00ULL;
        mem.write64(80, expected_low);
        mem.write64(88, expected_high);
        assert(mem.atomic_compare_exchange128(80, expected_low, expected_high,
                                               0x0102030405060708ULL, 0x1112131415161718ULL));
        assert(mem.read64(80) == 0x0102030405060708ULL && mem.read64(88) == 0x1112131415161718ULL);
        expected_low = 7;
        expected_high = 9;
        assert(!mem.atomic_compare_exchange128(80, expected_low, expected_high, 1, 2));
        assert(expected_low == 0x0102030405060708ULL && expected_high == 0x1112131415161718ULL);
    }
    {
        ps4::runtime::MemorySpace mem(16 * 1024 * 1024, 0x00400000);
        ps4::runtime::HeapAllocator::instance().reset_for_tests();
        ps4::runtime::CpuContext ctx{};
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_operator_new(ctx, mem);
        assert(ctx.rax() != 0 && (ctx.rax() % 16) == 0);
        ps4::runtime::orbis::scec_free(ctx, mem);
        ps4::runtime::HeapAllocator::instance().reset_for_tests();
    }

    {
        ps4::runtime::CpuContext ctx{};
        ps4::runtime::MemorySpace mem(4096, 0);
        ctx.rdi() = 128; ctx.rsi() = 132;
        ps4::runtime::orbis::sceKernelGetOperationMode(ctx, mem);
        assert(ctx.rax() == 0 && mem.read32(128) == 2 && mem.read32(132) == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::sceKernelGetOperationMode(ctx, mem);
        assert(ctx.rax() != 0);
    }

    {
        ps4::runtime::CpuContext ctx{};
        ps4::runtime::MemorySpace mem(4096, 0);
        ctx.rax() = 0xBAD;
        ps4::runtime::orbis::sceKernelIsNeoMode(ctx, mem);
        assert(ctx.rax() == 0);
    }

    {
        using namespace ps4::runtime;
        CpuContext ctx{};
        MemorySpace mem(4096, 0);
        ctx.rsp() = 2048;
        SyncManager::instance().register_function(0xF001, &guest_exit_first);
        SyncManager::instance().register_function(0xF002, &guest_exit_second);
        ctx.rdi() = 0xF001;
        orbis::libc_atexit(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = 0xF002; ctx.rsi() = 42; ctx.rdx() = 7;
        orbis::libc_cxa_atexit(ctx, mem);
        assert(ctx.rax() == 0);
        orbis::scec_catch_return_from_main(ctx, mem);
        assert((g_exit_order == std::vector<uint64_t>{42, 0}));
        orbis::scec_catch_return_from_main(ctx, mem);
        assert(g_exit_order.size() == 2);
        ctx.rdi() = 0xF001; orbis::libc_atexit(ctx, mem);
        ctx.rdi() = 23;
        try {
            orbis::libc_exit(ctx, mem);
            assert(false);
        } catch (const orbis::GuestProcessExit& e) {
            assert(e.code == 23 && g_exit_order.size() == 3);
        }
    }
    ps4::runtime::gpu::VideoOutDevice::instance().reset_for_tests();
    ps4::runtime::CpuContext ctx{};
    ps4::runtime::MemorySpace mem(16 * 1024 * 1024, 0x00400000);

    // 1. Test VideoOut lifecycle
    ctx.rdi() = 0;
    ps4::runtime::orbis::sceVideoOutOpen(ctx, mem);
    const uint64_t video_handle = ctx.rax();
    assert(video_handle == 1);
#ifdef _WIN32
    assert(ps4::runtime::gpu::VideoOutDevice::instance().window_active());
#else
    assert(!ps4::runtime::gpu::VideoOutDevice::instance().window_active());
#endif

    ctx.rdi() = video_handle;
    ctx.rsi() = 0;
    ctx.rcx() = 2;
    ps4::runtime::orbis::sceVideoOutRegisterBuffers(ctx, mem);
    assert(ctx.rax() == 0);

    // The compute shader import is recognized but its register payload is not implemented yet.
    ctx.rdi() = 0x00408000;
    ctx.rsi() = 25;
    ctx.rdx() = 0x00408100;
    ctx.rcx() = 0;
    ctx.regs[8] = 0x00408200;
    ctx.regs[9] = 64;
    ps4::runtime::orbis::sceGnmSetCsShader(ctx, mem);
    assert(static_cast<uint32_t>(ctx.rax()) == static_cast<uint32_t>(-1));
    ps4::runtime::orbis::sceGnmIsUserPaEnabled(ctx, mem);
    assert(ctx.rax() == 0);

    // Null PS register payload is accepted as the startup no-op observed in Limbo.
    ctx.rdi() = 0x00408000;
    ctx.rsi() = 40;
    ctx.rdx() = 0;
    ps4::runtime::orbis::sceGnmSetPsShader(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::sceGnmDrawInitDefaultHardwareState175(ctx, mem);
    assert(ctx.rax() == 0);

    // 2. Build a PM4 Type-3 command buffer in MemorySpace:
    //    IT_SET_CONTEXT_REG (2 dwords: reg_offset=0x0010, val=0xDEADCAFE) + IT_DRAW_INDEX_AUTO (1 dword) + IT_EVENT_WRITE_EOP (1 dword)
    const std::vector<uint32_t> pm4_cmds = {
        make_pm4_type3(ps4::runtime::gpu::PM4_IT_SET_CONTEXT_REG, 2), 0x00000010u, 0xDEADCAFEu,
        make_pm4_type3(ps4::runtime::gpu::PM4_IT_DRAW_INDEX_AUTO, 1), 36u,
        make_pm4_type3(ps4::runtime::gpu::PM4_IT_EVENT_WRITE_EOP, 1), 0u
    };
    const uint64_t cmd_vaddr = 0x00410000;
    mem.write_bytes(cmd_vaddr, pm4_cmds.data(), pm4_cmds.size() * sizeof(uint32_t));

    const uint64_t addrs_ptr = 0x00420000;
    const uint64_t sizes_ptr = 0x00420100;
    const uint32_t cmd_bytes = static_cast<uint32_t>(pm4_cmds.size() * sizeof(uint32_t));
    mem.write_bytes(addrs_ptr, &cmd_vaddr, sizeof(cmd_vaddr));
    mem.write_bytes(sizes_ptr, &cmd_bytes, sizeof(cmd_bytes));

    ctx.rdi() = 1;
    ctx.rsi() = addrs_ptr;
    ctx.rdx() = sizes_ptr;
    ps4::runtime::orbis::sceGnmSubmitCommandBuffers(ctx, mem);
    assert(ctx.rax() == 0);

    ctx.rdi() = video_handle;
    ctx.rsi() = 0;
    ps4::runtime::orbis::sceVideoOutSubmitFlip(ctx, mem);
    assert(ctx.rax() == 0);

    // Combined GNM submit+flip uses the first five command args in registers,
    // then buffer index, mode, and flip argument on the guest stack.
    const uint64_t submit_flip_stack = 0x00420200;
    mem.write64(submit_flip_stack + 8, 1); // buffer index
    mem.write64(submit_flip_stack + 16, 1); // vsync mode
    mem.write64(submit_flip_stack + 24, 42); // flip argument
    ctx.rsp() = submit_flip_stack;
    ctx.rdi() = 1;
    ctx.rsi() = addrs_ptr;
    ctx.rdx() = sizes_ptr;
    ctx.rcx() = 0;
    ctx.regs[8] = 0;
    ctx.regs[9] = video_handle;
    ps4::runtime::orbis::sceGnmSubmitAndFlipCommandBuffers(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::sceGnmSubmitDone(ctx, mem);
    assert(ctx.rax() == 0);

    const auto& stats = ps4::runtime::gpu::VideoOutDevice::instance().stats();
    assert(stats.submitted_buffers == 2);
    assert(stats.parsed_packets == 6);
    assert(stats.draw_calls == 2);
    assert(stats.flips == 2);
    assert(ps4::runtime::gpu::VideoOutDevice::instance().gpu_state().get_context_reg(0x0010) == 0xDEADCAFEu);

    // 3. Test Pad input
    ps4::runtime::orbis::scePadInit(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::scePadOpen(ctx, mem);
    const uint64_t pad_handle = ctx.rax();
    assert(pad_handle == 1);

    ctx.rdi() = pad_handle;
    ctx.rsi() = 0x00430000;
    ps4::runtime::orbis::scePadReadState(ctx, mem);
    assert(ctx.rax() == 0);

    // 4. Test AudioOut
    ps4::runtime::orbis::sceAudioOutOpen(ctx, mem);
    const uint64_t audio_handle = ctx.rax();
    assert(audio_handle == 1);
    ctx.rdi() = audio_handle;
    ps4::runtime::orbis::sceAudioOutOutput(ctx, mem);
    assert(ctx.rax() == 0);
    ctx.rdi() = audio_handle;
    ps4::runtime::orbis::sceAudioOutClose(ctx, mem);
    assert(ctx.rax() == 0);

    // 5. Test DirectMemory allocation & mapping
    ctx.rdi() = 0;
    ctx.rsi() = 0x40000000;
    ctx.rdx() = 0x10000;      // len = 64 KiB
    ctx.rcx() = 0x4000;       // alignment = 16 KiB
    ctx.regs[9] = 0x00440000; // physAddrOut*
    ps4::runtime::orbis::sceKernelAllocateDirectMemory(ctx, mem);
    assert(ctx.rax() == 0);
    const uint64_t phys_addr = mem.read64(0x00440000);
    ctx.rdi() = phys_addr + 0x100; ctx.rsi() = 0; ctx.rdx() = 0x00440040; ctx.rcx() = 24;
    ps4::runtime::orbis::sceKernelDirectMemoryQuery(ctx, mem);
    assert(ctx.rax() == 0 && mem.read64(0x00440040) == phys_addr);
    assert(mem.read64(0x00440048) == phys_addr + 0x10000);
    assert(phys_addr >= 0x10000000ULL);
    assert((phys_addr % 0x4000ULL) == 0);

    // SystemService parameter query writes its integer output and validates the pointer.
    ctx.rdi() = 1;
    ctx.rsi() = 0x00440080;
    ps4::runtime::orbis::sceSystemServiceParamGetInt(ctx, mem);
    assert(ctx.rax() == 0 && mem.read32(0x00440080) == 0);
    ctx.rsi() = 0;
    ps4::runtime::orbis::sceSystemServiceParamGetInt(ctx, mem);
    assert(ctx.rax() == 0x80A10003ULL);
    ps4::runtime::orbis::sceErrorDialogInitialize(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::sceNpCommerceDialogInitialize(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::sceCommonDialogInitialize(ctx, mem);
    assert(ctx.rax() == 0);

    ctx.rdi() = 0x00440008;   // addrInOut*
    ctx.rsi() = 0x10000;      // len
    ctx.regs[8] = phys_addr;
    ctx.regs[9] = 0x4000;     // alignment
    ps4::runtime::orbis::sceKernelMapDirectMemory(ctx, mem);
    assert(ctx.rax() == 0);
    const uint64_t mapped_vaddr = mem.read64(0x00440008);
    assert(mapped_vaddr >= 0x00800000ULL);
    assert((mapped_vaddr % 0x4000ULL) == 0);

    // Large Orbis direct-memory mappings use sparse backing instead of allocating 1 GiB eagerly.
    {
        ps4::runtime::MemorySpace sparse_mem(0x10000, 0);
        ps4::runtime::CpuContext sparse_ctx{};
        constexpr uint64_t kOutPointer = 0x100;
        constexpr uint64_t kDirectMemorySize = 0x40000000ULL;
        sparse_mem.write64(kOutPointer, 0);
        sparse_ctx.rdi() = kOutPointer;
        sparse_ctx.rsi() = kDirectMemorySize;
        sparse_ctx.rdx() = 3;
        sparse_ctx.rcx() = 0;
        sparse_ctx.regs[8] = 0;
        sparse_ctx.regs[9] = 0x200000;
        ps4::runtime::orbis::sceKernelMapDirectMemory(sparse_ctx, sparse_mem);
        assert(sparse_ctx.rax() == 0);
        const uint64_t sparse_base = sparse_mem.read64(kOutPointer);
        assert(sparse_base != 0);
        assert((sparse_base % 0x200000ULL) == 0);
        assert(sparse_mem.read64(sparse_base + 0x3FFFFFF0ULL) == 0);
        sparse_mem.write64(sparse_base + 0x3FFFFFF0ULL, 0x123456789ABCDEF0ULL);
        assert(sparse_mem.read64(sparse_base + 0x3FFFFFF0ULL) == 0x123456789ABCDEF0ULL);
        ps4::runtime::MemorySpace::Region region{};
        assert(sparse_mem.query_region(sparse_base + 0x3FFFFFF0ULL, region));
        assert(region.start == sparse_base && region.end == sparse_base + kDirectMemorySize);

        constexpr uint64_t kSecondOutPointer = 0x108;
        sparse_mem.write64(kSecondOutPointer, 0);
        sparse_ctx.rdi() = kSecondOutPointer;
        sparse_ctx.rsi() = 0x04000000ULL;
        sparse_ctx.regs[8] = 0x10000000ULL;
        ps4::runtime::orbis::sceKernelMapDirectMemory(sparse_ctx, sparse_mem);
        assert(sparse_ctx.rax() == 0);
        const uint64_t second_sparse_base = sparse_mem.read64(kSecondOutPointer);
        assert(second_sparse_base != 0);
        assert((second_sparse_base % 0x200000ULL) == 0);
        assert(second_sparse_base >= sparse_base + kDirectMemorySize);
        sparse_mem.write64(second_sparse_base + 0x3FFFF8ULL, 0xAABBCCDDEEFF0011ULL);
        assert(sparse_mem.read64(second_sparse_base + 0x3FFFF8ULL) == 0xAABBCCDDEEFF0011ULL);
    }

    // 6. Test GCN/PSSL Shader Decoder & SPIR-V Emitter (Meta 12)
    {
        const std::vector<uint8_t> sb_blob = {'O', 'r', 'b', 'S', 'h', 'd', 'r', 0, 0,0,0,0, 0,0,0,0, 0,0,0,0};
        const auto hdr = ps4::runtime::gpu::GcnShaderDecoder::parse_header(sb_blob);
        assert(hdr.is_pssl_sb);
        assert(hdr.code_size_bytes == 4);

        // VOP1 v_mov_b32 v0, v1 (0x7E000280), VOP2 v_add_f32 v2, v0, v1 (0x06040280), VOP2 v_mul_f32 v3, v2, v1 (0x10060280), s_endpgm (0xBF810000)
        const std::vector<uint32_t> gcn_code = {
            0x7E000280u, // VOP1: op=1 (v_mov_b32), dst=0
            0x06040280u, // VOP2: op=3 (v_add_f32), dst=2
            0x10060280u, // VOP2: op=8 (v_mul_f32), dst=3
            0xBF810000u  // s_endpgm
        };
        const auto insns = ps4::runtime::gpu::GcnShaderDecoder::decode_program(gcn_code);
        assert(insns.size() == 4);
        assert(insns[0].kind == ps4::runtime::gpu::GcnOpKind::V_MovB32);
        assert(insns[1].kind == ps4::runtime::gpu::GcnOpKind::V_AddF32);
        assert(insns[2].kind == ps4::runtime::gpu::GcnOpKind::V_MulF32);
        assert(insns[3].kind == ps4::runtime::gpu::GcnOpKind::S_EndPgm);

        const auto spv = ps4::runtime::gpu::SpirvEmitter::emit_minimal_module(
            ps4::runtime::gpu::ShaderStage::Pixel, insns);
        assert(spv.size() >= 15);
        assert(spv[0] == ps4::runtime::gpu::SPIRV_MAGIC);
        assert(spv[1] == ps4::runtime::gpu::SPIRV_VERSION);

        // Verifica emissão real de OpFAdd (opcode 129, 5 words) e OpFMul (opcode 133, 5 words)
        bool has_fadd = false, has_fmul = false;
        for (uint32_t w : spv) {
            if (w == ((5u << 16) | 129u)) has_fadd = true;
            if (w == ((5u << 16) | 133u)) has_fmul = true;
        }
        assert(has_fadd && has_fmul);
    }

    // 7. Testes de Mutex e Semáforo do Orbis OS (Meta 13)
    {
        ps4::runtime::SyncManager::instance().reset_for_tests();
        const uint64_t mtx_ptr = 0x00450000;
        ctx.rdi() = mtx_ptr;
        ps4::runtime::orbis::scePthreadMutexInit(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = mtx_ptr;
        ps4::runtime::orbis::scePthreadMutexLock(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = mtx_ptr;
        ps4::runtime::orbis::scePthreadMutexUnlock(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = mtx_ptr;
        ps4::runtime::orbis::scePthreadMutexDestroy(ctx, mem);
        assert(ctx.rax() == 0);

        ps4::runtime::MemorySpace zero_based_mem(0x10000, 0);
        ps4::runtime::CpuContext static_mutex_ctx{};
        for (int i = 0; i < 14; ++i) ps4::runtime::SyncManager::instance().create_mutex();
        zero_based_mem.write64(8, 0xFULL);
        static_mutex_ctx.rdi() = 8;
        ps4::runtime::orbis::scePthreadMutexLock(static_mutex_ctx, zero_based_mem);
        assert(static_mutex_ctx.rax() == 0);
        const uint64_t static_mutex_handle = zero_based_mem.read64(8);
        assert(static_mutex_handle != 0 && static_mutex_handle != 0xFULL);
        ps4::runtime::orbis::scePthreadMutexUnlock(static_mutex_ctx, zero_based_mem);
        assert(static_mutex_ctx.rax() == 0);
        ps4::runtime::orbis::scePthreadMutexDestroy(static_mutex_ctx, zero_based_mem);
        assert(static_mutex_ctx.rax() == 0);

        const uint64_t sema_ptr = 0x00450010;
        ctx.rdi() = sema_ptr;
        ctx.rdx() = 1; // attr
        ctx.rcx() = 0; // init_count
        ctx.regs[8] = 2; // max_count
        ps4::runtime::orbis::sceKernelCreateSema(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t sema_handle = mem.read64(sema_ptr);
        assert(sema_handle > 0);
        assert(ps4::runtime::SyncManager::instance().try_wait_sema(sema_handle) == 16);

        ctx.rdi() = sema_handle;
        ctx.rsi() = 1;
        ps4::runtime::orbis::sceKernelSignalSema(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = sema_handle;
        ctx.rsi() = 1;
        ps4::runtime::orbis::sceKernelWaitSema(ctx, mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = sema_handle;
        ps4::runtime::orbis::sceKernelDeleteSema(ctx, mem);
        assert(ctx.rax() == 0);

        const uint64_t invalid_init_sema_ptr = sema_ptr + 8;
        ctx.rdi() = invalid_init_sema_ptr;
        ctx.rdx() = 16;
        ctx.rcx() = 0x165E950;
        ctx.regs[8] = 5;
        ps4::runtime::orbis::sceKernelCreateSema(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t invalid_init_handle = mem.read64(invalid_init_sema_ptr);
        assert(invalid_init_handle != 0);
        assert(ps4::runtime::SyncManager::instance().try_wait_sema(invalid_init_handle) == 16);
        assert(ps4::runtime::SyncManager::instance().signal_sema(invalid_init_handle, 1) == 0);
        assert(ps4::runtime::SyncManager::instance().try_wait_sema(invalid_init_handle) == 0);
        assert(ps4::runtime::SyncManager::instance().delete_sema(invalid_init_handle) == 0);

        const uint64_t equeue_ptr = 0x00450018;
        ctx.rdi() = equeue_ptr;
        ctx.rsi() = 0;
        ps4::runtime::orbis::sceKernelCreateEqueue(ctx, mem);
        assert(ctx.rax() == 0);
        assert(mem.read64(equeue_ptr) > 0);
    }

    // Threads guest precisam terminar antes de a memória que capturam sair de escopo.
    {
        auto& sync = ps4::runtime::SyncManager::instance();
        std::atomic<bool> finished = false;
        sync.create_thread([&finished]() -> uint64_t {
            finished.store(true, std::memory_order_release);
            return 0;
        });
        sync.join_all_threads();
        assert(finished.load(std::memory_order_acquire));
    }

    ctx.rax() = 0;
    ps4::runtime::orbis::sceVideoOutAddFlipEvent(ctx, mem);
    assert(ctx.rax() == 0);
    ctx.rdi() = 0x00450200;
    ctx.rsi() = 0x80000000;
    ctx.rdx() = 0;
    ctx.rcx() = 1;
    ctx.regs[8] = 1280;
    ctx.regs[9] = 720;
    ctx.rsp() = 0x00450300;
    mem.write64(ctx.rsp() + 8, 1280);
    ps4::runtime::orbis::sceVideoOutSetBufferAttribute(ctx, mem);
    assert(ctx.rax() == 0);
    assert(mem.read32(0x00450200) == 0x80000000);
    assert(mem.read32(0x0045020C) == 1280);
    assert(mem.read32(0x00450210) == 720);
    assert(mem.read32(0x00450214) == 1280);

    // 8. Testes de RuntimeLogger e Telemetria (Meta 14)
    {
        auto& logger = ps4::runtime::RuntimeLogger::instance();
        logger.reset_for_tests();
        logger.set_min_level(ps4::runtime::LogLevel::Warn);
        logger.log(ps4::runtime::LogLevel::Info, "Teste", "Mensagem ignorada pelo filtro");
        logger.log(ps4::runtime::LogLevel::Error, "Teste", "Erro simulado de diagnostico");

        ctx.rax() = 599;
        ps4::runtime::orbis::orbis_syscall(ctx, mem);

        const auto snap = logger.telemetry_snapshot();
        assert(snap.log_entries == 2);
        assert(snap.unknown_syscalls == 1);
        assert(snap.hle_calls == 0);

        logger.record_hle_call("sceVideoOutOpen");
        assert(logger.telemetry_snapshot().hle_calls == 1);

        std::ostringstream captured;
        auto* previous_buffer = std::cout.rdbuf(captured.rdbuf());
        logger.set_min_level(ps4::runtime::LogLevel::Trace);
        logger.log(ps4::runtime::LogLevel::Info, "Console", "UTF-8: ação concluída");
        logger.log_unresolved_target("JmpReg", 0x1234, 0x5678, 0x9ABC, 0xDEF0);
        ps4::runtime::MemorySpace table_memory(0x1000, 0x00450000);
        table_memory.write64(0x00450000, 0x00123450);
        table_memory.write64(0x00450018, 0x00123560);
        table_memory.write64(0x00450100, 0x00123670);
        logger.log_vtable_slots(table_memory, 0x00450000, 0x18, 0x00123560);
        logger.record_hle_call("sceKernelUsleep");
        logger.print_summary();
        std::cout.rdbuf(previous_buffer);
        const std::string output = captured.str();
        assert(output.find("][INFO][Console] UTF-8: ação concluída") != std::string::npos);
        assert(output.find("][WARN][JmpReg] Alvo indireto não registrado: source=0x5678 this=0x9ABC vtable=0xDEF0 guest=0x1234") != std::string::npos);
        assert(output.find("][TRACE][HLE] sceKernelUsleep") != std::string::npos);
        assert(output.find("Resumo: HLE=2") != std::string::npos);
        assert(output.find("[JmpReg] Alvo indireto não registrado: source=0x5678 this=0x9ABC vtable=0xDEF0 guest=0x1234") != std::string::npos);
        assert(output.find("[Vtable] Slots vtable: base=0x450000 solicitado=+0x18 alvo=0x123560 entries=+0x0=0x123450,+0x18=0x123560,+0x100=0x123670") != std::string::npos);

        ps4::runtime::CpuContext exit_ctx{};
        exit_ctx.rdi() = 0xABCDEF;
        ps4::runtime::orbis::libc_atexit(exit_ctx, mem);
        captured.str("");
        captured.clear();
        previous_buffer = std::cout.rdbuf(captured.rdbuf());
        ps4::runtime::orbis::scec_catch_return_from_main(exit_ctx, mem);
        std::cout.rdbuf(previous_buffer);
        assert(captured.str().find("Callback guest não registrado: 0xabcdef") != std::string::npos);
        assert(logger.telemetry_snapshot().hle_calls == 2);
        assert(logger.telemetry_snapshot().unresolved_targets == 1);
        logger.set_min_level(ps4::runtime::LogLevel::Info);
    }

    // 9. Testes de Threads Reais do Orbis OS (Meta 15)
    {
        ps4::runtime::SyncManager::instance().reset_for_tests();
        const uint64_t tid_ptr = 0x00460000;
        const uint64_t ret_ptr = 0x00460008;
        ctx.rdi() = tid_ptr;
        ctx.rsi() = 0;
        ctx.rcx() = 0x1234ABCDULL;
        ps4::runtime::orbis::scePthreadCreate(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t tid = mem.read64(tid_ptr);
        assert(tid > 0);

        ctx.rdi() = tid;
        ctx.rsi() = ret_ptr;
        ps4::runtime::orbis::scePthreadJoin(ctx, mem);
        assert(ctx.rax() == 0);
        assert(mem.read64(ret_ptr) == 0x1234ABCDULL);

        ps4::runtime::orbis::scePthreadSelf(ctx, mem);
        assert(ctx.rax() != 0);

        // Despacho real de função recompilada por endereço virtual na thread (Meta 23)
        mem.configure_dynamic_range(0x01300000ULL, 0x01400000ULL);
        ps4::runtime::SyncManager::instance().register_function(
            0x00405000ULL,
            [](ps4::runtime::CpuContext& tctx, ps4::runtime::MemorySpace& tmem) {
                tmem.write64(tctx.rdi(), tctx.fs_base);
                tctx.rax() = tctx.rsp();
            });
        const uint64_t attr_ptr = 0x00460020;
        const uint64_t tls_out1 = 0x00460028;
        const uint64_t tls_out2 = 0x00460030;
        ctx.rdi() = attr_ptr;
        ps4::runtime::orbis::scePthreadAttrInit(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = attr_ptr;
        ctx.rsi() = 0x8000;
        ps4::runtime::orbis::scePthreadAttrSetstacksize(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = tid_ptr;
        ctx.rsi() = attr_ptr;
        ctx.rdx() = 0x00405000ULL;
        ctx.rcx() = tls_out1;
        ps4::runtime::orbis::scePthreadCreate(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t tid2 = mem.read64(tid_ptr);
        ctx.rdi() = tid2;
        ctx.rsi() = ret_ptr;
        ps4::runtime::orbis::scePthreadJoin(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t first_stack_top = mem.read64(ret_ptr);
        const uint64_t first_thread_fs_base = mem.read64(tls_out1);
        assert(first_stack_top == 0x01307FF8ULL);
        assert(first_thread_fs_base == 0x01308800ULL);
        assert(mem.read64(first_thread_fs_base) == first_thread_fs_base);

        ctx.rdi() = tid_ptr;
        ctx.rsi() = 0;
        ctx.rdx() = 0x00405000ULL;
        ctx.rcx() = tls_out2;
        ps4::runtime::orbis::scePthreadCreate(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t tid3 = mem.read64(tid_ptr);
        ctx.rdi() = tid3;
        ctx.rsi() = ret_ptr;
        ps4::runtime::orbis::scePthreadJoin(ctx, mem);
        assert(ctx.rax() == 0);
        const uint64_t second_stack_top = mem.read64(ret_ptr);
        const uint64_t second_thread_fs_base = mem.read64(tls_out2);
        assert(second_stack_top == 0x01318FF8ULL);
        assert(second_stack_top != first_stack_top);
        assert(second_thread_fs_base != first_thread_fs_base);
        assert(mem.read64(second_thread_fs_base) == second_thread_fs_base);
        ctx.rdi() = attr_ptr;
        ps4::runtime::orbis::scePthreadAttrDestroy(ctx, mem);
        assert(ctx.rax() == 0);
    }

    // 10. Testes de relógio e despacho de syscall Orbis OS (Meta 27)
    {
        ctx.rdi() = 0x00471000;
        ps4::runtime::orbis::scec_ios_base_init(ctx, mem);
        assert(ctx.rax() == 0x00471000);

        ps4::runtime::orbis::sceKernelReadTsc(ctx, mem);
        const uint64_t tsc_first = ctx.rax();
        ps4::runtime::orbis::sceKernelReadTsc(ctx, mem);
        assert(tsc_first != 0 && ctx.rax() >= tsc_first);

        const uint64_t ts_ptr = 0x00470000;
        ctx.rax() = 232; // sys_clock_gettime
        ctx.rdi() = 0;
        ctx.rsi() = ts_ptr;
        ps4::runtime::orbis::orbis_syscall(ctx, mem);
        assert(ctx.rax() == 0);

        const uint64_t tv_ptr = 0x00470020;
        ctx.rdi() = tv_ptr;
        ps4::runtime::orbis::sceKernelGettimeofday(ctx, mem);
        assert(ctx.rax() == 0);
        assert(mem.read64(tv_ptr) > 1000000000ULL);
    }

    // 11. Testes do HeapAllocator e stubs libc malloc/free/calloc/realloc (Meta 28)
    {
        ps4::runtime::MemorySpace heap_mem(16 * 1024 * 1024, 0x00400000);
        ps4::runtime::HeapAllocator::instance().reset_for_tests();

        ctx.rdi() = 32;
        ps4::runtime::orbis::scec_malloc(ctx, heap_mem);
        const uint64_t p1 = ctx.rax();
        assert(p1 >= 0x00800000ULL && (p1 % 16) == 0);
        heap_mem.write64(p1, 0x1122334455667788ULL);

        ctx.rdi() = p1;
        ctx.rsi() = 128;
        ps4::runtime::orbis::scec_realloc(ctx, heap_mem);
        const uint64_t p2 = ctx.rax();
        assert(p2 >= 0x00800000ULL);
        assert(heap_mem.read64(p2) == 0x1122334455667788ULL);

        ctx.rdi() = p2;
        ps4::runtime::orbis::scec_free(ctx, heap_mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = 4;
        ctx.rsi() = 8;
        ps4::runtime::orbis::scec_calloc(ctx, heap_mem);
        const uint64_t p3 = ctx.rax();
        assert(p3 == p1); // Reutilizou o bloco livre exato de 32 bytes (p1)
        assert(heap_mem.read64(p3) == 0ULL);
    }

    // Meta 178: destruição de std::ios_base::failure com string guest inline e heap.
    {
        auto& heap = ps4::runtime::HeapAllocator::instance();
        ps4::runtime::MemorySpace dtor_mem(16 * 1024 * 1024, 0x00400000);
        heap.reset_for_tests();
        const uint64_t object = dtor_mem.base() + 0x1000;

        const uint64_t short_data = object + 0x10;
        dtor_mem.write64(object + 0x20, 4);
        dtor_mem.write64(object + 0x28, 15);
        dtor_mem.write_bytes(short_data, "oops", 4);
        ctx.rdi() = object;
        ps4::runtime::orbis::scec_ios_base_failure_destructor(ctx, dtor_mem);
        assert(dtor_mem.read64(object + 0x20) == 0);
        assert(dtor_mem.read64(object + 0x28) == 15);
        uint8_t first = 1;
        dtor_mem.read_bytes(short_data, &first, 1);
        assert(first == 0);

        const uint64_t allocation = heap.alloc(dtor_mem, 64);
        assert(allocation != 0 && heap.owns(allocation));
        const uint64_t long_object = object + 0x200;
        dtor_mem.write64(long_object + 0x10, allocation);
        dtor_mem.write64(long_object + 0x20, 30);
        dtor_mem.write64(long_object + 0x28, 31);
        ctx.rdi() = long_object;
        ps4::runtime::orbis::scec_ios_base_failure_destructor(ctx, dtor_mem);
        assert(!heap.owns(allocation));
        assert(dtor_mem.read64(long_object + 0x20) == 0);
        assert(dtor_mem.read64(long_object + 0x28) == 15);

        const uint64_t large_allocation = heap.alloc(dtor_mem, 8192);
        assert(large_allocation != 0 && heap.owns(large_allocation));
        const uint64_t large_data = large_allocation + 16;
        const uint64_t large_object = object + 0x300;
        dtor_mem.write64(large_data - sizeof(uint64_t), large_allocation);
        dtor_mem.write64(large_object + 0x10, large_data);
        dtor_mem.write64(large_object + 0x20, 5000);
        dtor_mem.write64(large_object + 0x28, 5000);
        ctx.rdi() = large_object;
        ps4::runtime::orbis::scec_ios_base_failure_destructor(ctx, dtor_mem);
        assert(!heap.owns(large_allocation));
        assert(dtor_mem.read64(large_object + 0x20) == 0);
        assert(dtor_mem.read64(large_object + 0x28) == 15);
    }

    // Meta 29: Funções libc Essenciais (memcpy, memset, memcmp, strcmp)
    {
        ps4::runtime::MemorySpace libc_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;

        // memset: preenche 16 bytes em 0x00402000 com 0xAB
        ctx.rdi() = 0x00402000;
        ctx.rsi() = 0xAB;
        ctx.rdx() = 16;
        ps4::runtime::orbis::scec_memset(ctx, libc_mem);
        assert(ctx.rax() == 0x00402000);
        uint8_t buf[16]{};
        libc_mem.read_bytes(0x00402000, buf, 16);
        for (uint8_t b : buf) {
            assert(b == 0xAB);
        }

        // memcpy: copia 16 bytes de 0x00402000 para 0x00402100
        ctx.rdi() = 0x00402100;
        ctx.rsi() = 0x00402000;
        ctx.rdx() = 16;
        ps4::runtime::orbis::scec_memcpy(ctx, libc_mem);
        assert(ctx.rax() == 0x00402100);
        uint8_t dst_buf[16]{};
        libc_mem.read_bytes(0x00402100, dst_buf, 16);
        for (uint8_t b : dst_buf) {
            assert(b == 0xAB);
        }

        // memcmp: blocos iguais -> 0
        ctx.rdi() = 0x00402000;
        ctx.rsi() = 0x00402100;
        ctx.rdx() = 16;
        ps4::runtime::orbis::scec_memcmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) == 0);

        // memcmp: altera 1 byte em 0x00402108 para 0xFF -> s1 < s2 -> -1
        const uint8_t ff = 0xFF;
        libc_mem.write_bytes(0x00402108, &ff, 1);
        ctx.rdi() = 0x00402000;
        ctx.rsi() = 0x00402100;
        ctx.rdx() = 16;
        ps4::runtime::orbis::scec_memcmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) < 0);

        // memcmp: inverte argumentos -> s1 > s2 -> 1
        ctx.rdi() = 0x00402100;
        ctx.rsi() = 0x00402000;
        ctx.rdx() = 16;
        ps4::runtime::orbis::scec_memcmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) > 0);

        // strcmp: "orbis" vs "orbis" -> 0, "orbis" vs "orbita" -> < 0
        libc_mem.write_bytes(0x00403000, "orbis", 6);
        libc_mem.write_bytes(0x00403100, "orbis", 6);
        libc_mem.write_bytes(0x00403200, "orbita", 7);

        ctx.rdi() = 0x00403000;
        ctx.rsi() = 0x00403100;
        ps4::runtime::orbis::scec_strcmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) == 0);

        ctx.rdi() = 0x00403000;
        ctx.rsi() = 0x00403200;
        ps4::runtime::orbis::scec_strcmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) < 0);

        ctx.rdi() = 0x00403200;
        ctx.rsi() = 0x00403000;
        ps4::runtime::orbis::scec_strcmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) > 0);

        libc_mem.write_bytes(0x00403300, "ynix", 5);
        ctx.rdi() = 0x00403400;
        ctx.rsi() = 0x00403300;
        ps4::runtime::orbis::scec_strcpy(ctx, libc_mem);
        assert(ctx.rax() == 0x00403400);
        uint8_t copied[5]{};
        libc_mem.read_bytes(0x00403400, copied, sizeof(copied));
        assert(std::memcmp(copied, "ynix", 5) == 0);

        libc_mem.write_bytes(0x00403500, "same", 5);
        libc_mem.write_bytes(0x00403600, "samo", 5);
        ctx.rdi() = 0x00403500; ctx.rsi() = 0x00403600; ctx.rdx() = 3;
        ps4::runtime::orbis::scec_strncmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) == 0);
        ctx.rdx() = 4;
        ps4::runtime::orbis::scec_strncmp(ctx, libc_mem);
        assert(static_cast<int32_t>(ctx.rax()) < 0);

        // C++ local-static guard: one caller initializes, subsequent callers skip.
        ctx.rdi() = 0x00403700;
        ps4::runtime::orbis::scec_cxa_guard_acquire(ctx, libc_mem);
        assert(ctx.rax() == 1);
        ps4::runtime::orbis::scec_cxa_guard_release(ctx, libc_mem);
        ps4::runtime::orbis::scec_cxa_guard_acquire(ctx, libc_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 109: memalign e reallocalign preservam alignment e conteúdo.
    {
        ps4::runtime::MemorySpace aligned_mem(16 * 1024 * 1024, 0x00400000);
        ps4::runtime::CpuContext ctx;
        auto& heap = ps4::runtime::HeapAllocator::instance();
        heap.reset_for_tests();

        ctx.rdi() = 64; ctx.rsi() = 32;
        ps4::runtime::orbis::scec_memalign(ctx, aligned_mem);
        const uint64_t p1 = ctx.rax();
        assert(p1 != 0 && p1 % 64 == 0);
        const uint32_t marker = 0xA1B2C3D4;
        aligned_mem.write_bytes(p1, &marker, sizeof(marker));

        ctx.rdi() = p1; ctx.rsi() = 128; ctx.rdx() = 256;
        ps4::runtime::orbis::scec_reallocalign(ctx, aligned_mem);
        const uint64_t p2 = ctx.rax();
        assert(p2 != 0 && p2 % 256 == 0 && p2 != p1);
        uint32_t copied_marker = 0;
        aligned_mem.read_bytes(p2, &copied_marker, sizeof(copied_marker));
        assert(copied_marker == marker);

        ctx.rdi() = 24; ctx.rsi() = 32;
        ps4::runtime::orbis::scec_memalign(ctx, aligned_mem);
        assert(ctx.rax() == 0);
        heap.reset_for_tests();
    }

    // Meta 111: atan2f/atan2 usam os argumentos e resultado XMM do ABI.
    {
        ps4::runtime::MemorySpace math_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.xmm[0].f32[0] = 1.0f; ctx.xmm[1].f32[0] = 1.0f;
        ps4::runtime::orbis::scec_atan2f(ctx, math_mem);
        assert(std::fabs(ctx.xmm[0].f32[0] - 0.78539816f) < 0.00001f);

        ctx.xmm[0].f64[0] = 1.0; ctx.xmm[1].f64[0] = -1.0;
        ps4::runtime::orbis::scec_atan2(ctx, math_mem);
        assert(std::fabs(ctx.xmm[0].f64[0] - 2.356194490192345) < 0.000000000001);
    }

    // Meta 112: sprintf/snprintf formatam argumentos e respeitam truncamento.
    {
        ps4::runtime::MemorySpace fmt_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        const char format[] = "%s:%d:%04x:%c%%";
        fmt_mem.write_bytes(0x00401000, format, sizeof(format));
        fmt_mem.write_bytes(0x00402000, "ynix", 5);
        ctx.rdi() = 0x00403000;
        ctx.rsi() = 0x00401000;
        ctx.rdx() = 0x00402000;
        ctx.rcx() = static_cast<uint64_t>(static_cast<int64_t>(-12));
        ctx.regs[8] = 0x2A;
        ctx.regs[9] = 'Z';
        ps4::runtime::orbis::scec_sprintf(ctx, fmt_mem);
        assert(ctx.rax() == 16);
        char formatted[17]{};
        fmt_mem.read_bytes(0x00403000, formatted, sizeof(formatted));
        assert(std::strcmp(formatted, "ynix:-12:002a:Z%") == 0);

        const char short_format[] = "%s:%d";
        fmt_mem.write_bytes(0x00401100, short_format, sizeof(short_format));
        ctx.rdi() = 0x00404000;
        ctx.rsi() = 6;
        ctx.rdx() = 0x00401100;
        ctx.rcx() = 0x00402000;
        ctx.regs[8] = static_cast<uint64_t>(static_cast<int64_t>(-12));
        ps4::runtime::orbis::scec_snprintf(ctx, fmt_mem);
        assert(ctx.rax() == 8);
        char truncated[6]{};
        fmt_mem.read_bytes(0x00404000, truncated, sizeof(truncated));
        assert(std::strcmp(truncated, "ynix:") == 0);
    }

    // Meta 113: locks internos C são reentrantes e pareados por índice.
    {
        ps4::runtime::MemorySpace lock_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 7;
        ps4::runtime::orbis::scec_locksyslock(ctx, lock_mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::scec_locksyslock(ctx, lock_mem);
        ps4::runtime::orbis::scec_unlocksyslock(ctx, lock_mem);
        ps4::runtime::orbis::scec_unlocksyslock(ctx, lock_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 114: fetch_add/sub retornam valor anterior e fazem wrap de 32 bits.
    {
        ps4::runtime::MemorySpace atomic_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        const uint64_t address = 0x00401000;
        uint32_t value = 0xFFFFFFFE;
        atomic_mem.write_bytes(address, &value, sizeof(value));
        ctx.rdi() = address; ctx.rsi() = 3;
        ps4::runtime::orbis::scec_atomic_fetch_add4(ctx, atomic_mem);
        assert(static_cast<uint32_t>(ctx.rax()) == 0xFFFFFFFE);
        atomic_mem.read_bytes(address, &value, sizeof(value));
        assert(value == 1);

        ctx.rsi() = 2;
        ps4::runtime::orbis::scec_atomic_fetch_sub4(ctx, atomic_mem);
        assert(static_cast<uint32_t>(ctx.rax()) == 1);
        atomic_mem.read_bytes(address, &value, sizeof(value));
        assert(value == 0xFFFFFFFF);
    }

    // Meta 115: strncpy faz padding/truncamento e strnlen respeita o limite.
    {
        ps4::runtime::MemorySpace string_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        string_mem.write_bytes(0x00401000, "ynix", 5);
        ctx.rdi() = 0x00402000; ctx.rsi() = 0x00401000; ctx.rdx() = 7;
        ps4::runtime::orbis::scec_strncpy(ctx, string_mem);
        assert(ctx.rax() == 0x00402000);
        uint8_t padded[7]{};
        string_mem.read_bytes(0x00402000, padded, sizeof(padded));
        const uint8_t expected[] = {'y', 'n', 'i', 'x', 0, 0, 0};
        assert(std::memcmp(padded, expected, sizeof(expected)) == 0);

        string_mem.write_bytes(0x00403000, "longer", 7);
        ctx.rdi() = 0x00403000; ctx.rsi() = 3;
        ps4::runtime::orbis::scec_strnlen(ctx, string_mem);
        assert(ctx.rax() == 3);
        ctx.rsi() = 16;
        ps4::runtime::orbis::scec_strnlen(ctx, string_mem);
        assert(ctx.rax() == 6);
    }

    // Meta 116: buscas de byte incluem semântica de NUL e limite de memória.
    {
        ps4::runtime::MemorySpace string_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        string_mem.write_bytes(0x00401000, "banana", 7);
        ctx.rdi() = 0x00401000; ctx.rsi() = 'n';
        ps4::runtime::orbis::scec_strchr(ctx, string_mem);
        assert(ctx.rax() == 0x00401002);
        ps4::runtime::orbis::scec_strrchr(ctx, string_mem);
        assert(ctx.rax() == 0x00401004);
        ctx.rsi() = 0;
        ps4::runtime::orbis::scec_strchr(ctx, string_mem);
        assert(ctx.rax() == 0x00401006);
        ctx.rdi() = 0x00401000; ctx.rsi() = 'a'; ctx.rdx() = 2;
        ps4::runtime::orbis::scec_memchr(ctx, string_mem);
        assert(ctx.rax() == 0x00401001);
        ctx.rdx() = 1;
        ps4::runtime::orbis::scec_memchr(ctx, string_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 117: strstr retorna a primeira ocorrência e needle vazia aponta ao início.
    {
        ps4::runtime::MemorySpace string_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        string_mem.write_bytes(0x00401000, "bananana", 9);
        string_mem.write_bytes(0x00402000, "ana", 4);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scec_strstr(ctx, string_mem);
        assert(ctx.rax() == 0x00401001);
        string_mem.write_bytes(0x00402000, "xyz", 4);
        ps4::runtime::orbis::scec_strstr(ctx, string_mem);
        assert(ctx.rax() == 0);
        string_mem.write_bytes(0x00402000, "", 1);
        ps4::runtime::orbis::scec_strstr(ctx, string_mem);
        assert(ctx.rax() == 0x00401000);
    }

    // Meta 118: bcmp compara exatamente n bytes e retorna zero/diferente de zero.
    {
        ps4::runtime::MemorySpace compare_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        compare_mem.write_bytes(0x00401000, "abcd", 4);
        compare_mem.write_bytes(0x00402000, "abce", 4);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000; ctx.rdx() = 3;
        ps4::runtime::orbis::scec_bcmp(ctx, compare_mem);
        assert(ctx.rax() == 0);
        ctx.rdx() = 4;
        ps4::runtime::orbis::scec_bcmp(ctx, compare_mem);
        assert(ctx.rax() != 0);
        ctx.rdx() = 0;
        ps4::runtime::orbis::scec_bcmp(ctx, compare_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 119: strtol reconhece sinal/base e grava endptr guest.
    {
        ps4::runtime::MemorySpace number_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        number_mem.write_bytes(0x00401000, " -0x2a!", 8);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000; ctx.rdx() = 0;
        ps4::runtime::orbis::scec_strtol(ctx, number_mem);
        assert(static_cast<int64_t>(ctx.rax()) == -42);
        assert(number_mem.read64(0x00402000) == 0x00401006);
        number_mem.write_bytes(0x00401000, "101tail", 8);
        ctx.rdx() = 2;
        ps4::runtime::orbis::scec_strtol(ctx, number_mem);
        assert(ctx.rax() == 5);
        assert(number_mem.read64(0x00402000) == 0x00401003);
    }

    // Meta 120: qsort despacha o comparador guest registrado por endereço.
    {
        ps4::runtime::MemorySpace sort_mem(0x10000, 0x00400000);
        const uint64_t comparator_address = 0x00600000;
        ps4::runtime::SyncManager::instance().register_function(comparator_address,
            [](ps4::runtime::CpuContext& callback_ctx, ps4::runtime::MemorySpace& callback_mem) {
                int32_t lhs = 0, rhs = 0;
                callback_mem.read_bytes(callback_ctx.rdi(), &lhs, sizeof(lhs));
                callback_mem.read_bytes(callback_ctx.rsi(), &rhs, sizeof(rhs));
                callback_ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>((lhs > rhs) - (lhs < rhs)));
            });
        const int32_t values[] = {4, -2, 9, 1};
        sort_mem.write_bytes(0x00401000, values, sizeof(values));
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 0x00401000; ctx.rsi() = 4; ctx.rdx() = sizeof(int32_t); ctx.rcx() = comparator_address;
        ps4::runtime::orbis::scec_qsort(ctx, sort_mem);
        int32_t sorted[4]{};
        sort_mem.read_bytes(0x00401000, sorted, sizeof(sorted));
        const int32_t expected[] = {-2, 1, 4, 9};
        assert(std::memcmp(sorted, expected, sizeof(expected)) == 0);
        ps4::runtime::SyncManager::instance().reset_for_tests();
    }

    // Meta 121: predicados isnan/isinf respeitam argumentos XMM float/double.
    {
        ps4::runtime::MemorySpace math_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.xmm[0].f64[0] = std::numeric_limits<double>::quiet_NaN();
        ps4::runtime::orbis::scec_isnan(ctx, math_mem);
        assert(ctx.rax() == 1);
        ctx.xmm[0].f64[0] = std::numeric_limits<double>::infinity();
        ps4::runtime::orbis::scec_isinf(ctx, math_mem);
        assert(ctx.rax() == 1);
        ctx.xmm[0].f32[0] = std::numeric_limits<float>::quiet_NaN();
        ps4::runtime::orbis::scec_isnanf(ctx, math_mem);
        assert(ctx.rax() == 1);
        ctx.xmm[0].f32[0] = -std::numeric_limits<float>::infinity();
        ps4::runtime::orbis::scec_isinff(ctx, math_mem);
        assert(ctx.rax() == 1);
        ctx.xmm[0].f64[0] = 42.0;
        ps4::runtime::orbis::scec_isnan(ctx, math_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 122: qsort_s entrega o ponteiro de contexto ao comparador guest.
    {
        ps4::runtime::MemorySpace sort_mem(0x10000, 0x00400000);
        const uint64_t comparator_address = 0x00600010;
        const uint64_t context_address = 0x00403000;
        sort_mem.write64(context_address, 1); // direção ascendente
        ps4::runtime::SyncManager::instance().register_function(comparator_address,
            [](ps4::runtime::CpuContext& callback_ctx, ps4::runtime::MemorySpace& callback_mem) {
                const int direction = static_cast<int>(callback_mem.read64(callback_ctx.rdi()));
                int32_t lhs = 0, rhs = 0;
                callback_mem.read_bytes(callback_ctx.rsi(), &lhs, sizeof(lhs));
                callback_mem.read_bytes(callback_ctx.rdx(), &rhs, sizeof(rhs));
                callback_ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(direction * ((lhs > rhs) - (lhs < rhs))));
                assert(callback_ctx.rdi() == 0x00403000);
            });
        const int32_t values[] = {8, 3, 5};
        sort_mem.write_bytes(0x00401000, values, sizeof(values));
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 0x00401000; ctx.rsi() = 3; ctx.rdx() = sizeof(int32_t);
        ctx.rcx() = comparator_address; ctx.regs[8] = context_address;
        ps4::runtime::orbis::scec_qsort_s(ctx, sort_mem);
        int32_t sorted[3]{};
        sort_mem.read_bytes(0x00401000, sorted, sizeof(sorted));
        const int32_t expected[] = {3, 5, 8};
        assert(std::memcmp(sorted, expected, sizeof(expected)) == 0);
        ps4::runtime::SyncManager::instance().reset_for_tests();
    }

    // Meta 123: memmove preserva origem em sobreposição nas duas direções.
    {
        ps4::runtime::MemorySpace move_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        move_mem.write_bytes(0x00401000, "abcdef", 6);
        ctx.rdi() = 0x00401002; ctx.rsi() = 0x00401000; ctx.rdx() = 4;
        ps4::runtime::orbis::scec_memmove(ctx, move_mem);
        char actual[6]{};
        move_mem.read_bytes(0x00401000, actual, sizeof(actual));
        assert(std::memcmp(actual, "ababcd", 6) == 0);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00401002; ctx.rdx() = 4;
        ps4::runtime::orbis::scec_memmove(ctx, move_mem);
        move_mem.read_bytes(0x00401000, actual, sizeof(actual));
        assert(std::memcmp(actual, "abcdcd", 6) == 0);
        ctx.rdx() = 0;
        ps4::runtime::orbis::scec_memmove(ctx, move_mem);
        assert(ctx.rax() == 0x00401000);
    }

    // Meta 124: comparações case-insensitive ASCII respeitam n.
    {
        ps4::runtime::MemorySpace case_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        case_mem.write_bytes(0x00401000, "Ynix-PS5", 9);
        case_mem.write_bytes(0x00402000, "yNIX-ps4", 9);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scec_strcasecmp(ctx, case_mem);
        assert(static_cast<int64_t>(ctx.rax()) > 0);
        ctx.rdx() = 4;
        ps4::runtime::orbis::scec_strncasecmp(ctx, case_mem);
        assert(ctx.rax() == 0);
        ctx.rdx() = 8;
        ps4::runtime::orbis::scec_strncasecmp(ctx, case_mem);
        assert(static_cast<int64_t>(ctx.rax()) > 0);
    }

    // Meta 125: memset_s limita escritas ao tamanho declarado do destino.
    {
        ps4::runtime::MemorySpace secure_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        uint8_t initial[] = {1, 2, 3, 4, 5, 6};
        secure_mem.write_bytes(0x00401000, initial, sizeof(initial));
        ctx.rdi() = 0x00401000; ctx.rsi() = 4; ctx.rdx() = 0x5A; ctx.rcx() = 6;
        ps4::runtime::orbis::scec_memset_s(ctx, secure_mem);
        assert(ctx.rax() == 34);
        uint8_t actual[6]{};
        secure_mem.read_bytes(0x00401000, actual, sizeof(actual));
        const uint8_t expected[] = {0x5A, 0x5A, 0x5A, 0x5A, 5, 6};
        assert(std::memcmp(actual, expected, sizeof(expected)) == 0);
        ctx.rcx() = 2;
        ps4::runtime::orbis::scec_memset_s(ctx, secure_mem);
        assert(ctx.rax() == 0);
        assert(secure_mem.read64(0x00401000) != 0); // the two-byte fill is observable
    }

    // Meta 126: memccpy inclui o sentinela copiado e retorna a posição seguinte.
    {
        ps4::runtime::MemorySpace cc_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        cc_mem.write_bytes(0x00401000, "ab|cde", 7);
        ctx.rdi() = 0x00402000; ctx.rsi() = 0x00401000; ctx.rdx() = '|'; ctx.rcx() = 6;
        ps4::runtime::orbis::scec_memccpy(ctx, cc_mem);
        assert(ctx.rax() == 0x00402003);
        char copied[3]{};
        cc_mem.read_bytes(0x00402000, copied, sizeof(copied));
        assert(std::memcmp(copied, "ab|", 3) == 0);
        ctx.rdx() = '!';
        ps4::runtime::orbis::scec_memccpy(ctx, cc_mem);
        assert(ctx.rax() == 0);
        ctx.rcx() = 0;
        ps4::runtime::orbis::scec_memccpy(ctx, cc_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 127: vsnprintf consome gp_offset/reg_save_area de va_list SysV guest.
    {
        ps4::runtime::MemorySpace va_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        va_mem.write_bytes(0x00401000, "%d-%s", 5);
        const int32_t gp_offset = 0;
        const int32_t fp_offset = 48;
        va_mem.write_bytes(0x00402000, &gp_offset, sizeof(gp_offset));
        va_mem.write_bytes(0x00402004, &fp_offset, sizeof(fp_offset));
        va_mem.write64(0x00402008, 0x00403000);
        va_mem.write64(0x00402010, 0x00404000);
        va_mem.write64(0x00404000, 42);
        va_mem.write64(0x00404008, 0x00405000);
        va_mem.write_bytes(0x00405000, "cat", 4);
        ctx.rdi() = 0x00406000; ctx.rsi() = 5; ctx.rdx() = 0x00401000; ctx.rcx() = 0x00402000;
        ps4::runtime::orbis::scec_vsnprintf(ctx, va_mem);
        assert(ctx.rax() == 6);
        char formatted[5]{};
        va_mem.read_bytes(0x00406000, formatted, sizeof(formatted));
        assert(std::strcmp(formatted, "42-c") == 0);
    }

    // Meta 128: load/store/exchange de 32 bits preservam valor e ordem serializada.
    {
        ps4::runtime::MemorySpace atomic_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        const uint64_t address = 0x00401000;
        ctx.rdi() = address; ctx.rsi() = 0x11223344;
        ps4::runtime::orbis::scec_atomic_store4(ctx, atomic_mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::scec_atomic_load4(ctx, atomic_mem);
        assert(ctx.rax() == 0x11223344);
        ctx.rsi() = 0xAABBCCDD;
        ps4::runtime::orbis::scec_atomic_exchange4(ctx, atomic_mem);
        assert(ctx.rax() == 0x11223344);
        ps4::runtime::orbis::scec_atomic_load4(ctx, atomic_mem);
        assert(ctx.rax() == 0xAABBCCDD);
    }

    // Meta 129: strdup aloca no heap guest e copia também o NUL final.
    {
        ps4::runtime::MemorySpace dup_mem(16 * 1024 * 1024, 0x00400000);
        ps4::runtime::CpuContext ctx;
        dup_mem.write_bytes(0x00401000, "guest-string", 13);
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_strdup(ctx, dup_mem);
        assert(ctx.rax() >= 0x00800000);
        char copy[13]{};
        dup_mem.read_bytes(ctx.rax(), copy, sizeof(copy));
        assert(std::strcmp(copy, "guest-string") == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_strdup(ctx, dup_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 130: stdio de leitura usa handles e seek do VFS montado.
    {
        namespace fs = std::filesystem;
        const fs::path dir = fs::temp_directory_path() / "ynix_meta130_stdio";
        fs::create_directories(dir);
        {
            std::ofstream file(dir / "sample.bin", std::ios::binary);
            file << "abcdef";
        }
        auto& vfs = ps4::runtime::VfsDevice::instance();
        vfs.reset_for_tests();
        vfs.mount_directory(dir.string());
        ps4::runtime::MemorySpace file_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        file_mem.write_bytes(0x00401000, "/app0/sample.bin", 17);
        file_mem.write_bytes(0x00401100, "rb", 3);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00401100;
        ps4::runtime::orbis::scec_fopen(ctx, file_mem);
        const uint64_t handle = ctx.rax();
        assert(static_cast<int32_t>(handle) >= 100);
        ctx.rdi() = 0x00402000; ctx.rsi() = 1; ctx.rdx() = 4; ctx.rcx() = handle;
        ps4::runtime::orbis::scec_fread(ctx, file_mem);
        assert(ctx.rax() == 4);
        char first[5]{};
        file_mem.read_bytes(0x00402000, first, 4);
        assert(std::memcmp(first, "abcd", 4) == 0);
        ctx.rdi() = handle;
        ps4::runtime::orbis::scec_ftell(ctx, file_mem);
        assert(ctx.rax() == 4);
        ctx.rsi() = 2; ctx.rdx() = SEEK_SET;
        ps4::runtime::orbis::scec_fseek(ctx, file_mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = 0x00402100; ctx.rsi() = 1; ctx.rdx() = 3; ctx.rcx() = handle;
        ps4::runtime::orbis::scec_fread(ctx, file_mem);
        assert(ctx.rax() == 3);
        char tail[4]{};
        file_mem.read_bytes(0x00402100, tail, 3);
        assert(std::memcmp(tail, "cde", 3) == 0);
        ctx.rdi() = handle;
        ps4::runtime::orbis::scec_fclose(ctx, file_mem);
        assert(ctx.rax() == 0);
        file_mem.write_bytes(0x00401200, "/app0/out.bin", 14);
        file_mem.write_bytes(0x00401300, "wb", 3);
        ctx.rdi() = 0x00401200; ctx.rsi() = 0x00401300;
        ps4::runtime::orbis::scec_fopen(ctx, file_mem);
        const uint64_t output_handle = ctx.rax();
        file_mem.write_bytes(0x00402200, "xy", 2);
        ctx.rdi() = 0x00402200; ctx.rsi() = 1; ctx.rdx() = 2; ctx.rcx() = output_handle;
        ps4::runtime::orbis::scec_fwrite(ctx, file_mem);
        assert(ctx.rax() == 2);
        ctx.rdi() = '!'; ctx.rsi() = output_handle;
        ps4::runtime::orbis::scec_fputc(ctx, file_mem);
        assert(ctx.rax() == static_cast<uint64_t>('!'));
        ctx.rdi() = output_handle;
        ps4::runtime::orbis::scec_fflush(ctx, file_mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_fflush(ctx, file_mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = 99999;
        ps4::runtime::orbis::scec_fflush(ctx, file_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
        ctx.rdi() = output_handle;
        ps4::runtime::orbis::scec_fclose(ctx, file_mem);
        file_mem.write_bytes(0x00401300, "ab", 3);
        ctx.rdi() = 0x00401200; ctx.rsi() = 0x00401300;
        ps4::runtime::orbis::scec_fopen(ctx, file_mem);
        const uint64_t append_handle = ctx.rax();
        ctx.rdi() = 'z'; ctx.rsi() = append_handle;
        ps4::runtime::orbis::scec_fputc(ctx, file_mem);
        assert(ctx.rax() == static_cast<uint64_t>('z'));
        ctx.rdi() = append_handle;
        ps4::runtime::orbis::scec_fclose(ctx, file_mem);
        file_mem.write_bytes(0x00401300, "ab", 3);
        ctx.rdi() = 0x00401200; ctx.rsi() = 0x00401300;
        ps4::runtime::orbis::scec_fopen(ctx, file_mem);
        const uint64_t formatted_handle = ctx.rax();
        file_mem.write_bytes(0x00401400, "%d", 3);
        const uint32_t gp_offset = 0, fp_offset = 48;
        file_mem.write_bytes(0x00401500, &gp_offset, sizeof(gp_offset));
        file_mem.write_bytes(0x00401504, &fp_offset, sizeof(fp_offset));
        file_mem.write64(0x00401508, 0x00401600);
        file_mem.write64(0x00401510, 0x00401700);
        file_mem.write64(0x00401700, 77);
        ctx.rdi() = formatted_handle; ctx.rsi() = 0x00401400; ctx.rdx() = 0x00401500;
        ps4::runtime::orbis::scec_vfprintf(ctx, file_mem);
        assert(ctx.rax() == 2);
        ctx.rdi() = formatted_handle;
        ps4::runtime::orbis::scec_fclose(ctx, file_mem);
        file_mem.write_bytes(0x00401300, "rb", 3);
        ctx.rdi() = 0x00401200; ctx.rsi() = 0x00401300;
        ps4::runtime::orbis::scec_fopen(ctx, file_mem);
        const uint64_t read_handle = ctx.rax();
        ctx.rdi() = 0x00402300; ctx.rsi() = 1; ctx.rdx() = 6; ctx.rcx() = read_handle;
        ps4::runtime::orbis::scec_fread(ctx, file_mem);
        char written[6]{};
        file_mem.read_bytes(0x00402300, written, sizeof(written));
        assert(ctx.rax() == 6 && std::memcmp(written, "xy!z77", 6) == 0);
        ctx.rdi() = read_handle;
        assert((ps4::runtime::orbis::scec_fgetc(ctx, file_mem), ctx.rax()) == static_cast<uint64_t>(-1ll));
        ctx.rdi() = read_handle;
        ps4::runtime::orbis::scec_fclose(ctx, file_mem);
        vfs.reset_for_tests();
        fs::remove_all(dir);
    }

    // Meta 131: cbrt/cbrtf preservam sinal e precisão na ABI XMM.
    {
        ps4::runtime::MemorySpace math_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.xmm[0].f64[0] = -27.0;
        ps4::runtime::orbis::scec_cbrt(ctx, math_mem);
        assert(std::abs(ctx.xmm[0].f64[0] + 3.0) < 1e-12);
        ctx.xmm[0].f32[0] = 125.0f;
        ps4::runtime::orbis::scec_cbrtf(ctx, math_mem);
        assert(std::abs(ctx.xmm[0].f32[0] - 5.0f) < 1e-6f);
        ctx.xmm[0].f64[0] = std::numeric_limits<double>::infinity();
        ps4::runtime::orbis::scec_cbrt(ctx, math_mem);
        assert(std::isinf(ctx.xmm[0].f64[0]));
    }

    // Meta 132: modf escreve parte integral guest e retorna fração assinada.
    {
        ps4::runtime::MemorySpace math_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 0x00401000;
        ctx.xmm[0].f64[0] = -3.25;
        ps4::runtime::orbis::scec_modf(ctx, math_mem);
        assert(math_mem.read64(0x00401000) == std::bit_cast<uint64_t>(-3.0));
        assert(std::abs(ctx.xmm[0].f64[0] + 0.25) < 1e-12);
        ctx.xmm[0].f64[0] = 7.0;
        ps4::runtime::orbis::scec_modf(ctx, math_mem);
        assert(math_mem.read64(0x00401000) == std::bit_cast<uint64_t>(7.0));
        assert(ctx.xmm[0].f64[0] == 0.0);
    }

    // Meta 133: sprintf_s termina saída válida e limpa em truncamento.
    {
        ps4::runtime::MemorySpace fmt_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        fmt_mem.write_bytes(0x00401000, "v=%d", 5);
        ctx.rdi() = 0x00402000; ctx.rsi() = 16; ctx.rdx() = 0x00401000; ctx.regs[8] = 17;
        ps4::runtime::orbis::scec_sprintf_s(ctx, fmt_mem);
        assert(ctx.rax() == 4);
        char output[16]{};
        fmt_mem.read_bytes(0x00402000, output, sizeof(output));
        assert(std::strcmp(output, "v=17") == 0);
        ctx.rsi() = 3;
        ps4::runtime::orbis::scec_sprintf_s(ctx, fmt_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
        uint8_t first = 0xFF;
        fmt_mem.read_bytes(0x00402000, &first, 1);
        assert(first == 0);
    }

    // Meta 134: time retorna epoch seconds e grava no ponteiro opcional.
    {
        ps4::runtime::MemorySpace time_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_time(ctx, time_mem);
        assert(static_cast<int64_t>(ctx.rax()) > 1'700'000'000);
        assert(time_mem.read64(0x00401000) == ctx.rax());
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_time(ctx, time_mem);
        assert(static_cast<int64_t>(ctx.rax()) > 1'700'000'000);
    }

    // Meta 145: gmtime converte epoch em UTC e grava os nove campos tm guest.
    {
        ps4::runtime::MemorySpace tm_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        tm_mem.write64(0x00401000, 0);
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_gmtime(ctx, tm_mem);
        assert(ctx.rax() != 0);
        int32_t fields[9]{};
        tm_mem.read_bytes(ctx.rax(), fields, sizeof(fields));
        const int32_t expected[9] = {0, 0, 0, 1, 0, 70, 4, 0, 0};
        assert(std::memcmp(fields, expected, sizeof(fields)) == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_gmtime(ctx, tm_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 147: chamada virtual pura retorna erro controlado após diagnóstico explícito.
    {
        ps4::runtime::MemorySpace pure_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_pure_virtual(ctx, pure_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 148: rethrow suportado apenas como diagnóstico controlado no runtime atual.
    {
        ps4::runtime::MemorySpace exception_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_rethrow_primary_exception(ctx, exception_mem);
        assert(ctx.rax() == 0);
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_rethrow_primary_exception(ctx, exception_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 149: std::terminate registra erro e retorna controle de forma segura ao host.
    {
        ps4::runtime::MemorySpace terminate_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_terminate(ctx, terminate_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 150: bad allocation guest produz diagnóstico/erro sem lançar no host.
    {
        ps4::runtime::MemorySpace alloc_error_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_bad_alloc(ctx, alloc_error_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 151: _Xlength_error consome texto guest e retorna erro controlado.
    {
        ps4::runtime::MemorySpace length_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        length_mem.write_bytes(0x00401000, "vector too long", 16);
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_length_error(ctx, length_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_length_error(ctx, length_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 152: incrementa referenceCount no cabeçalho x64 libc++abi guest.
    {
        ps4::runtime::MemorySpace exception_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        constexpr uint64_t thrown_object = 0x00402000;
        constexpr uint64_t reference_count = thrown_object - 128 + 8;
        exception_mem.write64(reference_count, 3);
        ctx.rdi() = thrown_object;
        ps4::runtime::orbis::scec_increment_exception_refcount(ctx, exception_mem);
        assert(ctx.rax() == 0);
        assert(exception_mem.read64(reference_count) == 4);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_increment_exception_refcount(ctx, exception_mem);
        assert(ctx.rax() == 0);
        assert(exception_mem.read64(reference_count) == 4);
    }

    // Meta 153: decrementa, evita underflow e despacha destrutor guest no zero.
    {
        auto& heap = ps4::runtime::HeapAllocator::instance();
        heap.reset_for_tests();
        ps4::runtime::MemorySpace exception_mem(16 * 1024 * 1024, 0x00400000);
        const uint64_t header = heap.alloc(exception_mem, 128, 16);
        const uint64_t thrown_object = header + 128;
        exception_mem.write64(header + 8, 2);
        exception_mem.write64(header + 24, 0x00ABCDEF);
        auto& sync = ps4::runtime::SyncManager::instance();
        sync.register_function(0x00ABCDEF, guest_exception_destructor);
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = thrown_object;
        ps4::runtime::orbis::scec_decrement_exception_refcount(ctx, exception_mem);
        assert(ctx.rax() == 0 && exception_mem.read64(header + 8) == 1);
        ps4::runtime::orbis::scec_decrement_exception_refcount(ctx, exception_mem);
        assert(ctx.rax() == 0 && exception_mem.read64(header + 8) == 0);
        assert(g_exception_destructor_arg == thrown_object);
        assert(!heap.owns(header));
        ps4::runtime::orbis::scec_decrement_exception_refcount(ctx, exception_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_decrement_exception_refcount(ctx, exception_mem);
        assert(ctx.rax() == 0);
        sync.reset_for_tests();
        heap.reset_for_tests();
    }

    // Meta 154: _Xout_of_range reporta mensagem guest limitada e aceita ponteiro nulo.
    {
        ps4::runtime::MemorySpace range_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        range_mem.write_bytes(0x00401000, "index out of range", 19);
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_out_of_range(ctx, range_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_out_of_range(ctx, range_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 155: _Stoul converte decimal/hex e grava endptr guest.
    {
        ps4::runtime::MemorySpace stoul_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        stoul_mem.write_bytes(0x00401000, "429 tail", 9);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000; ctx.rdx() = 10;
        ps4::runtime::orbis::scec_stoul(ctx, stoul_mem);
        assert(ctx.rax() == 429);
        assert(stoul_mem.read64(0x00402000) == 0x00401003);
        stoul_mem.write_bytes(0x00401000, "0x2af!", 7);
        ctx.rdx() = 0;
        ps4::runtime::orbis::scec_stoul(ctx, stoul_mem);
        assert(ctx.rax() == 0x2af);
        assert(stoul_mem.read64(0x00402000) == 0x00401005);
    }

    // Meta 157: bad_function_call registra erro sem lançar no host.
    {
        ps4::runtime::MemorySpace bad_function_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_bad_function_call(ctx, bad_function_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 156: abort guest deixa erro explícito sem encerrar o processo host.
    {
        ps4::runtime::MemorySpace abort_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_abort(ctx, abort_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 166: _Getptoupper retorna mapa de bytes guest com slot EOF.
    {
        ps4::runtime::MemorySpace upper_mem(0x10000, 0x00400000);
        upper_mem.configure_dynamic_range(0x00401000, 0x0040E000);
        upper_mem.write64(0x0040EC00, 0x1122334455667788ULL);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_getptoupper(ctx, upper_mem);
        const uint64_t table = ctx.rax();
        assert(table != 0);
        uint16_t eof = 0, lower = 0, digit = 0;
        upper_mem.read_bytes(table - 2, &eof, sizeof(eof));
        upper_mem.read_bytes(table + 'a' * 2, &lower, sizeof(lower));
        upper_mem.read_bytes(table + '7' * 2, &digit, sizeof(digit));
        assert(eof == 0xFFFF && lower == 'A' && digit == '7');
        assert(table < 0x0040E000 && upper_mem.read64(0x0040EC00) == 0x1122334455667788ULL);
    }

    // Meta 165: _Getptolower retorna mapa de bytes guest com slot EOF.
    {
        ps4::runtime::MemorySpace lower_mem(0x10000, 0x00400000);
        lower_mem.configure_dynamic_range(0x00401000, 0x0040E000);
        lower_mem.write64(0x0040EE00, 0x8877665544332211ULL);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_getptolower(ctx, lower_mem);
        const uint64_t table = ctx.rax();
        assert(table != 0);
        uint16_t eof = 0, upper = 0, digit = 0;
        lower_mem.read_bytes(table - 2, &eof, sizeof(eof));
        lower_mem.read_bytes(table + 'A' * 2, &upper, sizeof(upper));
        lower_mem.read_bytes(table + '7' * 2, &digit, sizeof(digit));
        assert(eof == 0xFFFF && upper == 'a' && digit == '7');
        assert(table < 0x0040E000 && lower_mem.read64(0x0040EE00) == 0x8877665544332211ULL);
    }

    // Meta 164: _Getpctype retorna tabela guest CRT com slot EOF e flags ASCII.
    {
        ps4::runtime::MemorySpace ctype_mem(0x10000, 0x00400000);
        ctype_mem.configure_dynamic_range(0x00401000, 0x0040E000);
        ctype_mem.write64(0x0040F000, 0xAABBCCDDEEFF0011ULL);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_getpctype(ctx, ctype_mem);
        const uint64_t table = ctx.rax();
        assert(table != 0);
        uint16_t eof = 1, upper = 0, digit = 0, space = 0;
        ctype_mem.read_bytes(table - 2, &eof, sizeof(eof));
        ctype_mem.read_bytes(table + 'A' * 2, &upper, sizeof(upper));
        ctype_mem.read_bytes(table + '7' * 2, &digit, sizeof(digit));
        ctype_mem.read_bytes(table + ' ' * 2, &space, sizeof(space));
        assert(eof == 0);
        assert((upper & 0x0101) == 0x0101);
        assert((digit & 0x0084) == 0x0084);
        assert((space & 0x0048) == 0x0048);
        ps4::runtime::orbis::scec_getpctype(ctx, ctype_mem);
        assert(ctx.rax() == table);
        assert(table < 0x0040E000 && ctype_mem.read64(0x0040F000) == 0xAABBCCDDEEFF0011ULL);
    }

    // Meta 163: strtok separa tokens guest e continua com ponteiro nulo.
    {
        ps4::runtime::MemorySpace tok_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        tok_mem.write_bytes(0x00401000, ",one,,two", 10);
        tok_mem.write_bytes(0x00402000, ",", 2);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scec_strtok(ctx, tok_mem);
        assert(ctx.rax() == 0x00401001);
        char token[4]{};
        tok_mem.read_bytes(ctx.rax(), token, 4);
        assert(std::strcmp(token, "one") == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_strtok(ctx, tok_mem);
        assert(ctx.rax() == 0x00401006);
        tok_mem.read_bytes(ctx.rax(), token, 4);
        assert(std::strcmp(token, "two") == 0);
        ps4::runtime::orbis::scec_strtok(ctx, tok_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 162: strspn mede prefixo composto pelo conjunto aceito.
    {
        ps4::runtime::MemorySpace span_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        span_mem.write_bytes(0x00401000, "abcabx", 7);
        span_mem.write_bytes(0x00402000, "cba", 4);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scec_strspn(ctx, span_mem);
        assert(ctx.rax() == 5);
        span_mem.write_bytes(0x00401000, "xyz", 4);
        ps4::runtime::orbis::scec_strspn(ctx, span_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 161: wcscmp compara strings wide guest de 32 bits.
    {
        ps4::runtime::MemorySpace wide_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        const int32_t lhs[] = {65, 937, 0};
        const int32_t same[] = {65, 937, 0};
        const int32_t greater[] = {65, 938, 0};
        wide_mem.write_bytes(0x00401000, lhs, sizeof(lhs));
        wide_mem.write_bytes(0x00402000, same, sizeof(same));
        wide_mem.write_bytes(0x00403000, greater, sizeof(greater));
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scec_wcscmp(ctx, wide_mem);
        assert(ctx.rax() == 0);
        ctx.rsi() = 0x00403000;
        ps4::runtime::orbis::scec_wcscmp(ctx, wide_mem);
        assert(static_cast<int64_t>(ctx.rax()) == -1);
    }

    // Meta 160: wcslen conta code units wide guest de 32 bits.
    {
        ps4::runtime::MemorySpace wide_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        const uint32_t value[] = {L'A', 0x03A9, 0};
        wide_mem.write_bytes(0x00401000, value, sizeof(value));
        ctx.rdi() = 0x00401000;
        ps4::runtime::orbis::scec_wcslen(ctx, wide_mem);
        assert(ctx.rax() == 2);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scec_wcslen(ctx, wide_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 159: strtod retorna double em XMM0 e grava endptr guest.
    {
        ps4::runtime::MemorySpace strtod_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        strtod_mem.write_bytes(0x00401000, " -1.25e2tail", 13);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scec_strtod(ctx, strtod_mem);
        assert(std::abs(ctx.xmm[0].f64[0] + 125.0) < 1e-12);
        assert(strtod_mem.read64(0x00402000) == 0x00401008);
        strtod_mem.write_bytes(0x00401000, "text", 5);
        ps4::runtime::orbis::scec_strtod(ctx, strtod_mem);
        assert(ctx.xmm[0].f64[0] == 0.0);
        assert(strtod_mem.read64(0x00402000) == 0x00401000);
    }

    // Meta 158: _Execute_once despacha callback uma vez e mantém o contexto guest.
    {
        ps4::runtime::MemorySpace once_mem(0x10000, 0x00400000);
        auto& sync = ps4::runtime::SyncManager::instance();
        sync.register_function(0x00FEDCBA, guest_once_callback);
        g_once_callback_calls = 0;
        ps4::runtime::CpuContext ctx;
        ctx.rsp() = 0x0040F000;
        once_mem.write64(0x00401000, 0);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00FEDCBA; ctx.rdx() = 0x00402000;
        ps4::runtime::orbis::scec_execute_once(ctx, once_mem);
        assert(ctx.rax() == 1 && g_once_callback_calls == 1);
        assert(once_mem.read64(0x00401000) == 2);
        assert(once_mem.read64(0x00402000) == 42);
        ps4::runtime::orbis::scec_execute_once(ctx, once_mem);
        assert(ctx.rax() == 1 && g_once_callback_calls == 1);
        sync.reset_for_tests();
    }

    // Meta 142: sscanf escreve inteiros e strings nos endereços guest.
    {
        ps4::runtime::MemorySpace scan_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        scan_mem.write_bytes(0x00401000, "-42 beta", 9);
        scan_mem.write_bytes(0x00401100, "%d %4s", 7);
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00401100;
        ctx.rdx() = 0x00402000; ctx.rcx() = 0x00402100;
        ps4::runtime::orbis::scec_sscanf(ctx, scan_mem);
        int32_t parsed = 0;
        scan_mem.read_bytes(0x00402000, &parsed, sizeof(parsed));
        char word[5]{};
        scan_mem.read_bytes(0x00402100, word, sizeof(word));
        assert(ctx.rax() == 2 && parsed == -42 && std::strcmp(word, "beta") == 0);
        scan_mem.write_bytes(0x00401000, "none", 5);
        scan_mem.write_bytes(0x00401100, "%d", 3);
        ps4::runtime::orbis::scec_sscanf(ctx, scan_mem);
        assert(ctx.rax() == static_cast<uint64_t>(-1ll));
    }

    // Meta 135: compare-exchange atualiza valor ou expected atomicamente.
    {
        ps4::runtime::MemorySpace atomic_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        uint32_t value = 5;
        atomic_mem.write_bytes(0x00401000, &value, sizeof(value));
        atomic_mem.write_bytes(0x00401004, &value, sizeof(value));
        ctx.rdi() = 0x00401000; ctx.rsi() = 0x00401004; ctx.rdx() = 9;
        ps4::runtime::orbis::scec_atomic_compare_exchange4(ctx, atomic_mem);
        atomic_mem.read_bytes(0x00401000, &value, sizeof(value));
        assert(ctx.rax() == 1 && value == 9);
        value = 3;
        atomic_mem.write_bytes(0x00401004, &value, sizeof(value));
        ps4::runtime::orbis::scec_atomic_compare_exchange4(ctx, atomic_mem);
        atomic_mem.read_bytes(0x00401004, &value, sizeof(value));
        assert(ctx.rax() == 0 && value == 9);
    }

    // Meta 136: fora de stack unwinding C++ não há exceção não capturada.
    {
        ps4::runtime::MemorySpace exception_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ps4::runtime::orbis::scec_uncaught_exception(ctx, exception_mem);
        assert(ctx.rax() == 0);
    }

    // Meta 137: fabs/floor/ceil preservam precisão float/double e direção.
    {
        ps4::runtime::MemorySpace math_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.xmm[0].f64[0] = -2.25;
        ps4::runtime::orbis::scec_fabs(ctx, math_mem);
        assert(ctx.xmm[0].f64[0] == 2.25);
        ctx.xmm[0].f64[0] = -2.25;
        ps4::runtime::orbis::scec_floor(ctx, math_mem);
        assert(ctx.xmm[0].f64[0] == -3.0);
        ctx.xmm[0].f64[0] = -2.25;
        ps4::runtime::orbis::scec_ceil(ctx, math_mem);
        assert(ctx.xmm[0].f64[0] == -2.0);
        ctx.xmm[0].f32[0] = 3.25f;
        ps4::runtime::orbis::scec_floorf(ctx, math_mem);
        assert(ctx.xmm[0].f32[0] == 3.0f);
        ctx.xmm[0].f32[0] = 3.25f;
        ps4::runtime::orbis::scec_ceilf(ctx, math_mem);
        assert(ctx.xmm[0].f32[0] == 4.0f);
        ctx.xmm[0].f32[0] = -0.5f;
        ps4::runtime::orbis::scec_fabsf(ctx, math_mem);
        assert(ctx.xmm[0].f32[0] == 0.5f);
    }

    // Meta 138: modff escreve integral de 32 bits e retorna fração float.
    {
        ps4::runtime::MemorySpace math_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;
        ctx.rdi() = 0x00401000;
        ctx.xmm[0].f32[0] = -4.75f;
        ps4::runtime::orbis::scec_modff(ctx, math_mem);
        float integral = 0;
        math_mem.read_bytes(0x00401000, &integral, sizeof(integral));
        assert(integral == -4.0f);
        assert(std::abs(ctx.xmm[0].f32[0] + 0.75f) < 1e-6f);
    }

    // Meta 31: Sistema de Arquivos Orbis OS (sceKernelOpen/Read/Write/Lseek/Close/Stat/Fstat)
    {
        namespace fs = std::filesystem;
        const fs::path tmp_dir = fs::temp_directory_path() / "ps4recomp_meta31_vfs";
        fs::create_directories(tmp_dir);
        {
            std::ofstream ofs(tmp_dir / "data.bin", std::ios::binary);
            ofs << "ORBIS_VFS_OK";
        }

        auto& vfs = ps4::runtime::VfsDevice::instance();
        vfs.reset_for_tests();
        vfs.mount_directory(tmp_dir.string());

        ps4::runtime::MemorySpace io_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;

        io_mem.write_bytes(0x00401000, "/app0/data.bin", 15);
        // sceKernelStat("/app0/data.bin", sb)
        ctx.rdi() = 0x00401000;
        ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::sceKernelStat(ctx, io_mem);
        assert(ctx.rax() == 0);
        assert(io_mem.read64(0x00402000 + 72) == 12);

        // sceKernelOpen("/app0/data.bin")
        ctx.rdi() = 0x00401000;
        ctx.rsi() = 0;
        ctx.rdx() = 0;
        ps4::runtime::orbis::sceKernelOpen(ctx, io_mem);
        const int32_t fd = static_cast<int32_t>(ctx.rax());
        assert(fd >= 100);

        // sceKernelFstat(fd, sb2)
        ctx.rdi() = static_cast<uint64_t>(fd);
        ctx.rsi() = 0x00402200;
        ps4::runtime::orbis::sceKernelFstat(ctx, io_mem);
        assert(ctx.rax() == 0);
        assert(io_mem.read64(0x00402200 + 72) == 12);

        // sceKernelLseek(fd, 6, SEEK_SET=0) + sceKernelRead(fd, buf, 6) -> "VFS_OK"
        ctx.rdi() = static_cast<uint64_t>(fd);
        ctx.rsi() = 6;
        ctx.rdx() = 0;
        ps4::runtime::orbis::sceKernelLseek(ctx, io_mem);
        assert(ctx.rax() == 6);

        ctx.rdi() = static_cast<uint64_t>(fd);
        ctx.rsi() = 0x00403000;
        ctx.rdx() = 6;
        ps4::runtime::orbis::sceKernelRead(ctx, io_mem);
        assert(ctx.rax() == 6);
        char out[7]{};
        io_mem.read_bytes(0x00403000, out, 6);
        assert(std::strcmp(out, "VFS_OK") == 0);

        // sceKernelWrite em stdout (fd=1) e em fd de arquivo (somente leitura -> -1)
        io_mem.write_bytes(0x00403100, "hello\n", 6);
        ctx.rdi() = 1;
        ctx.rsi() = 0x00403100;
        ctx.rdx() = 6;
        ps4::runtime::orbis::sceKernelWrite(ctx, io_mem);
        assert(ctx.rax() == 6);

        ctx.rdi() = static_cast<uint64_t>(fd);
        ctx.rsi() = 0x00403100;
        ctx.rdx() = 6;
        ps4::runtime::orbis::sceKernelWrite(ctx, io_mem);
        assert(static_cast<int64_t>(ctx.rax()) == -1);

        // sceKernelClose(fd)
        ctx.rdi() = static_cast<uint64_t>(fd);
        ps4::runtime::orbis::sceKernelClose(ctx, io_mem);
        assert(ctx.rax() == 0);

        vfs.reset_for_tests();
        fs::remove_all(tmp_dir);
    }

    // Meta 32: Módulos PRX/SPRX (sceKernelLoadStartModule / Dlsym / StopUnloadModule)
    {
        auto& mgr = ps4::runtime::ModuleManager::instance();
        mgr.reset_for_tests();

        ps4::runtime::MemorySpace mod_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;

        mod_mem.write_bytes(0x00401000, "/app0/sce_module/libSceFios2.prx", 33);
        mod_mem.write_bytes(0x00401100, "sceFiosInitialize", 18);

        ctx.rdi() = 0x00401000;
        ctx.regs[9] = 0x00402000; // res_out
        ps4::runtime::orbis::sceKernelLoadStartModule(ctx, mod_mem);
        const int32_t h1 = static_cast<int32_t>(ctx.rax());
        assert(h1 >= 1);
        assert(mgr.is_loaded(h1));

        // Carregar o mesmo módulo retorna o mesmo handle
        ps4::runtime::orbis::sceKernelLoadStartModule(ctx, mod_mem);
        assert(static_cast<int32_t>(ctx.rax()) == h1);

        // Registra símbolo e resolve via sceKernelDlsym
        mgr.register_symbol(h1, "sceFiosInitialize", 0x00801234ULL);
        ctx.rdi() = static_cast<uint64_t>(h1);
        ctx.rsi() = 0x00401100;
        ctx.rdx() = 0x00402100;
        ps4::runtime::orbis::sceKernelDlsym(ctx, mod_mem);
        assert(ctx.rax() == 0);
        assert(mod_mem.read64(0x00402100) == 0x00801234ULL);

        // Descarrega módulo e verifica erro em Dlsym após unload
        ctx.rdi() = static_cast<uint64_t>(h1);
        ctx.regs[9] = 0x00402000;
        ps4::runtime::orbis::sceKernelStopUnloadModule(ctx, mod_mem);
        assert(ctx.rax() == 0);
        assert(!mgr.is_loaded(h1));

        ctx.rdi() = static_cast<uint64_t>(h1);
        ctx.rsi() = 0x00401100;
        ctx.rdx() = 0x00402100;
        ps4::runtime::orbis::sceKernelDlsym(ctx, mod_mem);
        assert(static_cast<int64_t>(ctx.rax()) < 0);

        mgr.reset_for_tests();
    }

    // Meta 37: Sistema de SaveData Orbis OS (libSceSaveData + /savedata0)
    {
        namespace fs = std::filesystem;
        const fs::path save_dir = fs::temp_directory_path() / "ps4recomp_meta37_savedata";
        fs::remove_all(save_dir);

        auto& vfs = ps4::runtime::VfsDevice::instance();
        vfs.reset_for_tests();
        vfs.mount_savedata(save_dir.string());
        {
            std::ofstream ofs(save_dir / "slot0.sav", std::ios::binary);
            ofs << "SAVE_OK_123";
        }

        ps4::runtime::MemorySpace save_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;

        ps4::runtime::orbis::sceSaveDataInitialize(ctx, save_mem);
        assert(ctx.rax() == 0);

        ctx.rdi() = 0x00401000;
        ctx.rsi() = 0x00402000; // mountResult
        ps4::runtime::orbis::sceSaveDataMount(ctx, save_mem);
        assert(ctx.rax() == 0);
        assert(vfs.savedata_mounted());

        char mount_pt[16]{};
        save_mem.read_bytes(0x00402000, mount_pt, sizeof(mount_pt));
        assert(std::strcmp(mount_pt, "/savedata0") == 0);

        // Abre e lê /savedata0/slot0.sav via sceKernelOpen/Read/Close
        save_mem.write_bytes(0x00401200, "/savedata0/slot0.sav", 21);
        ctx.rdi() = 0x00401200;
        ps4::runtime::orbis::sceKernelOpen(ctx, save_mem);
        const int32_t sfd = static_cast<int32_t>(ctx.rax());
        assert(sfd >= 100);

        ctx.rdi() = static_cast<uint64_t>(sfd);
        ctx.rsi() = 0x00403000;
        ctx.rdx() = 11;
        ps4::runtime::orbis::sceKernelRead(ctx, save_mem);
        assert(ctx.rax() == 11);
        char sbuf[12]{};
        save_mem.read_bytes(0x00403000, sbuf, 11);
        assert(std::strcmp(sbuf, "SAVE_OK_123") == 0);

        ctx.rdi() = static_cast<uint64_t>(sfd);
        ps4::runtime::orbis::sceKernelClose(ctx, save_mem);
        assert(ctx.rax() == 0);

        ps4::runtime::orbis::sceSaveDataUmount(ctx, save_mem);
        assert(ctx.rax() == 0);
        assert(!vfs.savedata_mounted());

        ps4::runtime::orbis::sceSaveDataDelete(ctx, save_mem);
        assert(ctx.rax() == 0);
        assert(!fs::exists(save_dir));

        vfs.reset_for_tests();
    }

    // Meta 44: Janela Nativa Win32 + pump_events no VideoOutDevice
    {
        auto& gpu = ps4::runtime::gpu::VideoOutDevice::instance();
        gpu.reset_for_tests();
        assert(!gpu.window_active());
        const bool ok = gpu.enable_window_mode(640, 480, "PS4 Native Window");
#ifdef _WIN32
        assert(ok);
        assert(gpu.window_active());
        assert(gpu.pump_events());
        const int32_t vh = gpu.open(0);
        assert(gpu.submit_flip(vh, 0) == 0);
        assert(gpu.stats().flips == 1);
#else
        (void)ok;
#endif
        gpu.close_window();
        assert(!gpu.window_active());
        gpu.reset_for_tests();
    }

    // Meta 45: AudioOutDevice (sceAudioOutOpen/Output/Close + estatísticas PCM)
    {
        auto& audio = ps4::runtime::audio::AudioOutDevice::instance();
        audio.reset_for_tests();

        ps4::runtime::MemorySpace aud_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;

        // Abre porta stereo (param=1) com grain=256, freq=48000
        ctx.rdi() = 0;
        ctx.rsi() = 0;
        ctx.rdx() = 0;
        ctx.rcx() = 256;
        ctx.regs[8] = 48000;
        ctx.regs[9] = 1;
        ps4::runtime::orbis::sceAudioOutOpen(ctx, aud_mem);
        const int32_t ah = static_cast<int32_t>(ctx.rax());
        assert(ah >= 1);
        assert(audio.stats().active_ports == 1);

        // Escreve 256*2 int16_t = 1024 bytes em MemorySpace e submete
        std::vector<uint8_t> pcm(1024, 0x5A);
        aud_mem.write_bytes(0x00402000, pcm.data(), pcm.size());
        ctx.rdi() = static_cast<uint64_t>(ah);
        ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::sceAudioOutOutput(ctx, aud_mem);
        assert(ctx.rax() == 0);
        assert(audio.stats().submitted_buffers == 1);
        assert(audio.stats().total_samples == 256);
        assert(audio.stats().total_bytes == 1024);
        assert(audio.last_pcm_buffer().size() == 1024 && audio.last_pcm_buffer()[0] == 0x5A);

        ctx.rdi() = static_cast<uint64_t>(ah);
        ps4::runtime::orbis::sceAudioOutClose(ctx, aud_mem);
        assert(ctx.rax() == 0);
        assert(audio.stats().active_ports == 0);

        audio.reset_for_tests();
    }

    // Meta 46: PadDevice (scePadInit/Open/ReadState + estado virtual)
    {
        auto& pad = ps4::runtime::pad::PadDevice::instance();
        pad.reset_for_tests();

        ps4::runtime::MemorySpace pad_mem(0x10000, 0x00400000);
        ps4::runtime::CpuContext ctx;

        ps4::runtime::orbis::scePadInit(ctx, pad_mem);
        assert(ctx.rax() == 0);
        assert(pad.is_initialized());

        ctx.rdi() = 0;
        ctx.rsi() = 0;
        ctx.rdx() = 0;
        ps4::runtime::orbis::scePadOpen(ctx, pad_mem);
        const int32_t ph = static_cast<int32_t>(ctx.rax());
        assert(ph >= 1);

        pad.set_virtual_state(0x4000u, 200, 50, 128, 128); // Cross + analógico esquerdo
        ctx.rdi() = static_cast<uint64_t>(ph);
        ctx.rsi() = 0x00402000;
        ps4::runtime::orbis::scePadReadState(ctx, pad_mem);
        assert(ctx.rax() == 0);

        ps4::runtime::pad::ScePadData out_pad{};
        pad_mem.read_bytes(0x00402000, &out_pad, sizeof(out_pad));
        assert(out_pad.buttons == 0x4000u);
        assert(out_pad.left_stick_x == 200 && out_pad.left_stick_y == 50);
        assert(out_pad.connected == 1 && out_pad.timestamp > 0);

        pad.reset_for_tests();
    }

    // Meta 81: Abstração de Backend Gráfico (GNM vs. AGC)
    {
        auto& gpu = ps4::runtime::gpu::VideoOutDevice::instance();
        gpu.reset_for_tests();

        ps4::runtime::MemorySpace gpu_mem(0x10000, 0x00400000);
        // Pacote Type-3 DRAW_INDEX_AUTO (opcode 0x2D, count=0 -> 1 dword header + 1 dword payload)
        const uint32_t pkt[2] = { (3u << 30) | (0x2Du << 8), 3u };
        gpu_mem.write_bytes(0x00401000, pkt, sizeof(pkt));
        const uint64_t addr = 0x00401000;
        const uint32_t size = sizeof(pkt);
        gpu_mem.write_bytes(0x00402000, &addr, sizeof(addr));
        gpu_mem.write_bytes(0x00402010, &size, sizeof(size));

        gpu.submit_gnm_commands(gpu_mem, 1, 0x00402000, 0x00402010);
        assert(gpu.graphics_api() == ps4::runtime::gpu::GraphicsApiKind::OrbisGnm);
        assert(gpu.stats().submitted_buffers == 1 && gpu.stats().draw_calls == 1 && gpu.stats().agc_submissions == 0);

        gpu.submit_agc_commands(gpu_mem, 1, 0x00402000, 0x00402010);
        assert(gpu.graphics_api() == ps4::runtime::gpu::GraphicsApiKind::ProsperoAgc);
        assert(gpu.stats().submitted_buffers == 2 && gpu.stats().draw_calls == 2 && gpu.stats().agc_submissions == 1);

        // Meta 82: Stubs HLE de PS5 (sceAgcInit / sceAgcDriverSubmitCommandBuffers)
        ps4::runtime::CpuContext agc_ctx;
        ps4::runtime::orbis::sceAgcInit(agc_ctx, gpu_mem);
        assert(agc_ctx.rax() == 0);
        agc_ctx.rdi() = 1;
        agc_ctx.rsi() = 0x00402000;
        agc_ctx.rdx() = 0x00402010;
        ps4::runtime::orbis::sceAgcDriverSubmitCommandBuffers(agc_ctx, gpu_mem);
        assert(agc_ctx.rax() == 0 && gpu.stats().agc_submissions == 2 && gpu.stats().draw_calls == 3);

        gpu.reset_for_tests();
    }

    std::cout << "All Meta 04..82 Runtime tests passed!\n";
    return 0;
}
