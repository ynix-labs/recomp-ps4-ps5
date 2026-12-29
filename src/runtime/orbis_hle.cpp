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
#include <atomic>
#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cctype>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <initializer_list>
#include <limits>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__x86_64__) || defined(__i386__)
#include <x86intrin.h>
#endif

namespace ps4::runtime::orbis {

namespace {

struct GuestExitHandler {
    uint64_t callback;
    uint64_t argument;
    uint64_t dso;
};
std::atomic<bool> g_fios_initialized{false};
std::mutex g_exit_mutex;
std::unordered_map<MemorySpace*, std::vector<GuestExitHandler>> g_exit_handlers;

constexpr uint64_t direct_memory_size = 0x40000000ULL;
uint64_t g_next_direct_phys = 0x10000000ULL;
std::mutex g_direct_memory_mutex;
struct DirectAllocation { uint64_t start, end; uint32_t type; };
std::vector<DirectAllocation> g_direct_allocations;

std::mutex g_cxa_guard_mutex;
std::condition_variable g_cxa_guard_cv;
std::unordered_map<uint64_t, uint8_t> g_cxa_guard_states;
std::array<std::recursive_mutex, 128> g_c_runtime_locks;
std::mutex g_atomic_memory_mutex;
std::mutex g_cxa_refcount_mutex;
struct GuestOnceState {
    std::mutex mutex;
    std::condition_variable cv;
    bool running = false;
    bool complete = false;
};
std::mutex g_once_registry_mutex;
std::unordered_map<const MemorySpace*, std::unordered_map<uint64_t, std::shared_ptr<GuestOnceState>>> g_once_states;
std::mutex g_strtok_mutex;
std::unordered_map<const MemorySpace*, uint64_t> g_strtok_next;
std::mutex g_pctype_mutex;
std::unordered_map<const MemorySpace*, uint64_t> g_pctype_tables;
std::mutex g_ptolower_mutex;
std::unordered_map<const MemorySpace*, uint64_t> g_ptolower_tables;
std::mutex g_ptoupper_mutex;
std::unordered_map<const MemorySpace*, uint64_t> g_ptoupper_tables;
struct IostreamCategoryState {
    uint64_t object = 0;
    uint64_t vtable = 0;
    uint64_t name = 0;
};
std::mutex g_iostream_category_mutex;
std::unordered_map<const MemorySpace*, std::shared_ptr<IostreamCategoryState>> g_iostream_categories;
std::mutex g_locale_facets_mutex;
std::unordered_map<const MemorySpace*, std::unordered_set<uint64_t>> g_locale_facets;
std::unordered_map<const MemorySpace*, uint64_t> g_global_locales;

std::string read_guest_string(MemorySpace& mem, uint64_t address, size_t limit = 65536) {
    std::string value;
    value.reserve(std::min<size_t>(limit, 256));
    for (size_t i = 0; i < limit; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(address + i, &ch, 1);
        if (ch == 0) break;
        value.push_back(static_cast<char>(ch));
    }
    return value;
}

class GuestVarArgs {
public:
    GuestVarArgs(CpuContext& ctx, MemorySpace& mem, std::initializer_list<uint64_t> regs)
        : mem_(mem), regs_(regs), stack_(ctx.rsp() + 8) {}
    GuestVarArgs(MemorySpace& mem, uint64_t va_list_address)
        : mem_(mem), from_va_list_(true) {
        gp_offset_ = mem_.read64(va_list_address) & 0xFFFFFFFFu;
        overflow_ = mem_.read64(va_list_address + 8);
        reg_save_ = mem_.read64(va_list_address + 16);
    }
    uint64_t next() {
        if (from_va_list_) {
            if (gp_offset_ < 48) {
                const uint64_t value = mem_.read64(reg_save_ + gp_offset_);
                gp_offset_ += 8;
                return value;
            }
            const uint64_t value = mem_.read64(overflow_);
            overflow_ += 8;
            return value;
        }
        if (index_ < regs_.size()) return regs_[index_++];
        const uint64_t value = mem_.read64(stack_);
        stack_ += 8;
        return value;
    }
private:
    MemorySpace& mem_;
    std::vector<uint64_t> regs_;
    size_t index_ = 0;
    uint64_t stack_;
    bool from_va_list_ = false;
    uint64_t gp_offset_ = 0;
    uint64_t overflow_ = 0;
    uint64_t reg_save_ = 0;
};

std::string format_guest_string(MemorySpace& mem, std::string_view format, GuestVarArgs& args) {
    std::string output;
    output.reserve(std::min<size_t>(format.size() + 64, 1 << 20));
    auto append_padded = [&](std::string value, int width, bool left, char pad) {
        if (width > (1 << 20)) width = 1 << 20;
        const size_t count = width > 0 && static_cast<size_t>(width) > value.size()
            ? static_cast<size_t>(width) - value.size() : 0;
        if (!left) output.append(count, pad);
        output += value;
        if (left) output.append(count, ' ');
    };
    for (size_t i = 0; i < format.size() && output.size() < (1 << 20); ++i) {
        if (format[i] != '%' || i + 1 >= format.size()) { output.push_back(format[i]); continue; }
        ++i;
        if (format[i] == '%') { output.push_back('%'); continue; }
        bool left = false, zero = false, plus = false, space = false, alternate = false;
        while (i < format.size()) {
            if (format[i] == '-') left = true;
            else if (format[i] == '0') zero = true;
            else if (format[i] == '+') plus = true;
            else if (format[i] == ' ') space = true;
            else if (format[i] == '#') alternate = true;
            else break;
            ++i;
        }
        int width = 0;
        if (i < format.size() && format[i] == '*') { width = static_cast<int32_t>(args.next()); ++i; if (width < 0) { left = true; width = -width; } }
        else while (i < format.size() && std::isdigit(static_cast<unsigned char>(format[i]))) width = std::min(1 << 20, width * 10 + (format[i++] - '0'));
        int precision = -1;
        if (i < format.size() && format[i] == '.') {
            ++i; precision = 0;
            if (i < format.size() && format[i] == '*') { precision = static_cast<int32_t>(args.next()); ++i; if (precision < 0) precision = -1; }
            else while (i < format.size() && std::isdigit(static_cast<unsigned char>(format[i]))) precision = std::min(1 << 20, precision * 10 + (format[i++] - '0'));
        }
        bool wide = false;
        if (i < format.size() && (format[i] == 'l' || format[i] == 'z' || format[i] == 'j' || format[i] == 't')) {
            wide = true; const char length = format[i++]; if (length == 'l' && i < format.size() && format[i] == 'l') ++i;
        } else if (i < format.size() && format[i] == 'h') { ++i; if (i < format.size() && format[i] == 'h') ++i; }
        if (i >= format.size()) break;
        const char spec = format[i];
        std::string value;
        if (spec == 's') {
            const uint64_t ptr = args.next();
            value = ptr == 0 ? "(null)" : read_guest_string(mem, ptr, precision >= 0 ? static_cast<size_t>(precision) : 65536);
            append_padded(std::move(value), width, left, ' ');
            continue;
        }
        if (spec == 'c') value.push_back(static_cast<char>(args.next() & 0xFF));
        else if (spec == 'p') {
            char buffer[32];
            const auto result = std::to_chars(buffer, buffer + sizeof(buffer), args.next(), 16);
            value = "0x" + std::string(buffer, result.ptr);
        } else if (spec == 'd' || spec == 'i' || spec == 'u' || spec == 'x' || spec == 'X' || spec == 'o') {
            const uint64_t raw = args.next();
            const bool signed_value = spec == 'd' || spec == 'i';
            const int base = spec == 'o' ? 8 : ((spec == 'x' || spec == 'X') ? 16 : 10);
            uint64_t number = wide ? raw : static_cast<uint32_t>(raw);
            bool negative = false;
            if (signed_value) {
                const int64_t signed_num = wide ? static_cast<int64_t>(raw) : static_cast<int32_t>(raw);
                if (signed_num < 0) { negative = true; number = static_cast<uint64_t>(-(signed_num + 1)) + 1; }
                else number = static_cast<uint64_t>(signed_num);
            }
            char buffer[65];
            const auto result = std::to_chars(buffer, buffer + sizeof(buffer), number, base);
            value.assign(buffer, result.ptr);
            if (spec == 'X') for (char& ch : value) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            if (precision == 0 && number == 0) value.clear();
            if (precision > static_cast<int>(value.size())) value.insert(0, static_cast<size_t>(precision) - value.size(), '0');
            std::string prefix;
            if (negative) prefix = "-"; else if (signed_value && plus) prefix = "+"; else if (signed_value && space) prefix = " ";
            if (alternate && number != 0 && (spec == 'x' || spec == 'X')) prefix += spec == 'X' ? "0X" : "0x";
            if (alternate && spec == 'o' && (value.empty() || value[0] != '0')) prefix += "0";
            value.insert(0, prefix);
            const char pad = zero && !left && precision < 0 ? '0' : ' ';
            if (pad == '0' && width > static_cast<int>(value.size()) && !prefix.empty()) {
                const size_t zeros = static_cast<size_t>(width) - value.size();
                value.insert(prefix.size(), zeros, '0');
                append_padded(std::move(value), 0, left, ' ');
            } else append_padded(std::move(value), width, left, pad);
            continue;
        } else {
            output.push_back('%');
            output.push_back(spec);
            continue;
        }
        append_padded(std::move(value), width, left, zero && !left ? '0' : ' ');
    }
    return output;
}

} // namespace

void sceKernelUsleep(CpuContext& ctx, MemorySpace& /*mem*/) {
    const uint32_t microseconds = static_cast<uint32_t>(ctx.rdi());
    std::this_thread::sleep_for(std::chrono::microseconds(microseconds));
    ctx.rax() = 0;
}

void sceKernelGetOperationMode(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceKernelGetOperationMode");
    // Base PS5 mode with the low-energy flag cleared.
    if (!ctx.rdi() || !ctx.rsi()) {
        ctx.rax() = static_cast<uint64_t>(-1);
        return;
    }
    mem.write32(ctx.rdi(), 2);
    mem.write32(ctx.rsi(), 0);
    ctx.rax() = 0;
}

void sceKernelIsNeoMode(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceKernelIsNeoMode");
    // The current runtime models the base PS4 mode; PS4 Pro mode is not enabled.
    ctx.rax() = 0;
}

void sceKernelGetProcessTime(CpuContext& ctx, MemorySpace& /*mem*/) {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    ctx.rax() = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(now).count());
}

void sceKernelGetProcessTimeCounter(CpuContext& ctx, MemorySpace& /*mem*/) {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    ctx.rax() = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());
}

void sceKernelGetProcessTimeCounterFrequency(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = 1'000'000'000ULL;
}

void sceKernelReadTsc(CpuContext& ctx, MemorySpace& /*mem*/) {
#if defined(_MSC_VER) || defined(__x86_64__) || defined(__i386__)
    ctx.rax() = __rdtsc();
#else
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    ctx.rax() = static_cast<uint64_t>(now.count());
#endif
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

void sceKernelPread(CpuContext& ctx, MemorySpace& mem) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const uint64_t dst_ptr = ctx.rsi();
    const size_t nbytes = static_cast<size_t>(ctx.rdx());
    const int64_t offset = static_cast<int64_t>(ctx.rcx());
    std::vector<uint8_t> buffer;
    const int64_t count = VfsDevice::instance().pread(fd, buffer, nbytes, offset);
    if (count > 0 && dst_ptr != 0) mem.write_bytes(dst_ptr, buffer.data(), static_cast<size_t>(count));
    ctx.rax() = static_cast<uint64_t>(count);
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

void set_data_folder(CpuContext& ctx, MemorySpace& mem) {
    // O export do módulo PS4 usa um objeto string com buffer em +8 e capacidade em +0x20.
    if (!ctx.rdi()) { ctx.rax() = 0; return; }
    const uint64_t capacity = mem.read64(ctx.rdi() + 0x20);
    const uint64_t source = capacity >= 16 ? mem.read64(ctx.rdi() + 8) : ctx.rdi() + 8;
    std::string folder;
    for (size_t i = 0; source && i < 0x124; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(source + i, &ch, 1);
        if (!ch) break;
        folder.push_back(static_cast<char>(ch));
    }
    VfsDevice::instance().set_data_folder(folder);
    ctx.rax() = 0;
}

void sceKernelDirectMemoryQuery(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdx()) { ctx.rax() = 0x8002000E; return; }
    if ((ctx.rsi() & ~1ULL) || ctx.rcx() < 24) { ctx.rax() = 0x80020016; return; }
    std::lock_guard<std::mutex> lock(g_direct_memory_mutex);
    for (const auto& entry : g_direct_allocations) {
        if ((ctx.rdi() >= entry.start && ctx.rdi() < entry.end) ||
            ((ctx.rsi() & 1) && entry.start >= ctx.rdi())) {
            mem.write64(ctx.rdx(), entry.start);
            mem.write64(ctx.rdx() + 8, entry.end);
            mem.write64(ctx.rdx() + 16, entry.type);
            ctx.rax() = 0;
            return;
        }
    }
    ctx.rax() = 0x8002000D;
}

void sceKernelGetDirectMemorySize(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = direct_memory_size;
}

void sceKernelAllocateDirectMemory(CpuContext& ctx, MemorySpace& mem) {
    // System V AMD64 ABI: rdi=searchStart, rsi=searchEnd, rdx=len, rcx=alignment, r8=memoryType, r9=physAddrOut
    const uint64_t len = ctx.rdx();
    const uint64_t align = (ctx.rcx() > 0) ? ctx.rcx() : 0x4000ULL;
    const uint64_t phys_out_ptr = ctx.regs[9];

    if (!len || !phys_out_ptr || (align & (align - 1)) || ctx.rdi() > ctx.rsi()) {
        ctx.rax() = 0x80020016; return;
    }
    std::lock_guard<std::mutex> lock(g_direct_memory_mutex);
    const uint64_t begin = std::max(g_next_direct_phys, ctx.rdi());
    const uint64_t end = std::min(direct_memory_size, ctx.rsi());
    if (begin > end || align - 1 > end - begin) { ctx.rax() = 0x8002000C; return; }
    const uint64_t allocated_phys = (begin + align - 1) & ~(align - 1);
    if (allocated_phys > end || len > end - allocated_phys) { ctx.rax() = 0x8002000C; return; }
    g_next_direct_phys = allocated_phys + len;
    g_direct_allocations.push_back({allocated_phys, allocated_phys + len, static_cast<uint32_t>(ctx.regs[8])});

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

    uint64_t mapped_vaddr = mem.map_dynamic(len, align, static_cast<uint32_t>(ctx.rdx()), ctx.regs[8]);
    bool mapped = mapped_vaddr != 0;
    if (!mapped && addr_inout_ptr != 0 && mem.read64(addr_inout_ptr) == 0) {
        mapped_vaddr = mem.map_sparse_dynamic(len, align, static_cast<uint32_t>(ctx.rdx()), ctx.regs[8]);
        mapped = mapped_vaddr != 0;
    }
    if (!mapped) { ctx.rax() = 0x8002000C; return; }

    if (addr_inout_ptr != 0) {
        mem.write64(addr_inout_ptr, mapped_vaddr);
    }
    ctx.rax() = 0; // SCE_OK
}

void scePthreadSemInit(CpuContext& ctx, MemorySpace& mem) {
    const uint32_t value = static_cast<uint32_t>(ctx.rdx());
    if (!ctx.rdi()) { ctx.rax() = 0x8002000E; return; }
    if (ctx.rsi() != 0 || value > INT32_MAX) { ctx.rax() = 0x80020016; return; }
    const auto handle = SyncManager::instance().create_sema(static_cast<int32_t>(value), INT32_MAX);
    mem.write64(ctx.rdi(), handle);
    ctx.rax() = 0;
}

void scePthreadSemDestroy(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 0x8002000E; return; }
    const int32_t result = SyncManager::instance().delete_sema(mem.read64(ctx.rdi()));
    if (result == 0) mem.write64(ctx.rdi(), 0);
    ctx.rax() = result == 0 ? 0 : result == 16 ? 0x80020010 : 0x80020016;
}

