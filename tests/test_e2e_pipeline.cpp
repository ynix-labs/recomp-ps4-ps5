#include "emitter/cpp_emitter.hpp"
#include "lifter/x86_lifter.hpp"
#include "loader/binary_loader.hpp"
#include "loader/elf64.hpp"
#include "loader/nid_resolver.hpp"
#include "loader/zlib_inflate.hpp"
#include "vfs/pak_archive.hpp"
#include "vfs/pak_crypto.hpp"
#include "vfs/pak_writer.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

std::string hex_literal(uint64_t value) {
    std::ostringstream out;
    out << "0x" << std::hex << std::uppercase << value << "ULL";
    return out.str();
}

std::vector<uint8_t> build_e2e_ps4_elf() {
    // 0x00400000: call 0x00400020; add eax, 2; ret; (pad nop até 0x20)
    // 0x00400020: push rbp; mov rbp, rsp; lea rdi, [rsp-0x20]; mov ecx, 8; mov eax, 5; rep stosb; mov eax, 40; pop rbp; ret
    std::vector<uint8_t> code = {
        0xE8, 0x1B, 0x00, 0x00, 0x00, // call 0x00400020
        0x83, 0xC0, 0x02,             // add eax, 2
        0xC3                          // ret
    };
    code.resize(0x20, 0x90);
    const std::vector<uint8_t> helper = {
        0x55,                         // push rbp
        0x48, 0x89, 0xE5,             // mov rbp, rsp
        0x48, 0x8D, 0x7C, 0x24, 0xE0, // lea rdi, [rsp - 0x20]
        0xB9, 0x08, 0x00, 0x00, 0x00, // mov ecx, 8
        0xB8, 0x05, 0x00, 0x00, 0x00, // mov eax, 5
        0xF3, 0xAA,                   // rep stosb
        0xB8, 0x28, 0x00, 0x00, 0x00, // mov eax, 40
        0x5D,                         // pop rbp
        0xC3                          // ret
    };
    code.insert(code.end(), helper.begin(), helper.end());

    const uint64_t code_offset = sizeof(ps4::loader::Elf64_Ehdr) + sizeof(ps4::loader::Elf64_Phdr);
    const uint64_t entry_vaddr = 0x1000;

    ps4::loader::Elf64_Ehdr ehdr{};
    ehdr.e_ident[0] = 0x7F; ehdr.e_ident[1] = 'E'; ehdr.e_ident[2] = 'L'; ehdr.e_ident[3] = 'F';
    ehdr.e_ident[4] = ps4::loader::ELFCLASS64; ehdr.e_ident[5] = 1; ehdr.e_ident[6] = 1;
    ehdr.e_type = ps4::loader::ET_SCE_EXEC;
    ehdr.e_machine = ps4::loader::EM_X86_64;
    ehdr.e_version = 1;
    ehdr.e_entry = entry_vaddr;
    ehdr.e_phoff = sizeof(ps4::loader::Elf64_Ehdr);
    ehdr.e_ehsize = sizeof(ps4::loader::Elf64_Ehdr);
    ehdr.e_phentsize = sizeof(ps4::loader::Elf64_Phdr);
    ehdr.e_phnum = 1;

    ps4::loader::Elf64_Phdr phdr{};
    phdr.p_type = ps4::loader::PT_LOAD;
    phdr.p_flags = ps4::loader::PF_R | ps4::loader::PF_X;
    phdr.p_offset = code_offset;
    phdr.p_vaddr = 0;
    phdr.p_paddr = 0;
    phdr.p_filesz = entry_vaddr + code.size();
    phdr.p_memsz = phdr.p_filesz + 0x1000;
    phdr.p_align = 0x1000;

    std::vector<uint8_t> image(code_offset + phdr.p_filesz, 0);
    std::memcpy(image.data(), &ehdr, sizeof(ehdr));
    std::memcpy(image.data() + sizeof(ehdr), &phdr, sizeof(phdr));
    std::memcpy(image.data() + code_offset + entry_vaddr, code.data(), code.size());
    return image;
}

