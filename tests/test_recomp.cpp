#include "emitter/cpp_emitter.hpp"
#include "lifter/x86_lifter.hpp"
#include "loader/binary_loader.hpp"
#include "loader/elf64.hpp"
#include "loader/nid_resolver.hpp"
#include "runtime/cpu_context.hpp"
#include "runtime/orbis_hle.hpp"

#include <cassert>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <vector>

namespace {

/// Builds a synthetic PS4 ELF64 with two functions:
///   0x400000 (ps4_entry): call 0x400006; ret
///   0x400006 (sub_400006): mov eax, 40; add eax, 2; test eax, eax; jne +2; nop; ret
std::vector<uint8_t> build_multi_fn_ps4_elf() {
    std::vector<uint8_t> code = {
        // 0x400000: call +1 (next byte after 5-byte call is 0x400005, +1 = 0x400006)
        0xE8, 0x01, 0x00, 0x00, 0x00,
        // 0x400005: ret
        0xC3,
        // 0x400006: mov eax, 40
        0xB8, 0x28, 0x00, 0x00, 0x00,
        // 0x40000B: add eax, 2
        0x83, 0xC0, 0x02,
        // 0x40000E: test eax, eax
        0x85, 0xC0,
        // 0x400010: jne +1 (skips nop)
        0x75, 0x01,
        // 0x400012: nop
        0x90,
        // 0x400013: ret
        0xC3
    };

    const uint64_t code_offset = sizeof(ps4::loader::Elf64_Ehdr) + sizeof(ps4::loader::Elf64_Phdr);
    const uint64_t entry_vaddr = 0x00400000;

    ps4::loader::Elf64_Ehdr ehdr{};
    ehdr.e_ident[0] = 0x7F;
    ehdr.e_ident[1] = 'E';
    ehdr.e_ident[2] = 'L';
    ehdr.e_ident[3] = 'F';
    ehdr.e_ident[4] = ps4::loader::ELFCLASS64;
    ehdr.e_ident[5] = 1;
    ehdr.e_ident[6] = 1;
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
    phdr.p_vaddr = entry_vaddr;
    phdr.p_paddr = entry_vaddr;
    phdr.p_filesz = code.size();
    phdr.p_memsz = code.size();
    phdr.p_align = 0x1000;

    std::vector<uint8_t> image(code_offset + code.size(), 0);
    std::memcpy(image.data(), &ehdr, sizeof(ehdr));
    std::memcpy(image.data() + sizeof(ehdr), &phdr, sizeof(phdr));
    std::memcpy(image.data() + code_offset, code.data(), code.size());
    return image;
}

} // namespace

int main() {
    const auto elf_bytes = build_multi_fn_ps4_elf();
    const auto bin = ps4::loader::BinaryLoader::load_from_bytes(elf_bytes, "multi_fn_ps4.elf");
    assert(bin.elf_type == ps4::loader::ET_SCE_EXEC);
    assert(bin.entry_point == 0x00400000);

    const ps4::loader::NidResolver resolver;
    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
    assert(functions.size() == 2);
    assert(functions[0].name == "ps4_entry");
    assert(functions[1].name == "sub_400006");

    const std::string tmp_out = (std::filesystem::temp_directory_path() / "ps4recomp_test_out").string();
    ps4::emitter::CppEmitter::emit_project(bin, functions, resolver, tmp_out);
    assert(std::filesystem::exists(std::filesystem::path(tmp_out) / "recompiled_main.cpp"));
    std::filesystem::remove_all(tmp_out);

    ps4::runtime::CpuContext ctx{};
    ps4::runtime::MemorySpace mem(1024 * 1024, 0x00400000);
    ctx.rsp() = 0x00400000 + 512 * 1024;
    mem.write64(0x00400100, 0x1122334455667788ULL);
    assert(mem.read64(0x00400100) == 0x1122334455667788ULL);

    ctx.rdi() = 0;
    ps4::runtime::orbis::sceVideoOutOpen(ctx, mem);
    assert(ctx.rax() == 1);

    std::cout << "All PS4 recomp tests passed!\n";
    return 0;
}