void scePthreadSemWait(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 0x8002000E; return; }
    const int32_t result = SyncManager::instance().wait_sema(mem.read64(ctx.rdi()), 1);
    ctx.rax() = result == 0 ? 0 : 0x80020016;
}

void scePthreadSemTrywait(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 0x8002000E; return; }
    const int32_t result = SyncManager::instance().try_wait_sema(mem.read64(ctx.rdi()));
    ctx.rax() = result == 0 ? 0 : result == 16 ? 0x80020023 : 0x80020016;
}

void scePthreadSemPost(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 0x8002000E; return; }
    const int32_t result = SyncManager::instance().signal_sema(mem.read64(ctx.rdi()), 1);
    ctx.rax() = result == 0 ? 0 : 0x80020016;
}

void scePthreadMutexattrInit(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = HeapAllocator::instance().calloc(mem, 1, sizeof(uint64_t));
    if (!attr) { ctx.rax() = 12; return; }
    mem.write64(ctx.rdi(), attr);
    ctx.rax() = 0;
}

void scePthreadCondattrInit(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = HeapAllocator::instance().calloc(mem, 1, sizeof(uint64_t));
    if (!attr) { ctx.rax() = 12; return; }
    mem.write64(ctx.rdi(), attr);
    ctx.rax() = 0;
}

void scePthreadCondattrDestroy(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    if (!HeapAllocator::instance().owns(attr)) { ctx.rax() = 22; return; }
    HeapAllocator::instance().free(attr);
    mem.write64(ctx.rdi(), 0);
    ctx.rax() = 0;
}

void scePthreadAttrInit(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    constexpr size_t attr_size = 0x40;
    const uint64_t attr = HeapAllocator::instance().calloc(mem, 1, attr_size);
    if (!attr) { ctx.rax() = 12; return; }
    mem.write64(ctx.rdi(), attr);
    ctx.rax() = 0;
}

void scePthreadAttrSetstacksize(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    const uint64_t stack_size = ctx.rsi();
    if (!HeapAllocator::instance().owns(attr) || stack_size < 0x4000ULL) {
        ctx.rax() = 22;
        return;
    }
    mem.write64(attr, stack_size);
    ctx.rax() = 0;
}

void scePthreadAttrSetdetachstate(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    const uint32_t detach_state = static_cast<uint32_t>(ctx.rsi());
    if (!HeapAllocator::instance().owns(attr) || detach_state > 1) {
        ctx.rax() = 22;
        return;
    }
    mem.write32(attr + 12, detach_state);
    ctx.rax() = 0;
}

void scePthreadAttrSetinheritsched(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    const uint32_t inherit_sched = static_cast<uint32_t>(ctx.rsi());
    if (!HeapAllocator::instance().owns(attr) || inherit_sched > 1) {
        ctx.rax() = 22;
        return;
    }
    mem.write32(attr + 16, inherit_sched);
    ctx.rax() = 0;
}

void scePthreadAttrSetaffinity(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    const uint64_t affinity_mask = ctx.rsi();
    if (!HeapAllocator::instance().owns(attr) || affinity_mask == 0 ||
        (affinity_mask & ~0x7FULL) != 0) {
        ctx.rax() = 22;
        return;
    }
    mem.write64(attr + 24, affinity_mask);
    ctx.rax() = 0;
}

void scePthreadAttrSetschedparam(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi() || !ctx.rsi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    if (!HeapAllocator::instance().owns(attr)) { ctx.rax() = 22; return; }
    const uint32_t priority = mem.read32(ctx.rsi());
    // ScePthreadAttr is opaque; retain the guest sched_priority in our local
    // attribute record so the value remains available to later thread setup.
    mem.write32(attr + 8, priority);
    ctx.rax() = 0;
}

void scePthreadAttrDestroy(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    if (!HeapAllocator::instance().owns(attr)) { ctx.rax() = 22; return; }
    HeapAllocator::instance().free(attr);
    mem.write64(ctx.rdi(), 0);
    ctx.rax() = 0;
}

void scePthreadMutexattrDestroy(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    if (!HeapAllocator::instance().owns(attr)) { ctx.rax() = 22; return; }
    HeapAllocator::instance().free(attr);
    mem.write64(ctx.rdi(), 0);
    ctx.rax() = 0;
}

void scePthreadMutexattrSettype(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    const uint32_t type = static_cast<uint32_t>(ctx.rsi());
    if (!HeapAllocator::instance().owns(attr) || type > 3) { ctx.rax() = 22; return; }
    mem.write32(attr, type);
    ctx.rax() = 0;
}

void scePthreadMutexattrGettype(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi() || !ctx.rsi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    if (!HeapAllocator::instance().owns(attr)) { ctx.rax() = 22; return; }
    mem.write32(ctx.rsi(), mem.read32(attr));
    ctx.rax() = 0;
}

void scePthreadMutexattrSetprotocol(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    const uint32_t protocol = static_cast<uint32_t>(ctx.rsi());
    if (!HeapAllocator::instance().owns(attr) || protocol > 2) { ctx.rax() = 22; return; }
    mem.write32(attr + 4, protocol);
    ctx.rax() = 0;
}

void scePthreadMutexattrGetprotocol(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi() || !ctx.rsi()) { ctx.rax() = 22; return; }
    const uint64_t attr = mem.read64(ctx.rdi());
    if (!HeapAllocator::instance().owns(attr)) { ctx.rax() = 22; return; }
    mem.write32(ctx.rsi(), mem.read32(attr + 4));
    ctx.rax() = 0;
}

void libc_mtx_init(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 4; return; }
    mem.write64(ctx.rdi(), SyncManager::instance().create_mutex());
    ctx.rax() = 0;
}

void libc_mtx_lock(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = SyncManager::instance().lock_mutex(handle) == 0 ? 0 : 4;
}

void libc_mtx_unlock(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = SyncManager::instance().unlock_mutex(handle) == 0 ? 0 : 4;
}

void libc_mtx_trylock(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    const auto result = SyncManager::instance().try_lock_mutex(handle);
    ctx.rax() = result == 0 ? 0 : result == 16 ? 3 : 4;
}

void libc_mtx_destroy(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    if (SyncManager::instance().destroy_mutex(handle) == 0) mem.write64(ctx.rdi(), 0);
}

void libc_cnd_init(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 4; return; }
    mem.write64(ctx.rdi(), SyncManager::instance().create_condition());
    ctx.rax() = 0;
}

void libc_cnd_destroy(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    const bool ok = SyncManager::instance().destroy_condition(handle) == 0;
    if (ok) mem.write64(ctx.rdi(), 0);
    ctx.rax() = ok ? 0 : 4;
}

void libc_cnd_signal(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = SyncManager::instance().notify_condition(handle, false) == 0 ? 0 : 4;
}

void libc_cnd_broadcast(CpuContext& ctx, MemorySpace& mem) {
    const auto handle = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    ctx.rax() = SyncManager::instance().notify_condition(handle, true) == 0 ? 0 : 4;
}

void libc_cnd_wait(CpuContext& ctx, MemorySpace& mem) {
    const auto c = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    const auto m = ctx.rsi() ? mem.read64(ctx.rsi()) : 0;
    ctx.rax() = SyncManager::instance().wait_condition(c, m) == 0 ? 0 : 4;
}

void libc_cnd_timedwait(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdx()) { ctx.rax() = 4; return; }
    const auto c = ctx.rdi() ? mem.read64(ctx.rdi()) : 0;
    const auto m = ctx.rsi() ? mem.read64(ctx.rsi()) : 0;
    const int64_t sec = static_cast<int64_t>(mem.read64(ctx.rdx()));
    const int64_t ns = static_cast<int64_t>(mem.read64(ctx.rdx() + 8));
    if (sec < 0 || sec > 9000000000LL || ns < 0 || ns >= 1000000000) { ctx.rax() = 4; return; }
    const auto deadline = std::chrono::system_clock::time_point(std::chrono::seconds(sec) + std::chrono::nanoseconds(ns));
    const auto remaining = std::chrono::duration_cast<std::chrono::nanoseconds>(deadline - std::chrono::system_clock::now());
    const auto result = SyncManager::instance().wait_condition(c, m, &remaining);
    ctx.rax() = result == 0 ? 0 : result == 1 ? 2 : 4;
}

void pthread_key_create(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    uint32_t key = 0;
    const auto rc = SyncManager::instance().create_key(key, ctx.rsi());
    if (!rc) mem.write32(ctx.rdi(), key);
    ctx.rax() = rc;
}

void pthread_key_delete(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = SyncManager::instance().delete_key(static_cast<uint32_t>(ctx.rdi()));
}

void pthread_getspecific(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = SyncManager::instance().get_key(static_cast<uint32_t>(ctx.rdi()));
}

void tls_get_addr(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) throw std::runtime_error("__tls_get_addr received a null TLS index");
    const uint64_t module = mem.read64(ctx.rdi());
    const uint64_t offset = mem.read64(ctx.rdi() + sizeof(uint64_t));
    if (module != 0) {
        throw std::runtime_error("__tls_get_addr does not support TLS module " + std::to_string(module));
    }
    if (offset > UINT64_MAX - ctx.fs_base) {
        throw std::runtime_error("__tls_get_addr address overflow");
    }
    ctx.rax() = ctx.fs_base + offset;
}

void sceKernelGetModuleInfoFromAddr(CpuContext& ctx, MemorySpace& mem) {
    struct ModuleSegmentInfo { uint64_t address; uint32_t size; int32_t protection; };
    struct ModuleInfoEx {
        uint64_t size;
        char name[256];
        int32_t id;
        uint32_t tls_index;
        uint64_t tls_init_addr;
        uint32_t tls_init_size;
        uint32_t tls_size;
        uint32_t tls_offset;
        uint32_t tls_align;
        uint64_t init_proc_addr;
        uint64_t fini_proc_addr;
        uint64_t reserved1;
        uint64_t reserved2;
        uint64_t eh_frame_hdr_addr;
        uint64_t eh_frame_addr;
        uint32_t eh_frame_hdr_size;
        uint32_t eh_frame_size;
        ModuleSegmentInfo segments[4];
        uint32_t segment_count;
    };
    static_assert(sizeof(ModuleSegmentInfo) == 16);
    static_assert(sizeof(ModuleInfoEx) == 424);

    constexpr uint64_t kEinval = 0x80020016;
    constexpr uint64_t kEfault = 0x8002000E;
    constexpr uint64_t kEsrch = 0x80020003;
    if (ctx.rsi() >= 3) { ctx.rax() = kEinval; return; }
    if (!ctx.rdx()) { ctx.rax() = kEfault; return; }

    const uint64_t address = ctx.rdi();
    const auto regions = mem.regions();
    const bool belongs_to_main_module = std::any_of(regions.begin(), regions.end(), [&](const auto& region) {
        return region.flags == 0x10 && address >= region.start && address < region.end;
    });
    if (!belongs_to_main_module) { ctx.rax() = kEsrch; return; }

    ModuleInfoEx info{};
    info.size = sizeof(info);
    std::memcpy(info.name, "eboot.bin", sizeof("eboot.bin"));
    info.id = 0;
    for (const auto& region : regions) {
        if (region.flags != 0x10 || info.segment_count >= 4) continue;
        auto& segment = info.segments[info.segment_count++];
        segment.address = region.start;
        segment.size = static_cast<uint32_t>(std::min<uint64_t>(region.end - region.start, UINT32_MAX));
        segment.protection = static_cast<int32_t>(region.protection);
    }
    mem.write_bytes(ctx.rdx(), &info, sizeof(info));
    ctx.rax() = 0;
}

void is_signal_return(CpuContext& ctx, MemorySpace&) {
    ctx.rax() = 0;
}

void sceKernelDebugRaiseExceptionOnReleaseMode(CpuContext& ctx, MemorySpace&) {
    RuntimeLogger::instance().log(LogLevel::Info, "KernelDebugRaiseException",
                                  "sceKernelDebugRaiseExceptionOnReleaseMode code=" +
                                      std::to_string(ctx.rdi()));
    ctx.rax() = 0;
}

void sceKernelDebugRaiseException(CpuContext& ctx, MemorySpace&) {
    const std::string message = "sceKernelDebugRaiseException code=" + std::to_string(ctx.rdi());
    RuntimeLogger::instance().log(LogLevel::Info, "KernelDebugRaiseException", message);
    ctx.rax() = 0;
}

void msync(CpuContext& ctx, MemorySpace& mem) {
    constexpr uint64_t kPageSize = 0x1000;
    constexpr uint64_t kMsAsync = 0x1;
    constexpr uint64_t kMsInvalidate = 0x2;
    constexpr uint64_t kEinval = 22;
    constexpr uint64_t kEnomem = 12;
    const uint64_t address = ctx.rdi();
    const uint64_t length = ctx.rsi();
    const uint64_t flags = ctx.rdx();
    if ((flags & ~(kMsAsync | kMsInvalidate)) != 0 ||
        (flags & (kMsAsync | kMsInvalidate)) == (kMsAsync | kMsInvalidate)) {
        ctx.rax() = kEinval;
        return;
    }

    uint64_t range_start = address & ~(kPageSize - 1);
    uint64_t range_end = 0;
    if (length == 0) {
        MemorySpace::Region region{};
        if (!mem.query_region(address, region)) { ctx.rax() = kEnomem; return; }
        range_start = region.start;
        range_end = region.end;
    } else {
        if (address > UINT64_MAX - length) { ctx.rax() = kEinval; return; }
        const uint64_t requested_end = address + length;
        if (requested_end > UINT64_MAX - (kPageSize - 1)) { ctx.rax() = kEinval; return; }
        range_end = (requested_end + kPageSize - 1) & ~(kPageSize - 1);
    }
    if (range_start >= range_end) { ctx.rax() = kEinval; return; }

    uint64_t cursor = range_start;
    while (cursor < range_end) {
        MemorySpace::Region region{};
        if (!mem.query_region(cursor, region) || region.end <= cursor) {
            ctx.rax() = kEnomem;
            return;
        }
        cursor = std::min(range_end, region.end);
    }
    ctx.rax() = 0;
}

void sigfillset(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) {
        ctx.rax() = 22; // EINVAL
        return;
    }
    const std::array<uint64_t, 2> all_signals = {UINT64_MAX, UINT64_MAX};
    mem.write_bytes(ctx.rdi(), all_signals.data(), sizeof(all_signals));
    ctx.rax() = 0;
}

void sigprocmask(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t how = ctx.rdi();
    const uint64_t set_addr = ctx.rsi();
    const uint64_t old_addr = ctx.rdx();
    if (set_addr && how != 1 && how != 2 && how != 3) {
        ctx.rax() = 22; // EINVAL
        return;
    }

    std::array<uint8_t, 16> requested{};
    if (set_addr) mem.read_bytes(set_addr, requested.data(), requested.size());
    if (old_addr) mem.write_bytes(old_addr, ctx.signal_mask.data(), ctx.signal_mask.size());
    if (set_addr) {
        for (size_t i = 0; i < ctx.signal_mask.size(); ++i) {
            if (how == 1) ctx.signal_mask[i] |= requested[i];       // SIG_BLOCK
            else if (how == 2) ctx.signal_mask[i] &= ~requested[i]; // SIG_UNBLOCK
            else ctx.signal_mask[i] = requested[i];                 // SIG_SETMASK
        }
        // SIGKILL (9) and SIGSTOP (17) cannot be blocked on the PS4 ABI.
        ctx.signal_mask[1] &= static_cast<uint8_t>(~0x01U);
        ctx.signal_mask[2] &= static_cast<uint8_t>(~0x01U);
    }
    ctx.rax() = 0;
}

void getpagesize(CpuContext& ctx, MemorySpace&) {
    ctx.rax() = 4096;
}