ps4::vfs::Key256 derive_exe_key(const std::string& project_name) {
    static constexpr uint8_t kMask[32] = {
        0xA3,0x19,0x7E,0x44,0x91,0xC2,0x0F,0x58,0x3B,0xE6,0x27,0x8D,0x12,0x6A,0xF4,0x99,
        0x51,0x8C,0x3E,0xD5,0x70,0x2B,0xA8,0x61,0x9E,0x04,0x4D,0xB7,0xC9,0x32,0x85,0x1F
    };
    const auto derived = ps4::vfs::derive_key(project_name);
    ps4::vfs::Key256 key{};
    for (size_t i = 0; i < 32; ++i) key[i] = derived[i] ^ kMask[i];
    return key;
}

} // namespace

int main() {
#ifdef _WIN32
    _putenv_s("YNIX_PAUSE_ON_EXIT", "0");
#else
    setenv("YNIX_PAUSE_ON_EXIT", "0", 1);
#endif
    {
        std::vector<uint8_t> pfsc(0x68, 0);
        const auto put32 = [&](size_t off, uint32_t value) {
            for (size_t i = 0; i < 4; ++i) pfsc[off + i] = static_cast<uint8_t>(value >> (i * 8));
        };
        const auto put64 = [&](size_t off, uint64_t value) {
            for (size_t i = 0; i < 8; ++i) pfsc[off + i] = static_cast<uint8_t>(value >> (i * 8));
        };
        std::memcpy(pfsc.data(), "PFSC", 4);
        put32(0x0C, 4);
        put64(0x10, 4);
        put64(0x18, 0x40);
        put64(0x28, 8);
        put64(0x40, 0x60);
        put64(0x48, 0x64);
        put64(0x50, 0x68);
        std::memcpy(pfsc.data() + 0x60, "ABCDEFGH", 8);
        const auto unpacked = ps4::loader::ZlibInflate::decompress_pfsc(pfsc.data(), pfsc.size());
        assert(std::string(unpacked.begin(), unpacked.end()) == "ABCDEFGH");
    }

    const fs::path tmp_dir = fs::temp_directory_path() / "ps4_e2e_pipeline_test";
    fs::remove_all(tmp_dir);
    fs::create_directories(tmp_dir);

    const std::string app_name = "E2ENativeGame";
    const auto bin = ps4::loader::BinaryLoader::load_from_bytes(build_e2e_ps4_elf(), "e2e.elf");
    const ps4::loader::NidResolver resolver;
    const auto cov = ps4::lifter::X86Lifter::analyze_coverage(bin, resolver);
    assert(cov.function_count == 2);
    assert(cov.unknown_insns == 0);
    assert(cov.decoded_insns >= 12);
    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);

    // 1. Emit standalone C++20 project
    ps4::emitter::EmitOptions opts;
    opts.project_name = app_name;
    opts.recomp_root = PS4RECOMP_SOURCE_DIR;
    ps4::emitter::CppEmitter::emit_project(bin, functions, resolver, tmp_dir.string(), opts);
    {
        auto plt_bin = bin;
        auto& segment = plt_bin.segments.at(0);
        segment.data.resize(0x1040, 0);
        const uint8_t thunk[] = {0xFF, 0x25, 0x0A, 0, 0, 0};
        std::memcpy(segment.data.data() + 0x1020, thunk, sizeof(thunk));
        plt_bin.relocations.push_back({0x1030, ps4::loader::R_X86_64_JUMP_SLOT, 0, 0, "3GPpjQdAMTw#j#j"});
        const uint8_t call[] = {0xE8, 0x1B, 0, 0, 0, 0xC3};
        const auto caller = ps4::lifter::X86Lifter::lift_function("test_plt", call, sizeof(call), 0x1000);
        const auto fixture = tmp_dir / "plt_fixture";
        ps4::emitter::CppEmitter::emit_project(plt_bin, {caller}, resolver, fixture.string(), opts);
        std::ifstream generated(fixture / "recompiled_main.cpp");
        const std::string source((std::istreambuf_iterator<char>(generated)), std::istreambuf_iterator<char>());
        assert(source.find("ps4::runtime::orbis::scec_cxa_guard_acquire(ctx, mem)") != std::string::npos);
    }
    {
        std::ifstream generated(tmp_dir / "recompiled_main.cpp");
        const std::string source((std::istreambuf_iterator<char>(generated)), std::istreambuf_iterator<char>());
        assert(source.find("mem.write64(args, 1)") != std::string::npos);
        assert(source.find("mem.write64(args + 8, name)") != std::string::npos);
        assert(source.find("mem.write64(args + 16, 0)") != std::string::npos);
        assert(source.find("ctx.rdi() = args") != std::string::npos);
        assert(source.find("mem.map_dynamic(0x1000ULL, 0x1000ULL, 3, 0)") != std::string::npos);
        assert(source.find("ctx.fs_base = tls_allocation + 0x800ULL") != std::string::npos);
        assert(source.find("mem.write64(ctx.fs_base, ctx.fs_base)") != std::string::npos);
        uint64_t image_end = 0x400000;
        for (const auto& segment : bin.segments) image_end = std::max(image_end, segment.vaddr + segment.memsz);
        constexpr uint64_t runtime_reserve = 32 * 1024 * 1024;
        constexpr uint64_t runtime_stack_headroom = 64 * 1024;
        constexpr uint64_t runtime_heap_offset = 16 * 1024 * 1024;
        const uint64_t heap_begin = (image_end + runtime_heap_offset + 0x3fff) & ~0x3fffULL;
        const uint64_t heap_end = heap_begin + 8 * 1024 * 1024;
        const uint64_t map_end = image_end + runtime_reserve - 0x100000;
        assert(source.find("MemorySpace mem(" + std::to_string(image_end + runtime_reserve) + "ULL, 0)") != std::string::npos);
        assert(source.find("ctx.rsp() = " + std::to_string(image_end + runtime_reserve - runtime_stack_headroom) + "ULL") != std::string::npos);
        assert(image_end + runtime_reserve - runtime_stack_headroom + 0xC255 < image_end + runtime_reserve);
        assert(source.find("HeapAllocator::instance().configure(" + hex_literal(heap_begin) + ", " + hex_literal(heap_end) + ")") != std::string::npos);
        assert(source.find("mem.configure_dynamic_range(" + hex_literal(heap_end) + ", " + hex_literal(map_end) + ")") != std::string::npos);
    }
    {
        auto startup_bin = bin;
        startup_bin.startup_functions.push_back(0x1020);
        const auto fixture = tmp_dir / "startup_tls_fixture";
        ps4::emitter::CppEmitter::emit_project(startup_bin, functions, resolver, fixture.string(), opts);
        std::ifstream generated(fixture / "recompiled_main.cpp");
        const std::string source((std::istreambuf_iterator<char>(generated)), std::istreambuf_iterator<char>());
        assert(source.find("ctx.fs_base = entry_ctx.fs_base") != std::string::npos);
    }

    // 2. Pack encrypted data.pak alongside emitted project
    const auto key = derive_exe_key(app_name);
    const std::vector<uint8_t> asset_bytes = {'H', 'e', 'l', 'l', 'o', 'P', 'S', '4'};
    ps4::vfs::PakWriter::pack_entries(
        {{"/app0/hello.txt", asset_bytes}},
        (tmp_dir / "data.pak").string(),
        key);

    // 3. Configure & build native .exe
    const fs::path build_dir = tmp_dir / "build";
    const std::string cfg_cmd = "cmake -S \"" + tmp_dir.string() + "\" -B \"" + build_dir.string() +
                                "\" -G \"MinGW Makefiles\" -DCMAKE_CXX_COMPILER=g++";
    assert(std::system(cfg_cmd.c_str()) == 0);

    const std::string bld_cmd = "cmake --build \"" + build_dir.string() + "\"";
    assert(std::system(bld_cmd.c_str()) == 0);

    const fs::path exe_path = build_dir / (app_name + ".exe");
    assert(fs::exists(exe_path));
    fs::copy_file(exe_path, tmp_dir / (app_name + ".exe"), fs::copy_options::overwrite_existing);

    // 4. Execute the compiled native .exe inside tmp_dir (where data.pak lives)
    const fs::path prev_cwd = fs::current_path();
    fs::current_path(tmp_dir);
    const int rc = std::system((tmp_dir / (app_name + ".exe")).string().c_str());
    fs::current_path(prev_cwd);
    assert(rc == 42);

    fs::remove_all(tmp_dir);
    std::cout << "All Meta 08..34 E2E compiled .exe + encrypted data.pak tests passed!\n";
    return 0;
}