void mmap(CpuContext& ctx, MemorySpace& mem) {
    constexpr uint64_t kPageSize = 0x1000;
    constexpr uint64_t kMapPrivate = 0x0002;
    constexpr uint64_t kMapAnonymous = 0x1000;
    const uint64_t requested_addr = ctx.rdi();
    const uint64_t length = ctx.rsi();
    const uint64_t protection = ctx.rdx();
    const uint64_t flags = ctx.rcx();
    const int64_t fd = static_cast<int64_t>(ctx.regs[8]);
    const uint64_t offset = ctx.regs[9];
    if (!length || length > UINT64_MAX - (kPageSize - 1) || requested_addr != 0 ||
        (flags & (kMapPrivate | kMapAnonymous)) != (kMapPrivate | kMapAnonymous) ||
        (flags & 0x0001) != 0 || fd != -1 || offset != 0) {
        ctx.rax() = UINT64_MAX; // MAP_FAILED
        return;
    }
    const uint64_t rounded_length = (length + kPageSize - 1) & ~(kPageSize - 1);
    uint64_t address = mem.map_dynamic(rounded_length, kPageSize,
                                       static_cast<uint32_t>(protection), 0);
    if (!address) {
        address = mem.map_sparse_dynamic(rounded_length, kPageSize,
                                         static_cast<uint32_t>(protection), 0);
    }
    ctx.rax() = address ? address : UINT64_MAX;
}

void pthread_setspecific(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = SyncManager::instance().set_key(static_cast<uint32_t>(ctx.rdi()), ctx.rsi());
}

void pthread_cond_init(CpuContext& ctx, MemorySpace& mem) {
    libc_cnd_init(ctx, mem);
    if (ctx.rax() != 0) ctx.rax() = 22;
}
void pthread_cond_destroy(CpuContext& ctx, MemorySpace& mem) {
    libc_cnd_destroy(ctx, mem);
    if (ctx.rax() != 0) ctx.rax() = 22;
}
void pthread_cond_signal(CpuContext& ctx, MemorySpace& mem) {
    libc_cnd_signal(ctx, mem);
    if (ctx.rax() != 0) ctx.rax() = 22;
}
void pthread_cond_broadcast(CpuContext& ctx, MemorySpace& mem) {
    libc_cnd_broadcast(ctx, mem);
    if (ctx.rax() != 0) ctx.rax() = 22;
}
void pthread_cond_wait(CpuContext& ctx, MemorySpace& mem) {
    libc_cnd_wait(ctx, mem);
    if (ctx.rax() != 0) ctx.rax() = 22;
}
void pthread_cond_timedwait(CpuContext& ctx, MemorySpace& mem) {
    libc_cnd_timedwait(ctx, mem);
    ctx.rax() = ctx.rax() == 0 ? 0 : ctx.rax() == 2 ? 110 : 22;
}

void scePthreadCondInit(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) {
        ctx.rax() = 0x80020016;
        return;
    }
    mem.write64(ctx.rdi(), SyncManager::instance().create_condition());
    ctx.rax() = 0;
}

namespace {
std::mutex guest_mutex_init_guard;
std::unordered_map<MemorySpace*, std::unordered_map<uint64_t, uint64_t>> guest_mutex_handles;

void remember_guest_mutex(MemorySpace& mem, uint64_t address, uint64_t handle) {
    if (!address) return;
    std::lock_guard<std::mutex> lock(guest_mutex_init_guard);
    guest_mutex_handles[&mem][address] = handle;
}

uint64_t guest_mutex_handle(MemorySpace& mem, uint64_t address, bool initialize) {
    if (!address) return 0;
    std::lock_guard<std::mutex> lock(guest_mutex_init_guard);
    auto& handles = guest_mutex_handles[&mem];
    const auto it = handles.find(address);
    if (it != handles.end() && SyncManager::instance().has_mutex(it->second)) return it->second;
    if (it != handles.end()) handles.erase(it);
    if (initialize) {
        const uint64_t handle = SyncManager::instance().create_mutex();
        handles[address] = handle;
        mem.write64(address, handle);
        return handle;
    }
    return 0;
}
}

void scec_stack_chk_fail(CpuContext& ctx, MemorySpace& mem) {
    uint64_t guard = 0, saved = 0, return_address = 0;
    std::ostringstream guest_stack;
    try { guard = mem.read64(ctx.regs[12]); } catch (...) {}
    try { saved = mem.read64(ctx.regs[5] - 32); } catch (...) {}
    try { return_address = mem.read64(ctx.rsp()); } catch (...) {}
    for (uint64_t i = 0; i < 6; ++i) {
        uint64_t value = 0;
        try { value = mem.read64(ctx.rsp() + i * 8); } catch (...) { break; }
        if (i) guest_stack << ',';
        guest_stack << "0x" << std::hex << value;
    }
    throw std::runtime_error("Guest stack canary check failed (__stack_chk_fail), R12=" +
        std::to_string(ctx.regs[12]) + ", guard=" + std::to_string(guard) +
        ", saved_at_RBP_minus_32=" + std::to_string(saved) + ", RBP=" + std::to_string(ctx.regs[5]) +
        ", return=0x" + [&] { std::ostringstream out; out << std::hex << return_address; return out.str(); }() +
        ", guest_stack=[" + guest_stack.str() + "]");
}

void scePthreadMutexInit(CpuContext& ctx, MemorySpace& mem) {
    // rdi = ScePthreadMutex*
    const uint64_t handle = SyncManager::instance().create_mutex();
    if (ctx.rdi() != 0) {
        mem.write64(ctx.rdi(), handle);
        remember_guest_mutex(mem, ctx.rdi(), handle);
    }
    ctx.rax() = 0;
}

void scePthreadMutexLock(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = guest_mutex_handle(mem, ctx.rdi(), true);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(SyncManager::instance().lock_mutex(handle)));
}

void scePthreadMutexTrylock(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = guest_mutex_handle(mem, ctx.rdi(), true);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(
        SyncManager::instance().try_lock_mutex(handle)));
}

void scePthreadMutexUnlock(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = guest_mutex_handle(mem, ctx.rdi(), false);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(SyncManager::instance().unlock_mutex(handle)));
}

void scePthreadMutexDestroy(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t handle = guest_mutex_handle(mem, ctx.rdi(), false);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(SyncManager::instance().destroy_mutex(handle)));
    if (ctx.rax() == 0) {
        std::lock_guard<std::mutex> lock(guest_mutex_init_guard);
        guest_mutex_handles[&mem].erase(ctx.rdi());
        mem.write64(ctx.rdi(), 0);
    }
}

void sceKernelCreateSema(CpuContext& ctx, MemorySpace& mem) {
    // rdi = SceKernelSema*, rsi = name, rdx = attr, rcx = initCount, r8 = maxCount
    const auto init_count = static_cast<int32_t>(ctx.rcx());
    const auto max_count = static_cast<int32_t>(ctx.regs[8]);
    const auto effective_max = std::max(1, max_count);
    const bool invalid_initial_count = init_count < 0 || init_count > effective_max;
    if (invalid_initial_count) {
        RuntimeLogger::instance().log(
            LogLevel::Warn, "Sema",
            "sceKernelCreateSema init fora do limite; iniciando bloqueado: init=" +
                std::to_string(init_count) + " max=" + std::to_string(max_count));
    }
    const uint64_t handle = SyncManager::instance().create_sema(
        invalid_initial_count ? 0 : init_count, max_count);
    if (ctx.rdi() != 0) {
        mem.write64(ctx.rdi(), handle);
    }
    {
        std::ostringstream message;
        message << "sceKernelCreateSema out=0x" << std::hex << ctx.rdi()
                << " handle=0x" << handle << " attr=" << std::dec << static_cast<int32_t>(ctx.rdx())
                << " init=" << static_cast<int32_t>(ctx.rcx()) << " max=" << static_cast<int32_t>(ctx.regs[8]);
        RuntimeLogger::instance().log(LogLevel::Trace, "Sema", message.str());
    }
    ctx.rax() = 0;
}

void sceKernelWaitSema(CpuContext& ctx, MemorySpace& /*mem*/) {
    // rdi = SceKernelSema, rsi = needCount
    {
        std::ostringstream message;
        message << "sceKernelWaitSema begin handle=0x" << std::hex << ctx.rdi()
                << " guest_pc=0x" << MemorySpace::current_guest_pc()
                << " thread=0x" << SyncManager::instance().current_thread_id()
                << " need=" << std::dec << static_cast<int32_t>(ctx.rsi());
        RuntimeLogger::instance().log(LogLevel::Trace, "Sema", message.str());
    }
    const auto result = SyncManager::instance().wait_sema(ctx.rdi(), static_cast<int32_t>(ctx.rsi()));
    {
        std::ostringstream message;
        message << "sceKernelWaitSema handle=0x" << std::hex << ctx.rdi()
                << " guest_pc=0x" << MemorySpace::current_guest_pc()
                << " thread=0x" << SyncManager::instance().current_thread_id()
                << " need=" << std::dec << static_cast<int32_t>(ctx.rsi()) << " result=" << result;
        RuntimeLogger::instance().log(LogLevel::Trace, "Sema", message.str());
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(result));
}

void sceKernelSignalSema(CpuContext& ctx, MemorySpace& /*mem*/) {
    // rdi = SceKernelSema, rsi = signalCount
    const int32_t result = SyncManager::instance().signal_sema(ctx.rdi(), static_cast<int32_t>(ctx.rsi()));
    {
        std::ostringstream message;
        message << "sceKernelSignalSema handle=0x" << std::hex << ctx.rdi()
                << " guest_pc=0x" << MemorySpace::current_guest_pc()
                << " thread=0x" << SyncManager::instance().current_thread_id()
                << " count=" << std::dec << static_cast<int32_t>(ctx.rsi())
                << " result=" << result;
        RuntimeLogger::instance().log(LogLevel::Trace, "Sema", message.str());
    }
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(result));
}

void sceKernelDeleteSema(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(
        SyncManager::instance().delete_sema(ctx.rdi())));
}

void sceKernelCreateEventFlag(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = 22; return; }
    const uint64_t handle = SyncManager::instance().create_event_flag(
        static_cast<uint32_t>(ctx.rdx()), ctx.rcx());
    mem.write64(ctx.rdi(), handle);
    ctx.rax() = 0;
}

void sceKernelSetEventFlag(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(
        SyncManager::instance().set_event_flag(ctx.rdi(), ctx.rsi())));
}

void scec_ldiv(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int64_t numerator = static_cast<int64_t>(ctx.rdi());
    const int64_t denominator = static_cast<int64_t>(ctx.rsi());
    if (denominator == 0) {
        ctx.rax() = 0;
        ctx.rdx() = 0;
        return;
    }
    if (numerator == std::numeric_limits<int64_t>::min() && denominator == -1) {
        ctx.rax() = static_cast<uint64_t>(numerator);
        ctx.rdx() = 0;
        return;
    }
    ctx.rax() = static_cast<uint64_t>(numerator / denominator);
    ctx.rdx() = static_cast<uint64_t>(numerator % denominator);
}

void sceKernelCreateEqueue(CpuContext& ctx, MemorySpace& mem) {
    // rdi = SceKernelEqueue* output, rsi = optional queue name.
    const uint64_t handle = SyncManager::instance().create_sema(0, 1);
    if (ctx.rdi() != 0) mem.write64(ctx.rdi(), handle);
    ctx.rax() = 0;
}

void scePthreadCreate(CpuContext& ctx, MemorySpace& mem) {
    // rdi = ScePthread*, rdx = start_routine (vaddr), rcx = arg
    RuntimeLogger::instance().record_hle_call("scePthreadCreate");
    const uint64_t start_vaddr = ctx.rdx();
    const uint64_t arg = ctx.rcx();
    const uint64_t parent_fs_base = ctx.fs_base;
    const auto fn = SyncManager::instance().find_function(start_vaddr);
    uint64_t stack_size = 0x10000ULL;
    if (ctx.rsi() != 0) {
        MemorySpace::Region attr_region;
        const bool dense_attr_slot = ctx.rsi() >= mem.base() &&
            ctx.rsi() - mem.base() <= mem.size() - sizeof(uint64_t);
        const bool sparse_attr_slot = mem.query_region(ctx.rsi(), attr_region) &&
            ctx.rsi() <= attr_region.end && attr_region.end - ctx.rsi() >= sizeof(uint64_t);
        if (!dense_attr_slot && !sparse_attr_slot) {
            ctx.rax() = 22; // EINVAL
            return;
        }
        const uint64_t attr = mem.read64(ctx.rsi());
        if (HeapAllocator::instance().owns(attr)) {
            const uint64_t requested = mem.read64(attr);
            if (requested >= 0x4000ULL && requested <= 0x10000000ULL &&
                requested <= UINT64_MAX - 0xFFFULL) {
                stack_size = (requested + 0xFFFULL) & ~0xFFFULL;
            }
        }
    }
    uint64_t stack_top = 0;
    if (fn) {
        const uint64_t stack_base = mem.map_dynamic(stack_size, 0x1000ULL, 3, 0);
        if (!stack_base) {
            ctx.rax() = 12; // ENOMEM
            return;
        }
        stack_top = stack_base + stack_size - 8ULL;
    }

    {
        std::ostringstream message;
        message << "scePthreadCreate start=0x" << std::hex << start_vaddr
                << " registered=" << (fn != nullptr) << " stack_top=0x" << stack_top
                << " stack_size=0x" << stack_size;
        RuntimeLogger::instance().log(LogLevel::Trace, "Thread", message.str());
    }

    const uint64_t handle = SyncManager::instance().create_thread([fn, start_vaddr, arg, stack_top, parent_fs_base, &mem]() -> uint64_t {
        if (!fn) {
            return arg;
        }
        const uint64_t tls_allocation = mem.map_dynamic(0x1000ULL, 0x1000ULL, 3, 0);
        const uint64_t thread_fs_base = tls_allocation ? tls_allocation + 0x800ULL : parent_fs_base;
        if (tls_allocation) {
            mem.write64(thread_fs_base, thread_fs_base);
        }
        CpuContext thread_ctx{};
        thread_ctx.rdi() = arg;
        thread_ctx.rsp() = stack_top;
        thread_ctx.fs_base = thread_fs_base;
        try {
            fn(thread_ctx, mem);
        } catch (const std::exception& e) {
            std::ostringstream message;
            message << "guest thread start=0x" << std::hex << start_vaddr
                    << " failed pc=0x" << MemorySpace::current_guest_pc()
                    << " reason=" << e.what();
            RuntimeLogger::instance().log(LogLevel::Error, "Thread", message.str());
            throw;
        }
        const auto result = thread_ctx.rax();
        {
            std::ostringstream message;
            message << "guest thread start=0x" << std::hex << start_vaddr
                    << " returned pc=0x" << MemorySpace::current_guest_pc() << " rax=0x" << result;
            RuntimeLogger::instance().log(LogLevel::Trace, "Thread", message.str());
        }
        SyncManager::instance().run_key_destructors(thread_ctx, mem);
        return result;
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

void scePthreadGetprio(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rsi()) { ctx.rax() = 0x8002000E; return; }
    int32_t priority = 0;
    const auto rc = SyncManager::instance().get_thread_priority(ctx.rdi(), priority);
    if (!rc) mem.write32(ctx.rsi(), static_cast<uint32_t>(priority));
    ctx.rax() = rc ? 0x80020000u | static_cast<uint32_t>(rc) : 0;
}

void scePthreadSetprio(CpuContext& ctx, MemorySpace& /*mem*/) {
    const auto rc = SyncManager::instance().set_thread_priority(ctx.rdi(), static_cast<int32_t>(ctx.rsi()));
    ctx.rax() = rc ? 0x80020000u | static_cast<uint32_t>(rc) : 0;
}

void sceKernelVirtualQuery(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdx()) { ctx.rax() = 0x8002000E; return; }
    if (ctx.rsi() != 0 || ctx.rcx() < 0x48) { ctx.rax() = 0x80020016; return; }
    MemorySpace::Region region;
    if (!mem.query_region(ctx.rdi(), region)) { ctx.rax() = 0x8002000C; return; }
    std::array<uint8_t, 0x48> info{};
    auto put = [&](size_t offset, const auto& value) { std::memcpy(info.data() + offset, &value, sizeof(value)); };
    put(0x00, region.start); put(0x08, region.end); put(0x10, region.offset);
    put(0x18, region.protection); put(0x1c, region.type); put(0x20, region.flags);
    mem.write_bytes(ctx.rdx(), info.data(), info.size());
    ctx.rax() = 0;
}

void scePthreadGetaffinity(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rsi()) { ctx.rax() = 22; return; }
    uint64_t mask = 0;
    const int32_t rc = SyncManager::instance().get_thread_affinity(ctx.rdi(), mask);
    if (!rc) mem.write64(ctx.rsi(), mask);
    ctx.rax() = rc;
}

void scePthreadSetaffinity(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = SyncManager::instance().set_thread_affinity(ctx.rdi(), ctx.rsi());
}

void scePthreadSelf(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = SyncManager::instance().current_thread_id();
}

// FIOS lifecycle only. File operations currently use the runtime VFS.
void sceFiosInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
    if (!g_fios_initialized.exchange(true)) {
        RuntimeLogger::instance().log(LogLevel::Warn, "FIOS", "Inicialização parcial; operações assíncronas indisponíveis");
    }
    ctx.rax() = 0;
}

void sceFiosIsInitialized(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = g_fios_initialized.load() ? 1 : 0;
}

void sceFiosTerminate(CpuContext& ctx, MemorySpace& /*mem*/) {
    g_fios_initialized.store(false);
    ctx.rax() = 0;
}

void sceSysmoduleLoadModule(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = 0;
}

void sceSystemServiceParamGetInt(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceSystemServiceParamGetInt");
    if (!ctx.rsi()) {
        ctx.rax() = 0x80A10003ULL; // ORBIS_SYSTEM_SERVICE_ERROR_PARAMETER
        return;
    }

    // Limbo queries the console language during startup. The runtime currently
    // uses the stable default value 0 for system parameters without a host setting.
    mem.write32(ctx.rsi(), 0);
    ctx.rax() = 0;
}

void sceErrorDialogInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceErrorDialogInitialize");
    ctx.rax() = 0;
}

void sceNpCommerceDialogInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceNpCommerceDialogInitialize");
    ctx.rax() = 0;
}

void sceCommonDialogInitialize(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceCommonDialogInitialize");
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

void sceVideoOutAddFlipEvent(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceVideoOutAddFlipEvent");
    ctx.rax() = 0;
}

void sceVideoOutSetBufferAttribute(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceVideoOutSetBufferAttribute");
    const uint64_t output = ctx.rdi();
    if (output == 0) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-1));
        return;
    }
    std::array<uint8_t, 40> attribute{};
    const uint32_t fields[] = {
        static_cast<uint32_t>(ctx.rsi()),
        static_cast<uint32_t>(ctx.rdx()),
        static_cast<uint32_t>(ctx.rcx()),
        static_cast<uint32_t>(ctx.regs[8]),
        static_cast<uint32_t>(ctx.regs[9]),
        static_cast<uint32_t>(mem.read64(ctx.rsp() + 8)),
        0
    };
    for (size_t i = 0; i < std::size(fields); ++i) {
        std::memcpy(attribute.data() + i * sizeof(uint32_t), &fields[i], sizeof(uint32_t));
    }
    mem.write_bytes(output, attribute.data(), attribute.size());
    ctx.rax() = 0;
}

void sceVideoOutRegisterBuffers(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint32_t start_idx = static_cast<uint32_t>(ctx.rsi());
    const uint32_t count = static_cast<uint32_t>(ctx.rcx());
    ctx.rax() = static_cast<uint64_t>(
        gpu::VideoOutDevice::instance().register_buffers(handle, start_idx, count));
    std::ostringstream message;
    message << "sceVideoOutRegisterBuffers guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
            << " handle=" << std::dec << handle << " start=" << start_idx << " count=" << count
            << " result=" << static_cast<int64_t>(ctx.rax());
    RuntimeLogger::instance().log(LogLevel::Trace, "VideoOut", message.str());
}

void sceVideoOutSubmitFlip(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t handle = static_cast<int32_t>(ctx.rdi());
    const uint32_t buf_idx = static_cast<uint32_t>(ctx.rsi());
    ctx.rax() = static_cast<uint64_t>(
        gpu::VideoOutDevice::instance().submit_flip(handle, buf_idx));
    const auto& stats = gpu::VideoOutDevice::instance().stats();
    std::ostringstream message;
    message << "sceVideoOutSubmitFlip guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
            << " handle=" << std::dec << handle << " buffer=" << buf_idx
            << " flips=" << stats.flips << " result=" << static_cast<int64_t>(ctx.rax());
    RuntimeLogger::instance().log(LogLevel::Trace, "VideoOut", message.str());
}

void sceGnmSetCsShader(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceGnmSetCsShader");
    std::ostringstream message;
    message << "sceGnmSetCsShader guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
            << " cmd=0x" << ctx.rdi() << " dwords=" << std::dec << static_cast<uint32_t>(ctx.rsi())
            << " csregs=0x" << std::hex << ctx.rdx() << " arg4=0x" << ctx.rcx()
            << " arg5=0x" << ctx.regs[8] << " arg6=0x" << ctx.regs[9];
    ctx.rax() = static_cast<uint32_t>(-1);
    message << " result=-1 unsupported-compute-shader-payload";
    RuntimeLogger::instance().log(LogLevel::Warn, "GNM", message.str());
}

void sceGnmIsUserPaEnabled(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceGnmIsUserPaEnabled");
    ctx.rax() = 0;
    RuntimeLogger::instance().log(LogLevel::Trace, "GNM", "sceGnmIsUserPaEnabled result=false");
}

void sceGnmSetPsShader(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceGnmSetPsShader");
    const uint64_t command_buffer = ctx.rdi();
    const uint32_t available_dwords = static_cast<uint32_t>(ctx.rsi());
    const uint64_t pixel_shader_registers = ctx.rdx();

    std::ostringstream message;
    message << "sceGnmSetPsShader guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
            << " cmd=0x" << command_buffer << " dwords=" << std::dec << available_dwords
            << " psregs=0x" << std::hex << pixel_shader_registers;
    if (command_buffer != 0 && available_dwords >= 40 && pixel_shader_registers == 0) {
        ctx.rax() = 0;
        message << " result=0 null-registers-noop";
        RuntimeLogger::instance().log(LogLevel::Trace, "GNM", message.str());
        return;
    }

    ctx.rax() = static_cast<uint32_t>(-1);
    message << " result=-1 unsupported-register-payload";
    RuntimeLogger::instance().log(LogLevel::Warn, "GNM", message.str());
}

void sceGnmDrawInitDefaultHardwareState175(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceGnmDrawInitDefaultHardwareState175");
    ctx.rax() = 0;
    std::ostringstream message;
    message << "sceGnmDrawInitDefaultHardwareState175 no-op guest_pc=0x" << std::hex
            << MemorySpace::current_guest_pc();
    RuntimeLogger::instance().log(LogLevel::Trace, "GNM", message.str());
}

void sceGnmSubmitCommandBuffers(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceGnmSubmitCommandBuffers");
    const uint32_t count = static_cast<uint32_t>(ctx.rdi());
    const uint64_t cmd_addrs_ptr = ctx.rsi();
    const uint64_t cmd_sizes_ptr = ctx.rdx();
    {
        std::ostringstream message;
        message << "sceGnmSubmitCommandBuffers begin guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
                << " count=" << std::dec << count << " addrs=0x" << std::hex << cmd_addrs_ptr
                << " sizes=0x" << cmd_sizes_ptr;
        RuntimeLogger::instance().log(LogLevel::Trace, "GNM", message.str());
    }
    gpu::VideoOutDevice::instance().submit_gnm_commands(mem, count, cmd_addrs_ptr, cmd_sizes_ptr);
    ctx.rax() = 0;
    const auto& stats = gpu::VideoOutDevice::instance().stats();
    std::ostringstream message;
    message << "sceGnmSubmitCommandBuffers end buffers=" << stats.submitted_buffers
            << " packets=" << stats.parsed_packets << " draws=" << stats.draw_calls
            << " flips=" << stats.flips;
    RuntimeLogger::instance().log(LogLevel::Trace, "GNM", message.str());
}

void sceGnmSubmitAndFlipCommandBuffers(CpuContext& ctx, MemorySpace& mem) {
    RuntimeLogger::instance().record_hle_call("sceGnmSubmitAndFlipCommandBuffers");
    const uint64_t original_rsp = ctx.rsp();
    const uint32_t video_handle = static_cast<uint32_t>(ctx.regs[9]);
    try {
        const uint32_t buffer_index = static_cast<uint32_t>(mem.read64(original_rsp + 8));
        const uint32_t flip_mode = static_cast<uint32_t>(mem.read64(original_rsp + 16));
        const int64_t flip_arg = static_cast<int64_t>(mem.read64(original_rsp + 24));

        sceGnmSubmitCommandBuffers(ctx, mem);
        if (static_cast<int64_t>(ctx.rax()) == 0) {
            ctx.rdi() = video_handle;
            ctx.rsi() = buffer_index;
            sceVideoOutSubmitFlip(ctx, mem);
        }
        std::ostringstream message;
        message << "sceGnmSubmitAndFlipCommandBuffers handle=" << video_handle
                << " buffer=" << buffer_index << " mode=" << flip_mode
                << " arg=" << flip_arg << " result=" << static_cast<int64_t>(ctx.rax());
        RuntimeLogger::instance().log(LogLevel::Info, "GNM", message.str());
    } catch (const std::exception& error) {
        ctx.rax() = static_cast<uint32_t>(-1);
        RuntimeLogger::instance().log(LogLevel::Error, "GNM",
            std::string("sceGnmSubmitAndFlipCommandBuffers argumentos inválidos: ") + error.what());
    }
}

void sceGnmSubmitDone(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("sceGnmSubmitDone");
    ctx.rax() = 0;
    RuntimeLogger::instance().log(LogLevel::Trace, "GNM", "sceGnmSubmitDone result=0");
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
    if (s.find("shaderBinarySize") != std::string::npos) {
        std::ostringstream message;
        message << "guest shader diagnostic guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
                << " string=0x" << ctx.rdi() << " path=puts";
        RuntimeLogger::instance().log(LogLevel::Trace, "Shader", message.str());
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

void scec_malloc_stats_fast(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t out = ctx.rdi();
    if (!out) { ctx.rax() = 0x80020016; return; }
    const uint32_t header = mem.read32(out);
    if ((header & 0xffff) < 0x28 || (header >> 16) != 1) {
        ctx.rax() = 0x80020016;
        return;
    }
    const auto stats = HeapAllocator::instance().stats();
    mem.write64(out + 8, stats.system_bytes);
    mem.write64(out + 16, stats.system_bytes);
    mem.write64(out + 24, stats.peak_inuse);
    mem.write64(out + 32, stats.inuse);
    ctx.rax() = 0;
}

void scec_operator_new(CpuContext& ctx, MemorySpace& mem) {
    ctx.rax() = HeapAllocator::instance().alloc(mem, static_cast<size_t>(ctx.rdi()));
    if (!ctx.rax()) throw std::bad_alloc();
}

void scec_malloc(CpuContext& ctx, MemorySpace& mem) {
    const size_t requested = static_cast<size_t>(ctx.rdi());
    ctx.rax() = HeapAllocator::instance().alloc(mem, requested);
    if (ctx.rax() == 0) {
        const auto stats = HeapAllocator::instance().stats();
        RuntimeLogger::instance().log(
            LogLevel::Error, "Heap",
            "scec_malloc falhou: pedido=" + std::to_string(requested) +
                " bytes, em_uso=" + std::to_string(stats.inuse) +
                ", pico=" + std::to_string(stats.peak_inuse) +
                ", sistema=" + std::to_string(stats.system_bytes) +
                ", mem_base=" + std::to_string(mem.base()) +
                ", mem_size=" + std::to_string(mem.size()));
    }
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

void scec_memmove(CpuContext& ctx, MemorySpace& mem) {
    // A temporary buffer makes both forward and backward overlaps well-defined.
    scec_memcpy(ctx, mem);
}

static int compare_guest_strings_folded(MemorySpace& mem, uint64_t lhs, uint64_t rhs, size_t limit) {
    for (size_t i = 0; i < limit; ++i) {
        uint8_t a = 0, b = 0;
        mem.read_bytes(lhs + i, &a, 1);
        mem.read_bytes(rhs + i, &b, 1);
        const int folded_a = std::tolower(static_cast<unsigned char>(a));
        const int folded_b = std::tolower(static_cast<unsigned char>(b));
        if (folded_a != folded_b) return folded_a - folded_b;
        if (folded_a == 0) return 0;
    }
    return 0;
}

void scec_strcasecmp(CpuContext& ctx, MemorySpace& mem) {
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(compare_guest_strings_folded(
        mem, ctx.rdi(), ctx.rsi(), 1u << 20)));
}

void scec_strncasecmp(CpuContext& ctx, MemorySpace& mem) {
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(compare_guest_strings_folded(
        mem, ctx.rdi(), ctx.rsi(), static_cast<size_t>(ctx.rdx()))));
}

void scec_memset_s(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const size_t destination_size = static_cast<size_t>(ctx.rsi());
    const uint8_t value = static_cast<uint8_t>(ctx.rdx());
    const size_t count = static_cast<size_t>(ctx.rcx());
    if (count == 0) { ctx.rax() = 0; return; }
    if (dst == 0 || destination_size > (1u << 30)) { ctx.rax() = 22; return; }
    const size_t writable = std::min(destination_size, count);
    if (writable != 0) {
        const std::vector<uint8_t> bytes(writable, value);
        mem.write_bytes(dst, bytes.data(), bytes.size());
    }
    ctx.rax() = count > destination_size ? 34 : 0;
}

void scec_memccpy(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t src = ctx.rsi();
    const uint8_t sentinel = static_cast<uint8_t>(ctx.rdx());
    const size_t count = static_cast<size_t>(ctx.rcx());
    std::vector<uint8_t> copied;
    copied.reserve(std::min(count, mem.size()));
    bool found = false;
    for (size_t i = 0; i < count; ++i) {
        uint8_t byte = 0;
        mem.read_bytes(src + i, &byte, 1);
        copied.push_back(byte);
        if (byte == sentinel) { found = true; break; }
    }
    if (!copied.empty()) mem.write_bytes(dst, copied.data(), copied.size());
    ctx.rax() = found ? dst + copied.size() : 0;
}

void scec_strdup(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t source = ctx.rdi();
    if (source == 0) { ctx.rax() = 0; return; }
    const std::string value = read_guest_string(mem, source, 1u << 20);
    const uint64_t destination = HeapAllocator::instance().alloc(mem, value.size() + 1);
    if (destination != 0) {
        if (!value.empty()) mem.write_bytes(destination, value.data(), value.size());
        const uint8_t nul = 0;
        mem.write_bytes(destination + value.size(), &nul, 1);
    }
    ctx.rax() = destination;
}

void scec_fopen(CpuContext& ctx, MemorySpace& mem) {
    const std::string path = read_guest_string(mem, ctx.rdi());
    const std::string mode = read_guest_string(mem, ctx.rsi(), 16);
    int32_t handle = -1;
    if (mode == "r" || mode == "rb") handle = VfsDevice::instance().open(path);
    else if (mode == "w" || mode == "wb") handle = VfsDevice::instance().open_write(path, false);
    else if (mode == "a" || mode == "ab") handle = VfsDevice::instance().open_write(path, true);
    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(handle));
}

void scec_fread(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const size_t element_size = static_cast<size_t>(ctx.rsi());
    const size_t element_count = static_cast<size_t>(ctx.rdx());
    const int32_t fd = static_cast<int32_t>(ctx.rcx());
    if (element_size == 0 || element_count == 0 || element_count > std::numeric_limits<size_t>::max() / element_size) {
        ctx.rax() = 0;
        return;
    }
    std::vector<uint8_t> data;
    const int64_t bytes_read = VfsDevice::instance().read(fd, data, element_size * element_count);
    if (bytes_read > 0) mem.write_bytes(dst, data.data(), static_cast<size_t>(bytes_read));
    ctx.rax() = bytes_read > 0 ? static_cast<uint64_t>(bytes_read) / element_size : 0;
}

void scec_fwrite(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t src = ctx.rdi();
    const size_t element_size = static_cast<size_t>(ctx.rsi());
    const size_t element_count = static_cast<size_t>(ctx.rdx());
    const int32_t fd = static_cast<int32_t>(ctx.rcx());
    if (element_size == 0 || element_count == 0 || element_count > std::numeric_limits<size_t>::max() / element_size) {
        ctx.rax() = 0;
        return;
    }
    const size_t bytes = element_size * element_count;
    std::vector<uint8_t> data(bytes);
    mem.read_bytes(src, data.data(), bytes);
    const int64_t written = VfsDevice::instance().write(fd, data);
    ctx.rax() = written > 0 ? static_cast<uint64_t>(written) / element_size : 0;
}

void scec_fseek(CpuContext& ctx, MemorySpace& /*mem*/) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const int64_t offset = static_cast<int64_t>(ctx.rsi());
    ctx.rax() = VfsDevice::instance().lseek(fd, offset, static_cast<int32_t>(ctx.rdx())) < 0 ? 1 : 0;
}

void scec_ftell(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = static_cast<uint64_t>(VfsDevice::instance().lseek(static_cast<int32_t>(ctx.rdi()), 0, SEEK_CUR));
}

void scec_fclose(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = VfsDevice::instance().close(static_cast<int32_t>(ctx.rdi())) == 0 ? 0 : 1;
}

void scec_fflush(CpuContext& ctx, MemorySpace& /*mem*/) {
    if (ctx.rdi() == 0) { ctx.rax() = 0; return; }
    uint64_t size = 0;
    ctx.rax() = VfsDevice::instance().fstat(static_cast<int32_t>(ctx.rdi()), size) ? 0 : static_cast<uint64_t>(-1ll);
}

void scec_fgetc(CpuContext& ctx, MemorySpace& /*mem*/) {
    std::vector<uint8_t> byte;
    const int64_t count = VfsDevice::instance().read(static_cast<int32_t>(ctx.rdi()), byte, 1);
    ctx.rax() = count == 1 ? byte[0] : static_cast<uint64_t>(-1ll);
}

void scec_fputc(CpuContext& ctx, MemorySpace& /*mem*/) {
    const uint8_t byte = static_cast<uint8_t>(ctx.rdi());
    const int64_t count = VfsDevice::instance().write(static_cast<int32_t>(ctx.rsi()), std::vector<uint8_t>{byte});
    ctx.rax() = count == 1 ? byte : static_cast<uint64_t>(-1ll);
}

void scec_vfprintf(CpuContext& ctx, MemorySpace& mem) {
    const int32_t fd = static_cast<int32_t>(ctx.rdi());
    const std::string format = read_guest_string(mem, ctx.rsi());
    GuestVarArgs args(mem, ctx.rdx());
    const std::string result = format_guest_string(mem, format, args);
    if (result.find("shaderBinarySize") != std::string::npos) {
        std::ostringstream message;
        message << "guest shader diagnostic guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
                << " format=0x" << ctx.rsi() << " fd=" << std::dec << fd;
        RuntimeLogger::instance().log(LogLevel::Trace, "Shader", message.str());
    }
    std::vector<uint8_t> bytes(result.begin(), result.end());
    const int64_t written = VfsDevice::instance().write(fd, bytes);
    ctx.rax() = written < 0 ? static_cast<uint64_t>(-1ll) : static_cast<uint64_t>(written);
}

void scec_cbrt(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.xmm[0].f64[0] = std::cbrt(ctx.xmm[0].f64[0]);
}

void scec_cbrtf(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.xmm[0].f32[0] = std::cbrt(ctx.xmm[0].f32[0]);
}

void scec_modf(CpuContext& ctx, MemorySpace& mem) {
    double integral = 0.0;
    const double fractional = std::modf(ctx.xmm[0].f64[0], &integral);
    if (ctx.rdi() != 0) mem.write_bytes(ctx.rdi(), &integral, sizeof(integral));
    ctx.xmm[0].f64[0] = fractional;
}

void scec_sprintf_s(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const size_t capacity = static_cast<size_t>(ctx.rsi());
    GuestVarArgs args(ctx, mem, {ctx.regs[8], ctx.regs[9]});
    const std::string result = format_guest_string(mem, read_guest_string(mem, ctx.rdx()), args);
    if (dst == 0 || capacity == 0 || result.size() >= capacity) {
        if (dst != 0 && capacity != 0) {
            const uint8_t nul = 0;
            mem.write_bytes(dst, &nul, 1);
        }
        ctx.rax() = static_cast<uint64_t>(-1ll);
        return;
    }
    if (!result.empty()) mem.write_bytes(dst, result.data(), result.size());
    const uint8_t nul = 0;
    mem.write_bytes(dst + result.size(), &nul, 1);
    ctx.rax() = result.size();
}

void scec_sscanf(CpuContext& ctx, MemorySpace& mem) {
    const std::string input = read_guest_string(mem, ctx.rdi(), 1u << 16);
    const std::string format = read_guest_string(mem, ctx.rsi(), 1u << 16);
    GuestVarArgs args(ctx, mem, {ctx.rdx(), ctx.rcx(), ctx.regs[8], ctx.regs[9]});
    size_t in = 0;
    int assigned = 0;
    bool input_failure = false;
    for (size_t f = 0; f < format.size();) {
        if (std::isspace(static_cast<unsigned char>(format[f]))) {
            while (f < format.size() && std::isspace(static_cast<unsigned char>(format[f]))) ++f;
            while (in < input.size() && std::isspace(static_cast<unsigned char>(input[in]))) ++in;
            continue;
        }
        if (format[f] != '%') {
            if (in >= input.size()) { input_failure = true; break; }
            if (input[in] != format[f]) break;
            ++in; ++f; continue;
        }
        ++f;
        if (f < format.size() && format[f] == '%') {
            if (in >= input.size()) { input_failure = true; break; }
            if (input[in] != '%') break;
            ++in; ++f; continue;
        }
        size_t width = 0;
        while (f < format.size() && std::isdigit(static_cast<unsigned char>(format[f]))) {
            width = std::min<size_t>(1u << 16, width * 10 + static_cast<size_t>(format[f++] - '0'));
        }
        bool wide = false;
        if (f < format.size() && (format[f] == 'l' || format[f] == 'z' || format[f] == 'j' || format[f] == 't')) { wide = true; ++f; }
        if (f >= format.size()) break;
        const char spec = format[f++];
        if (spec == 'c') {
            const size_t n = width == 0 ? 1 : width;
            if (input.size() - std::min(in, input.size()) < n) { input_failure = true; break; }
            const uint64_t dst = args.next();
            mem.write_bytes(dst, input.data() + in, n);
            in += n; ++assigned; continue;
        }
        if (spec == 's') {
            while (in < input.size() && std::isspace(static_cast<unsigned char>(input[in]))) ++in;
            const size_t start = in;
            const size_t max_width = width == 0 ? (1u << 16) : width;
            while (in < input.size() && !std::isspace(static_cast<unsigned char>(input[in])) && in - start < max_width) ++in;
            if (in == start) { input_failure = true; break; }
            const uint64_t dst = args.next();
            mem.write_bytes(dst, input.data() + start, in - start);
            const uint8_t nul = 0;
            mem.write_bytes(dst + in - start, &nul, 1);
            ++assigned; continue;
        }
        int base = 10;
        if (spec == 'i') base = 0;
        else if (spec == 'x' || spec == 'X') base = 16;
        else if (spec == 'o') base = 8;
        else if (spec != 'd' && spec != 'u') break;
        while (in < input.size() && std::isspace(static_cast<unsigned char>(input[in]))) ++in;
        const size_t n = width == 0 ? input.size() - in : std::min(width, input.size() - in);
        if (n == 0) { input_failure = true; break; }
        const std::string token = input.substr(in, n);
        char* end = nullptr;
        const long long parsed = std::strtoll(token.c_str(), &end, base);
        const size_t consumed = static_cast<size_t>(end - token.c_str());
        if (consumed == 0) { input_failure = true; break; }
        const uint64_t dst = args.next();
        if (wide) {
            const uint64_t value = static_cast<uint64_t>(parsed);
            mem.write_bytes(dst, &value, sizeof(value));
        } else {
            const uint32_t value = static_cast<uint32_t>(parsed);
            mem.write_bytes(dst, &value, sizeof(value));
        }
        in += consumed;
        ++assigned;
    }
    ctx.rax() = assigned == 0 && input_failure ? static_cast<uint64_t>(-1ll) : static_cast<uint64_t>(assigned);
}

void scec_time(CpuContext& ctx, MemorySpace& mem) {
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    const int64_t seconds = static_cast<int64_t>(now);
    if (ctx.rdi() != 0) mem.write_bytes(ctx.rdi(), &seconds, sizeof(seconds));
    ctx.rax() = static_cast<uint64_t>(seconds);
}

void scec_gmtime(CpuContext& ctx, MemorySpace& mem) {
    if (ctx.rdi() == 0) { ctx.rax() = 0; return; }
    const int64_t seconds = static_cast<int64_t>(mem.read64(ctx.rdi()));
    const std::time_t timestamp = static_cast<std::time_t>(seconds);
    std::tm utc{};
#if defined(_WIN32)
    if (gmtime_s(&utc, &timestamp) != 0) { ctx.rax() = 0; return; }
#else
    if (gmtime_r(&timestamp, &utc) == nullptr) { ctx.rax() = 0; return; }
#endif
    static std::mutex mutex;
    static std::unordered_map<const MemorySpace*, uint64_t> buffers;
    std::lock_guard<std::mutex> lock(mutex);
    auto it = buffers.find(&mem);
    if (it == buffers.end()) {
        const uint64_t ptr = mem.base() + mem.size() - 9 * sizeof(int32_t);
        it = buffers.emplace(&mem, ptr).first;
    }
    const int32_t fields[9] = {utc.tm_sec, utc.tm_min, utc.tm_hour, utc.tm_mday, utc.tm_mon,
                               utc.tm_year, utc.tm_wday, utc.tm_yday, utc.tm_isdst};
    mem.write_bytes(it->second, fields, sizeof(fields));
    ctx.rax() = it->second;
}

void scec_pure_virtual(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("__cxa_pure_virtual");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "Chamada virtual pura detectada (__cxa_pure_virtual)");
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_rethrow_primary_exception(CpuContext& ctx, MemorySpace& /*mem*/) {
    if (ctx.rdi() != 0) {
        RuntimeLogger::instance().record_hle_call("__cxa_rethrow_primary_exception");
        RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                      "Rethrow de exceção primária não suportado pelo runtime guest");
    }
    ctx.rax() = 0;
}

void scec_terminate(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("std::terminate");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "Término anormal solicitado pelo código guest (std::terminate)");
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_bad_alloc(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("std::_Xbad_alloc");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "Falha de alocação solicitada pelo código guest (_Xbad_alloc)");
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_length_error(CpuContext& ctx, MemorySpace& mem) {
    std::string detail;
    if (ctx.rdi() != 0) {
        try { detail = read_guest_string(mem, ctx.rdi(), 512); }
        catch (const std::exception&) { detail = "mensagem guest inválida"; }
    }
    RuntimeLogger::instance().record_hle_call("std::_Xlength_error");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "Erro de comprimento guest (_Xlength_error): " + detail);
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_increment_exception_refcount(CpuContext& ctx, MemorySpace& mem) {
    constexpr uint64_t kCxaExceptionHeaderSize = 128;
    constexpr uint64_t kReferenceCountOffset = 8;
    const uint64_t thrown_object = ctx.rdi();
    if (thrown_object != 0) {
        if (thrown_object < mem.base() + kCxaExceptionHeaderSize) {
            RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                          "Objeto de exceção guest inválido em refcount increment");
            ctx.rax() = static_cast<uint64_t>(-1ll);
            return;
        }
        std::lock_guard<std::mutex> lock(g_cxa_refcount_mutex);
        const uint64_t field = thrown_object - kCxaExceptionHeaderSize + kReferenceCountOffset;
        mem.write64(field, mem.read64(field) + 1);
    }
    ctx.rax() = 0;
}

void scec_decrement_exception_refcount(CpuContext& ctx, MemorySpace& mem) {
    constexpr uint64_t kCxaExceptionHeaderSize = 128;
    constexpr uint64_t kReferenceCountOffset = 8;
    constexpr uint64_t kDestructorOffset = 24;
    const uint64_t thrown_object = ctx.rdi();
    if (thrown_object == 0) { ctx.rax() = 0; return; }
    if (thrown_object < mem.base() + kCxaExceptionHeaderSize) {
        ctx.rax() = static_cast<uint64_t>(-1ll);
        return;
    }
    const uint64_t header = thrown_object - kCxaExceptionHeaderSize;
    uint64_t destructor_address = 0;
    bool destroy = false;
    {
        std::lock_guard<std::mutex> lock(g_cxa_refcount_mutex);
        const uint64_t field = header + kReferenceCountOffset;
        const uint64_t count = mem.read64(field);
        if (count == 0) { ctx.rax() = static_cast<uint64_t>(-1ll); return; }
        mem.write64(field, count - 1);
        destroy = count == 1;
        if (destroy) destructor_address = mem.read64(header + kDestructorOffset);
    }
    if (destroy) {
        if (destructor_address != 0) {
            const auto destructor = SyncManager::instance().find_function(destructor_address);
            if (destructor == nullptr) {
                RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                              "Destrutor guest de exceção não registrado");
                ctx.rax() = static_cast<uint64_t>(-1ll);
                return;
            }
            CpuContext destructor_ctx{};
            destructor_ctx.rdi() = thrown_object;
            destructor(destructor_ctx, mem);
        }
        if (HeapAllocator::instance().owns(header)) HeapAllocator::instance().free(header);
    }
    ctx.rax() = 0;
}

void scec_out_of_range(CpuContext& ctx, MemorySpace& mem) {
    std::string detail;
    if (ctx.rdi() != 0) {
        try { detail = read_guest_string(mem, ctx.rdi(), 512); }
        catch (const std::exception&) { detail = "mensagem guest inválida"; }
    }
    RuntimeLogger::instance().record_hle_call("std::_Xout_of_range");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "Acesso fora do intervalo guest (_Xout_of_range): " + detail);
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_stoul(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t input = ctx.rdi();
    const uint64_t endptr = ctx.rsi();
    const int base = static_cast<int>(ctx.rdx());
    const std::string text = read_guest_string(mem, input, 1u << 20);
    char* parsed_end = nullptr;
    const unsigned long long value = std::strtoull(text.c_str(), &parsed_end, base);
    const uint64_t consumed = static_cast<uint64_t>(parsed_end - text.c_str());
    if (endptr != 0) {
        const uint64_t final_address = input + consumed;
        mem.write_bytes(endptr, &final_address, sizeof(final_address));
    }
    ctx.rax() = static_cast<uint64_t>(value);
}

void scec_abort(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("abort");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "abort() solicitado pelo código guest; execução guest deve falhar");
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_bad_function_call(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("std::_Xbad_function_call");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "Invocação de std::function vazia no código guest");
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_execute_once(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t once_flag = ctx.rdi();
    const uint64_t callback_address = ctx.rsi();
    const uint64_t argument = ctx.rdx();
    if (once_flag == 0 || callback_address == 0) { ctx.rax() = 0; return; }

    std::shared_ptr<GuestOnceState> state;
    {
        std::lock_guard<std::mutex> lock(g_once_registry_mutex);
        auto& entry = g_once_states[&mem][once_flag];
        if (!entry) entry = std::make_shared<GuestOnceState>();
        state = entry;
    }
    {
        std::unique_lock<std::mutex> lock(state->mutex);
        if (mem.read64(once_flag) == 2) state->complete = true;
        state->cv.wait(lock, [&] { return !state->running; });
        if (state->complete) { ctx.rax() = 1; return; }
        state->running = true;
    }

    const auto callback = SyncManager::instance().find_function(callback_address);
    bool succeeded = false;
    if (callback != nullptr) {
        const uint64_t saved_rsp = ctx.rsp();
        try {
            mem.push64(ctx, 0);
            CpuContext callback_ctx = ctx;
            callback_ctx.rdi() = argument;
            callback(callback_ctx, mem);
            succeeded = callback_ctx.rax() != 0;
            ctx.rsp() = saved_rsp;
        } catch (const std::exception&) {
            ctx.rsp() = saved_rsp;
            succeeded = false;
        }
    }
    {
        std::lock_guard<std::mutex> lock(state->mutex);
        state->running = false;
        if (succeeded) {
            state->complete = true;
            mem.write64(once_flag, 2);
        }
    }
    state->cv.notify_all();
    ctx.rax() = succeeded ? 1 : 0;
}

void scec_strtod(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t input = ctx.rdi();
    const uint64_t endptr = ctx.rsi();
    if (input == 0) {
        if (endptr != 0) mem.write64(endptr, 0);
        ctx.xmm[0].f64[0] = 0.0;
        return;
    }
    const std::string text = read_guest_string(mem, input, 1u << 20);
    char* parsed_end = nullptr;
    const double value = std::strtod(text.c_str(), &parsed_end);
    const uint64_t consumed = static_cast<uint64_t>(parsed_end - text.c_str());
    if (endptr != 0) {
        const uint64_t final_address = input + consumed;
        mem.write_bytes(endptr, &final_address, sizeof(final_address));
    }
    ctx.xmm[0].f64[0] = value;
}

void scec_wcslen(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t input = ctx.rdi();
    uint64_t length = 0;
    if (input != 0) {
        for (; length < (1u << 20); ++length) {
            uint32_t code_unit = 0;
            mem.read_bytes(input + length * sizeof(code_unit), &code_unit, sizeof(code_unit));
            if (code_unit == 0) break;
        }
    }
    ctx.rax() = length;
}

void scec_wcscmp(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t lhs = ctx.rdi();
    const uint64_t rhs = ctx.rsi();
    for (uint64_t i = 0; i < (1u << 20); ++i) {
        int32_t a = 0, b = 0;
        mem.read_bytes(lhs + i * sizeof(a), &a, sizeof(a));
        mem.read_bytes(rhs + i * sizeof(b), &b, sizeof(b));
        if (a != b) { ctx.rax() = static_cast<uint64_t>(a < b ? -1ll : 1ll); return; }
        if (a == 0) { ctx.rax() = 0; return; }
    }
    ctx.rax() = 0;
}

void scec_strspn(CpuContext& ctx, MemorySpace& mem) {
    if (ctx.rdi() == 0 || ctx.rsi() == 0) { ctx.rax() = 0; return; }
    const std::string input = read_guest_string(mem, ctx.rdi(), 1u << 20);
    const std::string accepted = read_guest_string(mem, ctx.rsi(), 1u << 20);
    size_t length = 0;
    while (length < input.size() && accepted.find(input[length]) != std::string::npos) ++length;
    ctx.rax() = length;
}

void scec_strtok(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t input = ctx.rdi();
    const uint64_t delimiters_ptr = ctx.rsi();
    if (delimiters_ptr == 0) { ctx.rax() = 0; return; }
    const std::string delimiters = read_guest_string(mem, delimiters_ptr, 1u << 16);
    std::lock_guard<std::mutex> lock(g_strtok_mutex);
    uint64_t cursor = input;
    if (cursor == 0) {
        const auto it = g_strtok_next.find(&mem);
        if (it != g_strtok_next.end()) cursor = it->second;
    }
    if (cursor == 0) { ctx.rax() = 0; return; }
    auto read_char = [&mem](uint64_t address) {
        uint8_t value = 0;
        mem.read_bytes(address, &value, sizeof(value));
        return value;
    };
    while (true) {
        const uint8_t ch = read_char(cursor);
        if (ch == 0) { g_strtok_next[&mem] = 0; ctx.rax() = 0; return; }
        if (delimiters.find(static_cast<char>(ch)) == std::string::npos) break;
        ++cursor;
    }
    const uint64_t token = cursor;
    while (true) {
        const uint8_t ch = read_char(cursor);
        if (ch == 0) { g_strtok_next[&mem] = 0; break; }
        if (delimiters.find(static_cast<char>(ch)) != std::string::npos) {
            const uint8_t terminator = 0;
            mem.write_bytes(cursor, &terminator, sizeof(terminator));
            g_strtok_next[&mem] = cursor + 1;
            break;
        }
        ++cursor;
    }
    ctx.rax() = token;
}

void scec_getpctype(CpuContext& ctx, MemorySpace& mem) {
    constexpr size_t kTableBytes = 257 * sizeof(uint16_t);
    if (mem.size() < 0x2000) { ctx.rax() = 0; return; }
    std::lock_guard<std::mutex> lock(g_pctype_mutex);
    auto it = g_pctype_tables.find(&mem);
    if (it == g_pctype_tables.end()) {
        const uint64_t table_storage = mem.map_dynamic(kTableBytes, alignof(uint16_t), 3, 0);
        if (table_storage == 0) { ctx.rax() = 0; return; }
        uint16_t table[257]{};
        for (unsigned int c = 0; c < 256; ++c) {
            uint16_t flags = 0;
            const bool upper = c >= 'A' && c <= 'Z';
            const bool lower = c >= 'a' && c <= 'z';
            const bool digit = c >= '0' && c <= '9';
            const bool space = c == ' ' || (c >= '\t' && c <= '\r');
            if (upper) flags |= 0x0001;
            if (lower) flags |= 0x0002;
            if (digit) flags |= 0x0004;
            if (space) flags |= 0x0008;
            if ((c < 0x20) || c == 0x7f) flags |= 0x0020;
            if (c == ' ' || c == '\t') flags |= 0x0040;
            if (digit || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) flags |= 0x0080;
            if (upper || lower) flags |= 0x0100;
            if (c >= 0x21 && c <= 0x7e && !upper && !lower && !digit) flags |= 0x0010;
            table[c + 1] = flags;
        }
        mem.write_bytes(table_storage, table, kTableBytes);
        it = g_pctype_tables.emplace(&mem, table_storage + sizeof(uint16_t)).first;
    }
    ctx.rax() = it->second;
}

void scec_getptolower(CpuContext& ctx, MemorySpace& mem) {
    constexpr size_t kTableBytes = 257 * sizeof(uint16_t);
    if (mem.size() < 0x2000) { ctx.rax() = 0; return; }
    std::lock_guard<std::mutex> lock(g_ptolower_mutex);
    auto it = g_ptolower_tables.find(&mem);
    if (it == g_ptolower_tables.end()) {
        const uint64_t table_storage = mem.map_dynamic(kTableBytes, alignof(uint16_t), 3, 0);
        if (table_storage == 0) { ctx.rax() = 0; return; }
        uint16_t table[257]{};
        table[0] = 0xFFFF;
        for (unsigned int c = 0; c < 256; ++c) {
            table[c + 1] = static_cast<uint16_t>(c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c);
        }
        mem.write_bytes(table_storage, table, kTableBytes);
        it = g_ptolower_tables.emplace(&mem, table_storage + sizeof(uint16_t)).first;
    }
    ctx.rax() = it->second;
}

void scec_getptoupper(CpuContext& ctx, MemorySpace& mem) {
    constexpr size_t kTableBytes = 257 * sizeof(uint16_t);
    if (mem.size() < 0x2000) { ctx.rax() = 0; return; }
    std::lock_guard<std::mutex> lock(g_ptoupper_mutex);
    auto it = g_ptoupper_tables.find(&mem);
    if (it == g_ptoupper_tables.end()) {
        const uint64_t table_storage = mem.map_dynamic(kTableBytes, alignof(uint16_t), 3, 0);
        if (table_storage == 0) { ctx.rax() = 0; return; }
        uint16_t table[257]{};
        table[0] = 0xFFFF;
        for (unsigned int c = 0; c < 256; ++c) {
            table[c + 1] = static_cast<uint16_t>(c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c);
        }
        mem.write_bytes(table_storage, table, kTableBytes);
        it = g_ptoupper_tables.emplace(&mem, table_storage + sizeof(uint16_t)).first;
    }
    ctx.rax() = it->second;
}

void scec_uncaught_exception(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = std::uncaught_exceptions() > 0 ? 1 : 0;
}

void scec_fabs(CpuContext& ctx, MemorySpace& /*mem*/) { ctx.xmm[0].f64[0] = std::fabs(ctx.xmm[0].f64[0]); }
void scec_fabsf(CpuContext& ctx, MemorySpace& /*mem*/) { ctx.xmm[0].f32[0] = std::fabs(ctx.xmm[0].f32[0]); }
void scec_floor(CpuContext& ctx, MemorySpace& /*mem*/) { ctx.xmm[0].f64[0] = std::floor(ctx.xmm[0].f64[0]); }
void scec_floorf(CpuContext& ctx, MemorySpace& /*mem*/) { ctx.xmm[0].f32[0] = std::floor(ctx.xmm[0].f32[0]); }
void scec_ceil(CpuContext& ctx, MemorySpace& /*mem*/) { ctx.xmm[0].f64[0] = std::ceil(ctx.xmm[0].f64[0]); }
void scec_ceilf(CpuContext& ctx, MemorySpace& /*mem*/) { ctx.xmm[0].f32[0] = std::ceil(ctx.xmm[0].f32[0]); }

void scec_modff(CpuContext& ctx, MemorySpace& mem) {
    float integral = 0.0f;
    const float fractional = std::modf(ctx.xmm[0].f32[0], &integral);
    if (ctx.rdi() != 0) mem.write_bytes(ctx.rdi(), &integral, sizeof(integral));
    ctx.xmm[0].f32[0] = fractional;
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

void scec_strcat(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t src = ctx.rsi();
    if (dst == 0 || src == 0) {
        ctx.rax() = 0;
        return;
    }

    size_t dst_len = 0;
    for (; dst_len < 65536; ++dst_len) {
        uint8_t ch = 0;
        mem.read_bytes(dst + dst_len, &ch, 1);
        if (ch == 0) break;
    }
    if (dst_len == 65536) {
        ctx.rax() = 0;
        return;
    }

    size_t src_len = 0;
    for (; src_len < 65536; ++src_len) {
        uint8_t ch = 0;
        mem.read_bytes(src + src_len, &ch, 1);
        if (ch == 0) break;
    }
    if (src_len == 65536) {
        ctx.rax() = 0;
        return;
    }
    for (size_t i = 0; i <= src_len; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(src + i, &ch, 1);
        mem.write_bytes(dst + dst_len + i, &ch, 1);
    }
    ctx.rax() = dst;
}

void scec_strncat(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t src = ctx.rsi();
    const size_t max_chars = std::min<size_t>(static_cast<size_t>(ctx.rdx()), 65536);
    if (dst == 0) { ctx.rax() = 0; return; }
    if (max_chars == 0) { ctx.rax() = dst; return; }
    if (src == 0) { ctx.rax() = 0; return; }

    size_t dst_len = 0;
    for (; dst_len < 65536; ++dst_len) {
        uint8_t ch = 0;
        mem.read_bytes(dst + dst_len, &ch, 1);
        if (ch == 0) break;
    }
    if (dst_len == 65536) { ctx.rax() = 0; return; }

    size_t copied = 0;
    for (; copied < max_chars; ++copied) {
        uint8_t ch = 0;
        mem.read_bytes(src + copied, &ch, 1);
        if (ch == 0) break;
        mem.write_bytes(dst + dst_len + copied, &ch, 1);
    }
    const uint8_t nul = 0;
    mem.write_bytes(dst + dst_len + copied, &nul, 1);
    ctx.rax() = dst;
}

void scec_setenv(CpuContext& ctx, MemorySpace& mem) {
    try {
        const std::string name = read_guest_string(mem, ctx.rdi(), 4096);
        const std::string value = read_guest_string(mem, ctx.rsi(), 1u << 20);
        if (name.empty() || name.find('=') != std::string::npos) {
            ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-1));
            return;
        }
        const int overwrite = ctx.rdx() != 0;
#ifdef _WIN32
        if (!overwrite && std::getenv(name.c_str()) != nullptr) {
            ctx.rax() = 0;
            return;
        }
        const int result = _putenv_s(name.c_str(), value.c_str());
#else
        const int result = ::setenv(name.c_str(), value.c_str(), overwrite);
#endif
        ctx.rax() = result == 0 ? 0 : static_cast<uint64_t>(static_cast<int64_t>(-1));
    } catch (...) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-1));
    }
}

void scec_sincos(CpuContext& ctx, MemorySpace& mem) {
    if (ctx.rdi() == 0 || ctx.rsi() == 0) return;
    const double x = ctx.xmm[0].f64[0];
    const double sine = std::sin(x);
    const double cosine = std::cos(x);
    mem.write_bytes(ctx.rdi(), &sine, sizeof(sine));
    mem.write_bytes(ctx.rsi(), &cosine, sizeof(cosine));
}

void scec_sincosf(CpuContext& ctx, MemorySpace& mem) {
    if (ctx.rdi() == 0 || ctx.rsi() == 0) return;
    const float x = ctx.xmm[0].f32[0];
    const float sine = std::sin(x);
    const float cosine = std::cos(x);
    mem.write_bytes(ctx.rdi(), &sine, sizeof(sine));
    mem.write_bytes(ctx.rsi(), &cosine, sizeof(cosine));
}

void scec_isfinitef(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = std::isfinite(ctx.xmm[0].f32[0]) ? 1 : 0;
}

void scec_udivti3(CpuContext& ctx, MemorySpace& /*mem*/) {
    // SysV AMD64 passes each unsigned __int128 as low/high register pairs.
    const uint64_t dividend_lo = ctx.rdi();
    const uint64_t dividend_hi = ctx.rsi();
    const uint64_t divisor_lo = ctx.rdx();
    const uint64_t divisor_hi = ctx.rcx();
    if (divisor_hi == 0 && divisor_lo == 0) {
        ctx.rax() = UINT64_MAX;
        ctx.rdx() = UINT64_MAX;
        return;
    }

    uint64_t rem_hi = 0;
    uint64_t rem_lo = 0;
    uint64_t quotient_hi = 0;
    uint64_t quotient_lo = 0;
    for (int bit = 127; bit >= 0; --bit) {
        const uint64_t incoming = bit >= 64
            ? ((dividend_hi >> (bit - 64)) & 1ULL)
            : ((dividend_lo >> bit) & 1ULL);
        const bool carry = (rem_hi >> 63) != 0;
        rem_hi = (rem_hi << 1) | (rem_lo >> 63);
        rem_lo = (rem_lo << 1) | incoming;
        const bool at_least_divisor = carry || rem_hi > divisor_hi ||
            (rem_hi == divisor_hi && rem_lo >= divisor_lo);
        if (at_least_divisor) {
            const uint64_t old_lo = rem_lo;
            rem_lo -= divisor_lo;
            rem_hi = rem_hi - divisor_hi - (old_lo < divisor_lo ? 1ULL : 0ULL);
            if (bit >= 64) quotient_hi |= 1ULL << (bit - 64);
            else quotient_lo |= 1ULL << bit;
        }
    }
    ctx.rax() = quotient_lo;
    ctx.rdx() = quotient_hi;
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

void scec_sprintf(CpuContext& ctx, MemorySpace& mem) {
    GuestVarArgs args(ctx, mem, {ctx.rdx(), ctx.rcx(), ctx.regs[8], ctx.regs[9]});
    const std::string result = format_guest_string(mem, read_guest_string(mem, ctx.rsi()), args);
    if (!result.empty()) mem.write_bytes(ctx.rdi(), result.data(), result.size());
    const uint8_t nul = 0;
    mem.write_bytes(ctx.rdi() + result.size(), &nul, 1);
    ctx.rax() = result.size();
}

void scec_snprintf(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const size_t capacity = static_cast<size_t>(ctx.rsi());
    GuestVarArgs args(ctx, mem, {ctx.rcx(), ctx.regs[8], ctx.regs[9]});
    const std::string result = format_guest_string(mem, read_guest_string(mem, ctx.rdx()), args);
    if (capacity > 0) {
        const size_t written = std::min(result.size(), capacity - 1);
        if (written != 0) mem.write_bytes(dst, result.data(), written);
        const uint8_t nul = 0;
        mem.write_bytes(dst + written, &nul, 1);
    }
    ctx.rax() = result.size();
}

void scec_printf(CpuContext& ctx, MemorySpace& mem) {
    GuestVarArgs args(ctx, mem, {ctx.rsi(), ctx.rdx(), ctx.rcx(), ctx.regs[8], ctx.regs[9]});
    const std::string result = format_guest_string(mem, read_guest_string(mem, ctx.rdi()), args);
    if (result.find("shaderBinarySize") != std::string::npos) {
        std::ostringstream message;
        message << "guest shader diagnostic guest_pc=0x" << std::hex << MemorySpace::current_guest_pc()
                << " format=0x" << ctx.rdi() << " path=printf args={0x" << ctx.rsi()
                << ",0x" << ctx.rdx() << ",0x" << ctx.rcx() << ",0x" << ctx.regs[8]
                << ",0x" << ctx.regs[9] << "}";
        if (MemorySpace::current_guest_pc() == 0x219D90ULL) {
            message << " parser_regs={rbx:0x" << ctx.regs[3] << ",rbp:0x" << ctx.regs[5]
                    << ",r12:0x" << ctx.regs[12] << ",r13:0x" << ctx.regs[13]
                    << ",r14:0x" << ctx.regs[14] << ",r15:0x" << ctx.regs[15] << "} parser_stack={";
            for (int32_t offset = -64; offset <= 16; offset += 8) {
                uint64_t value = 0;
                if (offset != -64) message << ",";
                const uint32_t magnitude = static_cast<uint32_t>(offset < 0 ? -offset : offset);
                message << (offset < 0 ? "-0x" : "+0x") << std::hex << magnitude << ":0x";
                mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(offset), &value, sizeof(value));
                message << value;
            }
            message << "}";
            uint64_t caller_rbp = 0;
            mem.read_bytes(ctx.regs[5], &caller_rbp, sizeof(caller_rbp));
            uint64_t loaded_buffer = 0;
            uint32_t loaded_size = 0;
            mem.read_bytes(caller_rbp - 208, &loaded_buffer, sizeof(loaded_buffer));
            mem.read_bytes(caller_rbp - 200, &loaded_size, sizeof(loaded_size));
            message << " caller_frame={rbp:0x" << caller_rbp << ",buffer:0x" << loaded_buffer
                    << ",size:0x" << loaded_size;
            uint64_t caller_input = 0;
            uint64_t caller_owner = 0;
            uint64_t caller_loader_tmp = 0;
            uint64_t loader_singleton = 0;
            mem.read_bytes(caller_rbp - 40, &caller_input, sizeof(caller_input));
            mem.read_bytes(caller_rbp - 400, &caller_owner, sizeof(caller_owner));
            mem.read_bytes(caller_rbp - 96, &caller_loader_tmp, sizeof(caller_loader_tmp));
            mem.read_bytes(0x56BFD8ULL, &loader_singleton, sizeof(loader_singleton));
            message << ",saved_rsi:0x" << caller_input << ",saved_rdi:0x" << caller_owner
                    << ",loader_tmp:0x" << caller_loader_tmp << ",loader_singleton:0x" << loader_singleton
                    << " header=";
            for (uint32_t i = 0; i < 32; ++i) {
                uint8_t byte = 0;
                mem.read_bytes(loaded_buffer + i, &byte, sizeof(byte));
                message << (byte < 16 ? "0" : "") << static_cast<uint32_t>(byte);
            }
            message << " owner_head=";
            for (uint32_t i = 0; i < 32; ++i) {
                uint8_t byte = 0;
                mem.read_bytes(caller_owner + i, &byte, sizeof(byte));
                message << (byte < 16 ? "0" : "") << static_cast<uint32_t>(byte);
            }
            uint64_t owner_child = 0;
            mem.read_bytes(caller_owner + 8, &owner_child, sizeof(owner_child));
            message << " owner_child=0x" << owner_child << " child_head=";
            for (uint32_t i = 0; i < 32; ++i) {
                uint8_t byte = 0;
                mem.read_bytes(owner_child + i, &byte, sizeof(byte));
                message << (byte < 16 ? "0" : "") << static_cast<uint32_t>(byte);
            }
            message << " owner_path=\"" << read_guest_string(mem, owner_child) << "\"";
            uint64_t parser_output = 0;
            mem.read_bytes(ctx.regs[5] - 40, &parser_output, sizeof(parser_output));
            message << " parser_output=0x" << parser_output << " parser_output_head=";
            for (uint32_t i = 0; i < 32; ++i) {
                uint32_t value = 0;
                if (i != 0) message << ",";
                mem.read_bytes(parser_output + i * sizeof(value), &value, sizeof(value));
                message << "0x" << value;
            }
            message << "}";
        }
        RuntimeLogger::instance().log(LogLevel::Trace, "Shader", message.str());
    }
    std::cout << result;
    ctx.rax() = result.size();
}

void scec_vsnprintf(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const size_t capacity = static_cast<size_t>(ctx.rsi());
    const uint64_t format_ptr = ctx.rdx();
    GuestVarArgs args(mem, ctx.rcx());
    const std::string result = format_guest_string(mem, read_guest_string(mem, format_ptr), args);
    if (capacity > 0) {
        const size_t write_size = std::min(result.size(), capacity - 1);
        if (write_size > 0) mem.write_bytes(dst, result.data(), write_size);
        const uint8_t nul = 0;
        mem.write_bytes(dst + write_size, &nul, 1);
    }
    ctx.rax() = result.size();
}

void scec_vsprintf(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t format_ptr = ctx.rsi();
    GuestVarArgs args(mem, ctx.rdx());
    const std::string result = format_guest_string(mem, read_guest_string(mem, format_ptr), args);
    if (!result.empty()) mem.write_bytes(dst, result.data(), result.size());
    const uint8_t nul = 0;
    mem.write_bytes(dst + result.size(), &nul, 1);
    ctx.rax() = result.size();
}

void scec_locksyslock(CpuContext& ctx, MemorySpace& /*mem*/) {
    const uint64_t index = ctx.rdi();
    if (index < g_c_runtime_locks.size()) g_c_runtime_locks[static_cast<size_t>(index)].lock();
    ctx.rax() = 0;
}

void scec_unlocksyslock(CpuContext& ctx, MemorySpace& /*mem*/) {
    const uint64_t index = ctx.rdi();
    if (index < g_c_runtime_locks.size()) g_c_runtime_locks[static_cast<size_t>(index)].unlock();
    ctx.rax() = 0;
}

void scec_atomic_fetch_add4(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t address = ctx.rdi();
    const uint32_t delta = static_cast<uint32_t>(ctx.rsi());
    std::lock_guard<std::mutex> lock(g_atomic_memory_mutex);
    uint32_t old_value = 0;
    mem.read_bytes(address, &old_value, sizeof(old_value));
    const uint32_t new_value = old_value + delta;
    mem.write_bytes(address, &new_value, sizeof(new_value));
    ctx.rax() = old_value;
}

void scec_atomic_fetch_sub4(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t address = ctx.rdi();
    const uint32_t delta = static_cast<uint32_t>(ctx.rsi());
    std::lock_guard<std::mutex> lock(g_atomic_memory_mutex);
    uint32_t old_value = 0;
    mem.read_bytes(address, &old_value, sizeof(old_value));
    const uint32_t new_value = old_value - delta;
    mem.write_bytes(address, &new_value, sizeof(new_value));
    ctx.rax() = old_value;
}

void scec_atomic_load4(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t address = ctx.rdi();
    std::lock_guard<std::mutex> lock(g_atomic_memory_mutex);
    uint32_t value = 0;
    mem.read_bytes(address, &value, sizeof(value));
    ctx.rax() = value;
}

void scec_atomic_store4(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t address = ctx.rdi();
    const uint32_t value = static_cast<uint32_t>(ctx.rsi());
    std::lock_guard<std::mutex> lock(g_atomic_memory_mutex);
    mem.write_bytes(address, &value, sizeof(value));
    ctx.rax() = 0;
}

void scec_atomic_exchange4(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t address = ctx.rdi();
    const uint32_t value = static_cast<uint32_t>(ctx.rsi());
    std::lock_guard<std::mutex> lock(g_atomic_memory_mutex);
    uint32_t old_value = 0;
    mem.read_bytes(address, &old_value, sizeof(old_value));
    mem.write_bytes(address, &value, sizeof(value));
    ctx.rax() = old_value;
}

void scec_atomic_compare_exchange4(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t address = ctx.rdi();
    const uint64_t expected_address = ctx.rsi();
    const uint32_t desired = static_cast<uint32_t>(ctx.rdx());
    std::lock_guard<std::mutex> lock(g_atomic_memory_mutex);
    uint32_t actual = 0, expected = 0;
    mem.read_bytes(address, &actual, sizeof(actual));
    mem.read_bytes(expected_address, &expected, sizeof(expected));
    const bool exchanged = actual == expected;
    if (exchanged) mem.write_bytes(address, &desired, sizeof(desired));
    else mem.write_bytes(expected_address, &actual, sizeof(actual));
    ctx.rax() = exchanged ? 1 : 0;
}

void scec_strncpy(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t dst = ctx.rdi();
    const uint64_t src = ctx.rsi();
    const size_t count = static_cast<size_t>(ctx.rdx());
    bool terminated = false;
    for (size_t i = 0; i < count; ++i) {
        uint8_t ch = 0;
        if (!terminated) mem.read_bytes(src + i, &ch, 1);
        if (ch == 0) terminated = true;
        mem.write_bytes(dst + i, &ch, 1);
    }
    ctx.rax() = dst;
}

void scec_strnlen(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t src = ctx.rdi();
    const size_t limit = static_cast<size_t>(ctx.rsi());
    size_t length = 0;
    for (; length < limit; ++length) {
        uint8_t ch = 0;
        mem.read_bytes(src + length, &ch, 1);
        if (ch == 0) break;
    }
    ctx.rax() = length;
}

void scec_strchr(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t src = ctx.rdi();
    const uint8_t target = static_cast<uint8_t>(ctx.rsi());
    uint64_t result = 0;
    for (size_t i = 0; i < (1u << 20); ++i) {
        uint8_t ch = 0;
        mem.read_bytes(src + i, &ch, 1);
        if (ch == target) { result = src + i; break; }
        if (ch == 0) break;
    }
    ctx.rax() = result;
}

void scec_strrchr(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t src = ctx.rdi();
    const uint8_t target = static_cast<uint8_t>(ctx.rsi());
    uint64_t result = 0;
    for (size_t i = 0; i < (1u << 20); ++i) {
        uint8_t ch = 0;
        mem.read_bytes(src + i, &ch, 1);
        if (ch == target) result = src + i;
        if (ch == 0) break;
    }
    ctx.rax() = result;
}

void scec_memchr(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t src = ctx.rdi();
    const uint8_t target = static_cast<uint8_t>(ctx.rsi());
    const size_t count = static_cast<size_t>(ctx.rdx());
    uint64_t result = 0;
    for (size_t i = 0; i < count; ++i) {
        uint8_t ch = 0;
        mem.read_bytes(src + i, &ch, 1);
        if (ch == target) { result = src + i; break; }
    }
    ctx.rax() = result;
}

void scec_strstr(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t haystack = ctx.rdi();
    const uint64_t needle = ctx.rsi();
    auto read_char = [&mem](uint64_t address) {
        uint8_t ch = 0;
        mem.read_bytes(address, &ch, 1);
        return ch;
    };
    if (read_char(needle) == 0) {
        ctx.rax() = haystack;
        return;
    }
    uint64_t result = 0;
    for (size_t i = 0; i < (1u << 20); ++i) {
        const uint8_t first = read_char(haystack + i);
        if (first == 0) break;
        if (first != read_char(needle)) continue;
        size_t j = 1;
        while (j < (1u << 20)) {
            const uint8_t ch = read_char(needle + j);
            if (ch == 0) { result = haystack + i; break; }
            if (read_char(haystack + i + j) != ch) break;
            ++j;
        }
        if (result != 0) break;
    }
    ctx.rax() = result;
}

void scec_bcmp(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t lhs = ctx.rdi();
    const uint64_t rhs = ctx.rsi();
    const size_t count = static_cast<size_t>(ctx.rdx());
    uint64_t result = 0;
    for (size_t i = 0; i < count; ++i) {
        uint8_t a = 0, b = 0;
        mem.read_bytes(lhs + i, &a, 1);
        mem.read_bytes(rhs + i, &b, 1);
        if (a != b) { result = 1; break; }
    }
    ctx.rax() = result;
}

void scec_strtol(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t input = ctx.rdi();
    const uint64_t endptr = ctx.rsi();
    int base = static_cast<int>(ctx.rdx());
    size_t pos = 0;
    auto at = [&mem, input](size_t offset) {
        uint8_t ch = 0;
        mem.read_bytes(input + offset, &ch, 1);
        return ch;
    };
    while (pos < (1u << 20) && std::isspace(at(pos))) ++pos;
    bool negative = false;
    if (at(pos) == '+' || at(pos) == '-') { negative = at(pos) == '-'; ++pos; }
    if ((base == 0 || base == 16) && at(pos) == '0' && (at(pos + 1) == 'x' || at(pos + 1) == 'X')) {
        pos += 2;
        if (base == 0) base = 16;
    } else if (base == 0) {
        base = at(pos) == '0' ? 8 : 10;
    }
    const size_t digits_start = pos;
    uint64_t value = 0;
    const uint64_t limit = negative
        ? static_cast<uint64_t>(std::numeric_limits<int64_t>::max()) + 1ull
        : static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
    while (pos < (1u << 20)) {
        const uint8_t ch = at(pos);
        int digit = ch >= '0' && ch <= '9' ? ch - '0'
                  : ch >= 'a' && ch <= 'z' ? ch - 'a' + 10
                  : ch >= 'A' && ch <= 'Z' ? ch - 'A' + 10 : -1;
        if (digit < 0 || digit >= base || base < 2 || base > 36) break;
        if (value > (limit - static_cast<uint64_t>(digit)) / static_cast<uint64_t>(base)) value = limit;
        else value = value * static_cast<uint64_t>(base) + static_cast<uint64_t>(digit);
        ++pos;
    }
    if (pos == digits_start) pos = 0;
    else if (negative) value = uint64_t{0} - value;
    if (endptr != 0) {
        const uint64_t final_address = input + pos;
        mem.write_bytes(endptr, &final_address, sizeof(final_address));
    }
    ctx.rax() = value;
}

void scec_strtoull(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t input = ctx.rdi();
    const uint64_t endptr = ctx.rsi();
    const int base = static_cast<int>(ctx.rdx());
    const std::string text = read_guest_string(mem, input, 1u << 20);
    char* parsed_end = nullptr;
    const unsigned long long value = std::strtoull(text.c_str(), &parsed_end, base);
    if (endptr != 0) {
        const uint64_t final_address = input + static_cast<uint64_t>(parsed_end - text.c_str());
        mem.write_bytes(endptr, &final_address, sizeof(final_address));
    }
    ctx.rax() = static_cast<uint64_t>(value);
}

void scec_locale_facet_register(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t facet = ctx.rdi();
    {
        std::lock_guard<std::mutex> lock(g_locale_facets_mutex);
        g_locale_facets[&mem].insert(facet);
    }
    RuntimeLogger::instance().record_hle_call("std::locale::facet::_Register");
}

void scec_locale_get_global(CpuContext& ctx, MemorySpace& mem) {
    std::lock_guard<std::mutex> lock(g_locale_facets_mutex);
    ctx.rax() = g_global_locales[&mem];
}

void scec_locale_set_global(CpuContext& ctx, MemorySpace& mem) {
    std::lock_guard<std::mutex> lock(g_locale_facets_mutex);
    g_global_locales[&mem] = ctx.rdi();
}

void scec_qsort(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t base = ctx.rdi();
    const size_t count = static_cast<size_t>(ctx.rsi());
    const size_t element_size = static_cast<size_t>(ctx.rdx());
    const uint64_t comparator_address = ctx.rcx();
    if (count < 2 || element_size == 0) return;
    const auto comparator = SyncManager::instance().find_function(comparator_address);
    if (comparator == nullptr || count > (1u << 20) || element_size > (1u << 20) ||
        count > std::numeric_limits<size_t>::max() / element_size) {
        ctx.rax() = 0;
        return;
    }
    std::vector<size_t> order(count);
    for (size_t i = 0; i < count; ++i) order[i] = i;
    auto compare_guest = [&](size_t lhs, size_t rhs) {
        CpuContext callback_ctx{};
        callback_ctx.rdi() = base + lhs * element_size;
        callback_ctx.rsi() = base + rhs * element_size;
        comparator(callback_ctx, mem);
        return static_cast<int64_t>(callback_ctx.rax());
    };
    std::sort(order.begin(), order.end(), [&](size_t lhs, size_t rhs) {
        return compare_guest(lhs, rhs) < 0;
    });
    std::vector<uint8_t> sorted(count * element_size);
    for (size_t i = 0; i < count; ++i) {
        mem.read_bytes(base + order[i] * element_size, sorted.data() + i * element_size, element_size);
    }
    mem.write_bytes(base, sorted.data(), sorted.size());
}

void scec_isnan(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = std::isnan(ctx.xmm[0].f64[0]) ? 1 : 0;
}

void scec_isnanf(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = std::isnan(ctx.xmm[0].f32[0]) ? 1 : 0;
}

void scec_isinf(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = std::isinf(ctx.xmm[0].f64[0]) ? 1 : 0;
}

void scec_isinff(CpuContext& ctx, MemorySpace& /*mem*/) {
    ctx.rax() = std::isinf(ctx.xmm[0].f32[0]) ? 1 : 0;
}

namespace {
template <typename Fn>
void unary_math_f64(CpuContext& ctx, Fn fn) { ctx.xmm[0].f64[0] = fn(ctx.xmm[0].f64[0]); }
template <typename Fn>
void unary_math_f32(CpuContext& ctx, Fn fn) { ctx.xmm[0].f32[0] = fn(ctx.xmm[0].f32[0]); }
template <typename Fn>
void binary_math_f64(CpuContext& ctx, Fn fn) { ctx.xmm[0].f64[0] = fn(ctx.xmm[0].f64[0], ctx.xmm[1].f64[0]); }
template <typename Fn>
void binary_math_f32(CpuContext& ctx, Fn fn) { ctx.xmm[0].f32[0] = fn(ctx.xmm[0].f32[0], ctx.xmm[1].f32[0]); }
}

void scec_acos(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::acos(x); }); }
void scec_acosf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::acos(x); }); }
void scec_asin(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::asin(x); }); }
void scec_asinf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::asin(x); }); }
void scec_atan(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::atan(x); }); }
void scec_atanf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::atan(x); }); }
void scec_cos(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::cos(x); }); }
void scec_cosf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::cos(x); }); }
void scec_exp(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::exp(x); }); }
void scec_expf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::exp(x); }); }
void scec_fmod(CpuContext& c, MemorySpace&) { binary_math_f64(c, [](double x, double y) { return std::fmod(x, y); }); }
void scec_fmodf(CpuContext& c, MemorySpace&) { binary_math_f32(c, [](float x, float y) { return std::fmod(x, y); }); }
void scec_log(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::log(x); }); }
void scec_logf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::log(x); }); }
void scec_pow(CpuContext& c, MemorySpace&) { binary_math_f64(c, [](double x, double y) { return std::pow(x, y); }); }
void scec_powf(CpuContext& c, MemorySpace&) { binary_math_f32(c, [](float x, float y) { return std::pow(x, y); }); }
void scec_sin(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::sin(x); }); }
void scec_sinf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::sin(x); }); }
void scec_tan(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::tan(x); }); }
void scec_tanf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::tan(x); }); }
void scec_exp2(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::exp2(x); }); }
void scec_exp2f(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::exp2(x); }); }
void scec_ldexp(CpuContext& c, MemorySpace&) { c.xmm[0].f64[0] = std::ldexp(c.xmm[0].f64[0], static_cast<int>(c.rdi())); }
void scec_ldexpf(CpuContext& c, MemorySpace&) { c.xmm[0].f32[0] = std::ldexp(c.xmm[0].f32[0], static_cast<int>(c.rdi())); }
void scec_log10(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::log10(x); }); }
void scec_log10f(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::log10(x); }); }
void scec_log2(CpuContext& c, MemorySpace&) { unary_math_f64(c, [](double x) { return std::log2(x); }); }
void scec_log2f(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::log2(x); }); }
void scec_nearbyintf(CpuContext& c, MemorySpace&) { unary_math_f32(c, [](float x) { return std::nearbyint(x); }); }

namespace {
constexpr uint64_t kIostreamDtor0Address = 0xFFFFFFFFFFFFF100ULL;
constexpr uint64_t kIostreamDtor1Address = 0xFFFFFFFFFFFFF108ULL;
constexpr uint64_t kIostreamNameAddress = 0xFFFFFFFFFFFFF110ULL;
constexpr uint64_t kIostreamMessageAddress = 0xFFFFFFFFFFFFF118ULL;
constexpr uint64_t kIostreamDefaultConditionAddress = 0xFFFFFFFFFFFFF120ULL;
constexpr uint64_t kIostreamEquivalentErrorAddress = 0xFFFFFFFFFFFFF128ULL;
constexpr uint64_t kIostreamEquivalentConditionAddress = 0xFFFFFFFFFFFFF130ULL;

std::shared_ptr<IostreamCategoryState> iostream_state(const MemorySpace& mem) {
    std::lock_guard<std::mutex> lock(g_iostream_category_mutex);
    const auto it = g_iostream_categories.find(&mem);
    return it == g_iostream_categories.end() ? nullptr : it->second;
}

void iostream_category_dtor(CpuContext&, MemorySpace&) {}

void iostream_category_name(CpuContext& ctx, MemorySpace& mem) {
    const auto state = iostream_state(mem);
    ctx.rax() = state ? state->name : 0;
}

void iostream_category_message(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t out = ctx.rdi();
    if (out == 0) return;
    const char* raw = std::strerror(static_cast<int>(ctx.rdx()));
    const std::string value = raw ? raw : "iostream error";
    std::array<uint8_t, 40> object{};
    try {
        if (value.size() <= 15) {
            std::memcpy(object.data(), value.data(), value.size());
            const uint64_t size = value.size();
            const uint64_t capacity = 15;
            std::memcpy(object.data() + 24, &size, sizeof(size));
            std::memcpy(object.data() + 32, &capacity, sizeof(capacity));
            mem.write_bytes(out, object.data(), object.size());
        } else {
            const uint64_t buffer = HeapAllocator::instance().alloc(mem, value.size() + 1, 16);
            if (buffer == 0) return;
            mem.write_bytes(buffer, value.c_str(), value.size() + 1);
            const uint64_t size = value.size();
            const uint64_t capacity = value.size();
            std::memcpy(object.data(), &buffer, sizeof(buffer));
            std::memcpy(object.data() + 24, &size, sizeof(size));
            std::memcpy(object.data() + 32, &capacity, sizeof(capacity));
            mem.write_bytes(out, object.data(), object.size());
        }
    } catch (...) {
        ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(-1));
        return;
    }
    ctx.rax() = out;
}

void iostream_category_default_condition(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t out = ctx.rdi();
    if (out == 0) return;
    const auto state = iostream_state(mem);
    const int32_t value = static_cast<int32_t>(ctx.rdx());
    const uint64_t category = state ? state->object : 0;
    try {
        mem.write_bytes(out, &value, sizeof(value));
        mem.write64(out + 8, category);
        ctx.rax() = out;
    } catch (...) {
        ctx.rax() = 0;
    }
}

void iostream_category_equivalent(CpuContext& ctx, MemorySpace&) { ctx.rax() = 0; }
}

void scec_iostream_category(CpuContext& ctx, MemorySpace& mem) {
    std::shared_ptr<IostreamCategoryState> state;
    {
        std::lock_guard<std::mutex> lock(g_iostream_category_mutex);
        auto& entry = g_iostream_categories[&mem];
        if (!entry) {
            entry = std::make_shared<IostreamCategoryState>();
            entry->object = HeapAllocator::instance().calloc(mem, 1, sizeof(uint64_t));
            entry->vtable = HeapAllocator::instance().calloc(mem, 9, sizeof(uint64_t));
            entry->name = HeapAllocator::instance().calloc(mem, 9, 1);
            if (entry->object == 0 || entry->vtable == 0 || entry->name == 0) {
                g_iostream_categories.erase(&mem);
                ctx.rax() = 0;
                return;
            }
            mem.write_bytes(entry->name, "iostream", 9);
            mem.write64(entry->object, entry->vtable);
            mem.write64(entry->vtable + 16, kIostreamDtor0Address);
            mem.write64(entry->vtable + 24, kIostreamDtor1Address);
            mem.write64(entry->vtable + 32, kIostreamNameAddress);
            mem.write64(entry->vtable + 40, kIostreamMessageAddress);
            mem.write64(entry->vtable + 48, kIostreamDefaultConditionAddress);
            mem.write64(entry->vtable + 56, kIostreamEquivalentErrorAddress);
            mem.write64(entry->vtable + 64, kIostreamEquivalentConditionAddress);
            SyncManager::instance().register_function(kIostreamDtor0Address, &iostream_category_dtor);
            SyncManager::instance().register_function(kIostreamDtor1Address, &iostream_category_dtor);
            SyncManager::instance().register_function(kIostreamNameAddress, &iostream_category_name);
            SyncManager::instance().register_function(kIostreamMessageAddress, &iostream_category_message);
            SyncManager::instance().register_function(kIostreamDefaultConditionAddress, &iostream_category_default_condition);
            SyncManager::instance().register_function(kIostreamEquivalentErrorAddress, &iostream_category_equivalent);
            SyncManager::instance().register_function(kIostreamEquivalentConditionAddress, &iostream_category_equivalent);
        }
        state = entry;
    }
    ctx.rax() = state->object;
}

void scec_qsort_s(CpuContext& ctx, MemorySpace& mem) {
    const uint64_t base = ctx.rdi();
    const size_t count = static_cast<size_t>(ctx.rsi());
    const size_t element_size = static_cast<size_t>(ctx.rdx());
    const uint64_t comparator_address = ctx.rcx();
    const uint64_t comparator_context = ctx.regs[8];
    if (count < 2 || element_size == 0) return;
    const auto comparator = SyncManager::instance().find_function(comparator_address);
    if (comparator == nullptr || count > (1u << 20) || element_size > (1u << 20) ||
        count > std::numeric_limits<size_t>::max() / element_size) {
        ctx.rax() = 0;
        return;
    }
    std::vector<size_t> order(count);
    for (size_t i = 0; i < count; ++i) order[i] = i;
    auto compare_guest = [&](size_t lhs, size_t rhs) {
        CpuContext callback_ctx{};
        callback_ctx.rdi() = comparator_context;
        callback_ctx.rsi() = base + lhs * element_size;
        callback_ctx.rdx() = base + rhs * element_size;
        comparator(callback_ctx, mem);
        return static_cast<int64_t>(callback_ctx.rax());
    };
    std::sort(order.begin(), order.end(), [&](size_t lhs, size_t rhs) {
        return compare_guest(lhs, rhs) < 0;
    });
    std::vector<uint8_t> sorted(count * element_size);
    for (size_t i = 0; i < count; ++i) {
        mem.read_bytes(base + order[i] * element_size, sorted.data() + i * element_size, element_size);
    }
    mem.write_bytes(base, sorted.data(), sorted.size());
}

void libc_exit(CpuContext& ctx, MemorySpace& mem) {
    const int code = static_cast<int32_t>(ctx.rdi());
    scec_catch_return_from_main(ctx, mem);
    throw GuestProcessExit{code};
}

void libc_init_env(CpuContext& /*ctx*/, MemorySpace& /*mem*/) {
    // Startup already supplies the guest argument and environment vectors.
}

void libc_atexit(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = static_cast<uint64_t>(-1LL); return; }
    std::lock_guard<std::mutex> lock(g_exit_mutex);
    g_exit_handlers[&mem].push_back({ctx.rdi(), 0, 0});
    ctx.rax() = 0;
}

void libc_cxa_atexit(CpuContext& ctx, MemorySpace& mem) {
    if (!ctx.rdi()) { ctx.rax() = static_cast<uint64_t>(-1LL); return; }
    std::lock_guard<std::mutex> lock(g_exit_mutex);
    g_exit_handlers[&mem].push_back({ctx.rdi(), ctx.rsi(), ctx.rdx()});
    ctx.rax() = 0;
}

void scec_catch_return_from_main(CpuContext& ctx, MemorySpace& mem) {
    for (;;) {
        GuestExitHandler handler{};
        {
            std::lock_guard<std::mutex> lock(g_exit_mutex);
            auto it = g_exit_handlers.find(&mem);
            if (it == g_exit_handlers.end() || it->second.empty()) return;
            handler = it->second.back();
            it->second.pop_back();
            if (it->second.empty()) g_exit_handlers.erase(it);
        }
        const auto callback = SyncManager::instance().find_function(handler.callback);
        if (!callback) {
            std::ostringstream message;
            message << "Callback guest não registrado: 0x" << std::hex << handler.callback;
            RuntimeLogger::instance().log(LogLevel::Warn, "LibcExit", message.str());
            continue;
        }
        CpuContext callback_ctx = ctx;
        callback_ctx.rdi() = handler.argument;
        mem.push64(callback_ctx, 0);
        callback(callback_ctx, mem);
    }
}

void scec_exception_raise(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("std::exception::_Raise");
    RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                  "std::exception::_Raise solicitou propagação de exceção guest, não suportada");
    ctx.rax() = static_cast<uint64_t>(-1ll);
}

void scec_ios_base_init(CpuContext& ctx, MemorySpace& /*mem*/) {
    RuntimeLogger::instance().record_hle_call("std::ios_base::Init::Init");
    // The guest constructor only establishes the process-wide iostream lifetime;
    // the host runtime owns its streams, so preserve the guest `this` return value.
    ctx.rax() = ctx.rdi();
}

void scec_ios_base_failure_destructor(CpuContext& ctx, MemorySpace& mem) {
    constexpr uint64_t kStringDataOffset = 0x10;
    constexpr uint64_t kStringSizeOffset = 0x20;
    constexpr uint64_t kStringCapacityOffset = 0x28;
    constexpr uint64_t kSmallStringCapacity = 0x0f;
    constexpr uint64_t kLargeStringCapacity = 0x0fff;

    const uint64_t object = ctx.rdi();
    uint64_t data = mem.read64(object + kStringDataOffset);
    const uint64_t capacity = mem.read64(object + kStringCapacityOffset);
    auto& heap = HeapAllocator::instance();

    if (capacity > kSmallStringCapacity && data != 0) {
        uint64_t allocation = data;
        if (capacity >= kLargeStringCapacity) {
            if (data < mem.base() + sizeof(uint64_t)) {
                RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                              "std::ios_base::failure contém ponteiro de string inválido");
                return;
            }
            const uint64_t aligned_allocation = mem.read64(data - sizeof(uint64_t));
            if (heap.owns(aligned_allocation)) allocation = aligned_allocation;
        }
        if (!heap.owns(allocation)) {
            RuntimeLogger::instance().log(LogLevel::Error, "CxxRuntime",
                                          "std::ios_base::failure usa string fora do HeapAllocator guest");
            return;
        }
        heap.free(allocation);
    }

    const uint8_t empty = 0;
    mem.write_bytes(object + kStringDataOffset, &empty, sizeof(empty));
    mem.write64(object + kStringSizeOffset, 0);
    mem.write64(object + kStringCapacityOffset, kSmallStringCapacity);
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
