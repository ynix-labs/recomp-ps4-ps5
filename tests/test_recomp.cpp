#include "loader/module_exports.hpp"
#include "loader/module_linker.hpp"
#include "emitter/cpp_emitter.hpp"
#include "lifter/x86_lifter.hpp"
#include "loader/binary_loader.hpp"
#include "loader/elf64.hpp"
#include "loader/nid_resolver.hpp"
#include "loader/zlib_inflate.hpp"
#include "runtime/cpu_context.hpp"
#include "runtime/vfs_device.hpp"
#include "runtime/heap_allocator.hpp"
#include "runtime/orbis_hle.hpp"
#include "runtime/logger.hpp"
#include "runtime/sync_manager.hpp"

#include <cassert>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <unordered_set>
#include <vector>

namespace {

/// Builds a synthetic PS4 ELF64 with two functions + SSE instructions:
///   0x400000 (ps4_entry): call 0x400006; ret
///   0x400006 (sub_400006): xorps xmm0, xmm0; addss xmm0, xmm1; mov eax, 40; add eax, 2; test eax, eax; jne +1; nop; ret
std::vector<uint8_t> build_multi_fn_ps4_elf() {
    std::vector<uint8_t> code = {
        // 0x400000: call +1 -> 0x400006
        0xE8, 0x01, 0x00, 0x00, 0x00,
        // 0x400005: ret
        0xC3,
        // 0x400006: xorps xmm0, xmm0 (0F 57 C0)
        0x0F, 0x57, 0xC0,
        // 0x400009: addss xmm0, xmm1 (F3 0F 58 C1)
        0xF3, 0x0F, 0x58, 0xC1,
        // 0x40000D: mov eax, 40
        0xB8, 0x28, 0x00, 0x00, 0x00,
        // 0x400012: add eax, 2
        0x83, 0xC0, 0x02,
        // 0x400015: test eax, eax
        0x85, 0xC0,
        // 0x400017: jne +1
        0x75, 0x01,
        // 0x400019: nop
        0x90,
        // 0x40001A: ret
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
    {
        const ps4::loader::NidResolver resolver;
        const auto read_tsc = resolver.resolve_symbol("-2IRUCO--PM#n#l", ps4::loader::SdkProfile::OrbisPS4);
        assert(read_tsc.has_value());
        assert(read_tsc->module_name == "libkernel");
        assert(read_tsc->symbol_name == "sceKernelReadTsc");
        assert(read_tsc->hle_stub_name == "ps4::runtime::orbis::sceKernelReadTsc");
        const auto ios_init = resolver.resolve_symbol("sqWytnhYdEg#o#n", ps4::loader::SdkProfile::OrbisPS4);
        assert(ios_init.has_value());
        assert(ios_init->symbol_name == "_ZNSt8ios_base4InitC1Ev");
        assert(ios_init->hle_stub_name == "ps4::runtime::orbis::scec_ios_base_init");
        const auto wide_init = resolver.resolve_symbol("-Bl9-SZ2noc#o#n", ps4::loader::SdkProfile::OrbisPS4);
        assert(wide_init.has_value());
        assert(wide_init->symbol_name == "_ZNSt6_WinitC1Ev");
        assert(wide_init->hle_stub_name == "ps4::runtime::orbis::scec_ios_base_init");
        const auto array_new = resolver.resolve_symbol("hdm0YfMa7TQ#o#n", ps4::loader::SdkProfile::OrbisPS4);
        assert(array_new.has_value());
        assert(array_new->symbol_name == "_Znam");
        assert(array_new->hle_stub_name == "ps4::runtime::orbis::scec_operator_new");
        const auto array_delete = resolver.resolve_symbol("MLWl90SFWNE#o#n", ps4::loader::SdkProfile::OrbisPS4);
        assert(array_delete.has_value());
        assert(array_delete->symbol_name == "_ZdaPv");
        assert(array_delete->hle_stub_name == "ps4::runtime::orbis::scec_free");
    }

    {
        const uint8_t xor_edx_imm8[] = {0x83, 0xF2, 0x20, 0xC3};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            xor_edx_imm8, sizeof(xor_edx_imm8), 0x19925B);
        assert(decoded.kind == ps4::lifter::OpKind::XorRegImm32);
        assert(decoded.dst_reg == 2 && decoded.imm == 0x20 && decoded.length == 3);
        const auto lifted = ps4::lifter::X86Lifter::lift_function(
            "xor_edx_imm8", xor_edx_imm8, sizeof(xor_edx_imm8), 0x19925B);
        assert(!lifted.truncated && lifted.insns.front().kind == ps4::lifter::OpKind::XorRegImm32);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(lifted, {});
        assert(emitted.find("ctx.regs[2] = res") != std::string::npos);
        assert(emitted.find("ctx.cf = false; ctx.of = false") != std::string::npos);
    }

    {
        const uint8_t xor_eax_imm32[] = {0x35, 0xFF, 0xFF, 0x00, 0x00, 0xC3};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            xor_eax_imm32, sizeof(xor_eax_imm32), 0x21BB23);
        assert(decoded.kind == ps4::lifter::OpKind::XorRegImm32);
        assert(decoded.dst_reg == 0 && decoded.imm == 0xFFFF && decoded.length == 5 && !decoded.is_64bit);
        const auto lifted = ps4::lifter::X86Lifter::lift_function(
            "xor_eax_imm32", xor_eax_imm32, sizeof(xor_eax_imm32), 0x21BB23);
        assert(lifted.insns.size() == 2 && !lifted.truncated);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(lifted, {});
        assert(emitted.find("ctx.regs[0] = res") != std::string::npos);
        assert(emitted.find("0x80000000U") != std::string::npos);

        const uint8_t xor_rax_imm32[] = {0x48, 0x35, 0xFF, 0xFF, 0xFF, 0xFF, 0xC3};
        const auto wide = ps4::lifter::X86Lifter::decode_one(
            xor_rax_imm32, sizeof(xor_rax_imm32), 0x21BB23);
        assert(wide.kind == ps4::lifter::OpKind::XorRegImm32);
        assert(wide.dst_reg == 0 && wide.imm == -1 && wide.length == 6 && wide.is_64bit);
    }

    {
        const uint8_t mov_cl_dl[] = {0x88, 0xD1, 0xBB, 0x01, 0x00, 0x00, 0x00};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            mov_cl_dl, sizeof(mov_cl_dl), 0x19928C);
        assert(decoded.kind == ps4::lifter::OpKind::MovRegReg8);
        assert(decoded.dst_reg == 1 && decoded.src_reg == 2 && decoded.length == 2);
        const auto next = ps4::lifter::X86Lifter::decode_one(
            mov_cl_dl + decoded.length, sizeof(mov_cl_dl) - decoded.length, 0x19928E);
        assert(next.kind == ps4::lifter::OpKind::MovRegImm32);
        assert(next.dst_reg == 3 && next.imm == 1 && next.length == 5);
        ps4::lifter::LiftedFunction fn;
        fn.name = "mov_cl_dl";
        fn.insns.push_back(decoded);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("(ctx.regs[1] & ~0xFFULL) | (((ctx.regs[2] >> 0) & 0xFFULL))") != std::string::npos);
    }

    // Meta 291: REX.X ignorado corretamente em MOV R15, imm64.
    {
        const uint8_t mov_r15_imm64[] = {0x4B, 0xBF, 0x3C, 0x1A, 0x0F, 0x83, 0xFB, 0x01,
                                         0x00, 0x00};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            mov_r15_imm64, sizeof(mov_r15_imm64), 0x7F0C5);
        assert(decoded.kind == ps4::lifter::OpKind::MovRegImm64);
        assert(decoded.dst_reg == 15 && decoded.length == sizeof(mov_r15_imm64));
        assert(static_cast<uint64_t>(decoded.imm) == 0x000001FB830F1A3CULL);
    }

    // Meta 292: XOR r32, [base + index*scale + displacement] com REX.B.
    {
        const uint8_t xor_r32_mem[] = {0x41, 0x33, 0xB4, 0xCA, 0x00, 0x18, 0x00, 0x00};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            xor_r32_mem, sizeof(xor_r32_mem), 0x17BF43);
        assert(decoded.kind == ps4::lifter::OpKind::XorRegMem);
        assert(decoded.dst_reg == 6 && decoded.src_reg == 10);
        assert(decoded.mem_index == 1 && decoded.mem_scale == 8 && decoded.imm == 0x1800);
        assert(decoded.length == sizeof(xor_r32_mem) && !decoded.is_64bit);
        ps4::lifter::LiftedFunction fn;
        fn.name = "xor_r32_mem_rex_b";
        fn.insns.push_back(decoded);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[6]) ^ static_cast<uint32_t>(rhs)") != std::string::npos);
        assert(emitted.find("ctx.cf = false; ctx.of = false") != std::string::npos);
    }

    {
        const uint8_t add_rax_rip[] = {0x48, 0x03, 0x05, 0x9D, 0xDA, 0x37, 0x00};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            add_rax_rip, sizeof(add_rax_rip), 0x19303C);
        assert(decoded.kind == ps4::lifter::OpKind::AddRegRipMem);
        assert(decoded.dst_reg == 0 && decoded.is_64bit && decoded.length == sizeof(add_rax_rip));
        assert(decoded.target_addr == 0x19303CULL + sizeof(add_rax_rip) + 0x37DA9DULL);
        ps4::lifter::LiftedFunction fn;
        fn.name = "add_rax_rip_memory";
        fn.insns.push_back(decoded);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        std::ostringstream expected_read;
        expected_read << "mem.read_bytes(0x" << std::hex << std::uppercase
                      << decoded.target_addr << "ULL, &rhs, 8);";
        assert(emitted.find(expected_read.str()) != std::string::npos);
        assert(emitted.find("static_cast<uint64_t>(ctx.regs[0]) + static_cast<uint64_t>(rhs)") != std::string::npos);
    }

    {
        const uint8_t mov_al_rip[] = {0x8A, 0x05, 0xE7, 0x8F, 0x3D, 0x00};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(
            mov_al_rip, sizeof(mov_al_rip), 0x19304B);
        assert(decoded.kind == ps4::lifter::OpKind::MovByteRegRipMem);
        assert(decoded.dst_reg == 0 && !decoded.dst_byte_high && decoded.scale == 1);
        assert(decoded.length == sizeof(mov_al_rip));
        assert(decoded.target_addr == 0x19304BULL + sizeof(mov_al_rip) + 0x3D8FE7ULL);
        ps4::lifter::LiftedFunction fn;
        fn.name = "mov_al_rip_memory";
        fn.insns.push_back(decoded);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x") != std::string::npos);
        assert(emitted.find("&tmp, 1); ctx.regs[0] = (ctx.regs[0] & ~0xFFULL)") != std::string::npos);
    }

    {
        std::vector<uint8_t> code(4100, 0x90);
        code.push_back(0xC3);
        const auto clipped = ps4::lifter::X86Lifter::lift_function("long_function", code.data(),
                                                                   code.size(), 0x500000, 4096);
        assert(clipped.truncated);
        bool refused_truncated_emit = false;
        try {
            ps4::emitter::CppEmitter::emit_function_cpp(clipped, {});
        } catch (const std::runtime_error&) {
            refused_truncated_emit = true;
        }
        assert(refused_truncated_emit);
        const auto complete = ps4::lifter::X86Lifter::lift_function("long_function", code.data(),
                                                                    code.size(), 0x500000, 8192);
        assert(!complete.truncated);
        assert(!complete.insns.empty());
        assert(complete.insns.back().kind == ps4::lifter::OpKind::Ret);

        const uint8_t tail_jump[] = {0xE9, 0x00, 0x00, 0x00, 0x00, 0x90, 0xC3};
        const std::unordered_set<uint64_t> other_function{0x500005};
        const auto tail = ps4::lifter::X86Lifter::lift_function("tail_caller", tail_jump,
            sizeof(tail_jump), 0x500000, 8192, &other_function);
        assert(!tail.truncated);
        assert(tail.insns.size() == 1);
        assert(tail.insns.front().kind == ps4::lifter::OpKind::JmpRel);

        const uint8_t adjacent_function[] = {0x74, 0x00, 0x55, 0x48, 0x89, 0xE5, 0xC3};
        const auto bounded = ps4::lifter::X86Lifter::lift_function("conditional_fallthrough",
            adjacent_function, sizeof(adjacent_function), 0x600000, 8192);
        assert(!bounded.truncated);
        assert(bounded.insns.size() == 1);
        assert(bounded.insns.front().kind == ps4::lifter::OpKind::JeRel);

        const uint8_t sequential_function[] = {0x90, 0x55, 0x48, 0x89, 0xE5, 0xC3};
        const auto sequential = ps4::lifter::X86Lifter::lift_function("sequential_boundary",
            sequential_function, sizeof(sequential_function), 0x700000, 8192);
        assert(!sequential.truncated);
        assert(sequential.insns.size() == 1);
        assert(sequential.insns.front().kind == ps4::lifter::OpKind::Nop);
    }

    const uint8_t mov_ah_imm8[] = {0xB4, 0x7F};
    const auto decoded_mov_ah_imm8 = ps4::lifter::X86Lifter::decode_one(
        mov_ah_imm8, sizeof(mov_ah_imm8), 0x0FF0);
    assert(decoded_mov_ah_imm8.kind == ps4::lifter::OpKind::MovRegImm8);
    assert(decoded_mov_ah_imm8.dst_reg == 0 && decoded_mov_ah_imm8.dst_byte_high);
    assert(decoded_mov_ah_imm8.imm == 0x7F && decoded_mov_ah_imm8.length == sizeof(mov_ah_imm8));
    const uint8_t mov_r8b_imm8[] = {0x41, 0xB0, 0x22};
    const auto decoded_mov_r8b_imm8 = ps4::lifter::X86Lifter::decode_one(
        mov_r8b_imm8, sizeof(mov_r8b_imm8), 0x0FF0);
    assert(decoded_mov_r8b_imm8.kind == ps4::lifter::OpKind::MovRegImm8);
    assert(decoded_mov_r8b_imm8.dst_reg == 8 && !decoded_mov_r8b_imm8.dst_byte_high);
    assert(decoded_mov_r8b_imm8.imm == 0x22 && decoded_mov_r8b_imm8.length == sizeof(mov_r8b_imm8));

    const uint8_t mov_fs_zero[] = {0x66, 0x66, 0x66, 0x64, 0x48, 0x8B, 0x04, 0x25,
                                   0x00, 0x00, 0x00, 0x00};
    const auto decoded_mov_fs_zero = ps4::lifter::X86Lifter::decode_one(
        mov_fs_zero, sizeof(mov_fs_zero), 0x7C2005);
    assert(decoded_mov_fs_zero.kind == ps4::lifter::OpKind::MovRegFsZero);
    assert(decoded_mov_fs_zero.dst_reg == 0 && decoded_mov_fs_zero.length == sizeof(mov_fs_zero));
    ps4::lifter::LiftedFunction fs_zero_fn;
    fs_zero_fn.name = "fs_canary_load";
    fs_zero_fn.insns.push_back(decoded_mov_fs_zero);
    const auto fs_zero_cpp = ps4::emitter::CppEmitter::emit_function_cpp(fs_zero_fn, {});
    assert(fs_zero_cpp.find("ctx.regs[0] = mem.read64(ctx.fs_base)") != std::string::npos);

    const uint8_t mov_reg_imm64[] = {0x48, 0xC7, 0xC0, 0x78, 0x56, 0x34, 0x12};
    const auto decoded_mov_reg_imm64 = ps4::lifter::X86Lifter::decode_one(
        mov_reg_imm64, sizeof(mov_reg_imm64), 0x1000);
    assert(decoded_mov_reg_imm64.kind == ps4::lifter::OpKind::MovRegImm64);
    assert(decoded_mov_reg_imm64.dst_reg == 0);
    assert(decoded_mov_reg_imm64.imm == 0x12345678);
    assert(decoded_mov_reg_imm64.length == sizeof(mov_reg_imm64));
    const uint8_t mov_rip_mem_imm64[] = {0x48, 0xC7, 0x05, 0x10, 0x00, 0x00, 0x00,
                                         0x78, 0x56, 0x34, 0x12};
    const auto decoded_mov_rip_mem_imm64 = ps4::lifter::X86Lifter::decode_one(
        mov_rip_mem_imm64, sizeof(mov_rip_mem_imm64), 0x2000);
    assert(decoded_mov_rip_mem_imm64.kind == ps4::lifter::OpKind::MovMemImm);
    assert(decoded_mov_rip_mem_imm64.target_addr == 0x201B);
    assert(decoded_mov_rip_mem_imm64.length == sizeof(mov_rip_mem_imm64));
    const uint8_t cmp_rip_mem_imm8[] = {0x80, 0x3D, 0x10, 0x00, 0x00, 0x00, 0x01};
    const auto decoded_cmp_rip_mem_imm8 = ps4::lifter::X86Lifter::decode_one(
        cmp_rip_mem_imm8, sizeof(cmp_rip_mem_imm8), 0x2000);
    assert(decoded_cmp_rip_mem_imm8.kind == ps4::lifter::OpKind::CmpMemImm8);
    assert(decoded_cmp_rip_mem_imm8.target_addr == 0x2017);
    assert(decoded_cmp_rip_mem_imm8.length == sizeof(cmp_rip_mem_imm8));

    // 1. Load & lift multi-function + SSE binary
    const auto elf_bytes = build_multi_fn_ps4_elf();
    const auto bin = ps4::loader::BinaryLoader::load_from_bytes(elf_bytes, "multi_fn_ps4.elf");
    assert(bin.elf_type == ps4::loader::ET_SCE_EXEC);
    assert(bin.entry_point == 0x00400000);

    const ps4::loader::NidResolver resolver;
    assert(resolver.known_count() >= 10);
    assert(resolver.resolve_nid("H8ya2H00jbI")->hle_stub_name == "ps4::runtime::orbis::scec_sin");
    assert(resolver.resolve_nid("9LCjpWyQ5Zc")->hle_stub_name == "ps4::runtime::orbis::scec_pow");
    assert(resolver.resolve_nid("V23qt24VPVs")->hle_stub_name == "ps4::runtime::orbis::scec_iostream_category");
    assert(resolver.resolve_nid("AqBioC2vF3I")->hle_stub_name == "ps4::runtime::orbis::sceKernelRead");
    const auto pread_nid = resolver.resolve_nid("+r3rMFwItV4");
    assert(pread_nid.has_value() && pread_nid->symbol_name == "sceKernelPread");
    assert(pread_nid->hle_stub_name == "ps4::runtime::orbis::sceKernelPread");
    assert(resolver.resolve_nid("+r3rMFwItV4", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("+r3rMFwItV4", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto create_equeue = resolver.resolve_nid("D0OdFMjp46I", ps4::loader::SdkProfile::OrbisPS4);
    assert(create_equeue.has_value());
    assert(create_equeue->symbol_name == "sceKernelCreateEqueue");
    assert(create_equeue->hle_stub_name == "ps4::runtime::orbis::sceKernelCreateEqueue");
    assert(!resolver.resolve_nid("D0OdFMjp46I", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto add_flip_event = resolver.resolve_nid("HXzjK9yI30k", ps4::loader::SdkProfile::OrbisPS4);
    assert(add_flip_event.has_value());
    assert(add_flip_event->symbol_name == "sceVideoOutAddFlipEvent");
    assert(add_flip_event->hle_stub_name == "ps4::runtime::orbis::sceVideoOutAddFlipEvent");
    const auto set_buffer_attribute = resolver.resolve_nid("i6-sR91Wt-4", ps4::loader::SdkProfile::OrbisPS4);
    assert(set_buffer_attribute.has_value());
    assert(set_buffer_attribute->symbol_name == "sceVideoOutSetBufferAttribute");
    assert(set_buffer_attribute->hle_stub_name == "ps4::runtime::orbis::sceVideoOutSetBufferAttribute");
    assert(resolver.resolve_nid("lLMT9vJAck0")->hle_stub_name == "ps4::runtime::orbis::sceKernelClockGettime");
    assert(resolver.resolve_nid("Nlev7Lg8k3A", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "sceNetInit");
    assert(resolver.resolve_nid("fZo48un7LK4")->hle_stub_name ==
           "ps4::runtime::orbis::sceSystemServiceParamGetInt");
    assert(resolver.resolve_nid("I88KChlynSs", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name ==
           "ps4::runtime::orbis::sceErrorDialogInitialize");
    assert(resolver.resolve_nid("0aR2aWmQal4", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name ==
           "ps4::runtime::orbis::sceNpCommerceDialogInitialize");
    const auto common_dialog = resolver.resolve_nid("uoUpLGNkygk", ps4::loader::SdkProfile::OrbisPS4);
    assert(common_dialog.has_value());
    assert(common_dialog->symbol_name == "sceCommonDialogInitialize");
    assert(common_dialog->module_name == "libSceCommonDialog");
    assert(common_dialog->hle_stub_name == "ps4::runtime::orbis::sceCommonDialogInitialize");
    assert(resolver.resolve_symbol("uoUpLGNkygk#W#W", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name ==
           "ps4::runtime::orbis::sceCommonDialogInitialize");
    assert(resolver.resolve_nid("ttHNfU+qDBU")->hle_stub_name == "ps4::runtime::orbis::scePthreadMutexInit");
    assert(resolver.resolve_nid("2Z+PpY6CaJg")->hle_stub_name == "ps4::runtime::orbis::scePthreadMutexUnlock");
    const auto strcat_nid = resolver.resolve_nid("Ls4tzzhimqQ");
    assert(strcat_nid.has_value() && strcat_nid->symbol_name == "strcat");
    assert(strcat_nid->hle_stub_name == "ps4::runtime::orbis::scec_strcat");
    assert(resolver.resolve_nid("Ls4tzzhimqQ", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("Ls4tzzhimqQ", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto strncat_nid = resolver.resolve_nid("kHg45qPC6f0");
    assert(strncat_nid.has_value() && strncat_nid->symbol_name == "strncat");
    assert(strncat_nid->hle_stub_name == "ps4::runtime::orbis::scec_strncat");
    assert(resolver.resolve_nid("kHg45qPC6f0", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("kHg45qPC6f0", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto setenv_nid = resolver.resolve_nid("M4YYbSFfJ8g");
    assert(setenv_nid.has_value() && setenv_nid->symbol_name == "setenv");
    assert(setenv_nid->hle_stub_name == "ps4::runtime::orbis::scec_setenv");
    assert(resolver.resolve_nid("M4YYbSFfJ8g", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("M4YYbSFfJ8g", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    for (const auto& [nid, name, stub] : {
             std::tuple{"jMB7EFyu30Y", "sincos", "ps4::runtime::orbis::scec_sincos"},
             std::tuple{"pztV4AF18iI", "sincosf", "ps4::runtime::orbis::scec_sincosf"}}) {
        const auto info = resolver.resolve_nid(nid);
        assert(info.has_value() && info->symbol_name == name && info->hle_stub_name == stub);
        assert(resolver.resolve_nid(nid, ps4::loader::SdkProfile::OrbisPS4).has_value());
        assert(resolver.resolve_nid(nid, ps4::loader::SdkProfile::ProsperoPS5).has_value());
    }
    const auto isfinitef_nid = resolver.resolve_nid("Q8pvJimUWis");
    assert(isfinitef_nid.has_value() && isfinitef_nid->symbol_name == "__isfinitef");
    assert(isfinitef_nid->hle_stub_name == "ps4::runtime::orbis::scec_isfinitef");
    assert(resolver.resolve_nid("Q8pvJimUWis", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("Q8pvJimUWis", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto udivti3_nid = resolver.resolve_nid("802pFCwC9w0");
    assert(udivti3_nid.has_value() && udivti3_nid->symbol_name == "__udivti3");
    assert(udivti3_nid->hle_stub_name == "ps4::runtime::orbis::scec_udivti3");
    assert(resolver.resolve_nid("802pFCwC9w0", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("802pFCwC9w0", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto strtoull_nid = resolver.resolve_nid("5OqszGpy7Mg");
    assert(strtoull_nid.has_value() && strtoull_nid->symbol_name == "strtoull");
    assert(strtoull_nid->hle_stub_name == "ps4::runtime::orbis::scec_strtoull");
    assert(resolver.resolve_nid("5OqszGpy7Mg", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("5OqszGpy7Mg", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    const auto facet_register_nid = resolver.resolve_nid("QW2jL1J5rwY");
    assert(facet_register_nid.has_value() &&
           facet_register_nid->symbol_name == "_ZNSt6locale5facet9_RegisterEv");
    assert(facet_register_nid->hle_stub_name == "ps4::runtime::orbis::scec_locale_facet_register");
    assert(resolver.resolve_nid("QW2jL1J5rwY", ps4::loader::SdkProfile::OrbisPS4).has_value());
    assert(resolver.resolve_nid("QW2jL1J5rwY", ps4::loader::SdkProfile::ProsperoPS5).has_value());
    for (const auto nid : {"hEQ2Yi4PJXA", "1TaQLyPDJEY"}) {
        assert(resolver.resolve_nid(nid, ps4::loader::SdkProfile::OrbisPS4).has_value());
        assert(resolver.resolve_nid(nid, ps4::loader::SdkProfile::ProsperoPS5).has_value());
    }
    const auto mutex_trylock = resolver.resolve_nid("K-jXhbt2gn4", ps4::loader::SdkProfile::OrbisPS4);
    assert(mutex_trylock.has_value() && mutex_trylock->symbol_name == "pthread_mutex_trylock");
    assert(mutex_trylock->hle_stub_name == "ps4::runtime::orbis::scePthreadMutexTrylock");
    assert(resolver.resolve_nid("fgxnMeTNUtY", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "sceKernelGetProcessTimeCounter");
    assert(resolver.resolve_nid("1j3S3n-tTW4", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "sceKernelGetTscFrequency");
    assert(resolver.resolve_nid("g8cM39EUZ6o").has_value());
    const auto catch_main = resolver.resolve_nid("XKRegsFpEpk");
    assert(catch_main.has_value() && catch_main->symbol_name == "catchReturnFromMain");
    assert(catch_main->hle_stub_name == "ps4::runtime::orbis::scec_catch_return_from_main");
    const auto exception_raise = resolver.resolve_nid("DuW5ZqZv-70");
    assert(exception_raise.has_value() && exception_raise->symbol_name == "_ZNKSt9exception6_RaiseEv");
    assert(exception_raise->hle_stub_name == "ps4::runtime::orbis::scec_exception_raise");
    const auto exception_doraise = resolver.resolve_nid("tyHd3P7oDrU");
    assert(exception_doraise.has_value() && exception_doraise->symbol_name == "_ZNKSt9exception8_DoraiseEv");
    assert(exception_doraise->hle_stub_name == "ps4::runtime::orbis::scec_exception_raise");

    const auto ios_failure_d1 = resolver.resolve_nid("N2f485TmJms");
    const auto ios_failure_d2 = resolver.resolve_nid("fjG5plxblj8");
    assert(ios_failure_d1.has_value() && ios_failure_d1->symbol_name == "_ZNSt8ios_base7failureD1Ev");
    assert(ios_failure_d2.has_value() && ios_failure_d2->symbol_name == "_ZNSt8ios_base7failureD2Ev");
    assert(ios_failure_d1->hle_stub_name == "ps4::runtime::orbis::scec_ios_base_failure_destructor");
    assert(ios_failure_d2->hle_stub_name == "ps4::runtime::orbis::scec_ios_base_failure_destructor");
    const auto runtime_error_d2 = resolver.resolve_nid("oe9tS0VztYk", ps4::loader::SdkProfile::ProsperoPS5);
    assert(runtime_error_d2.has_value() && runtime_error_d2->symbol_name == "_ZNSt13runtime_errorD2Ev");
    assert(runtime_error_d2->hle_stub_name == "ps4::runtime::orbis::scec_ios_base_failure_destructor");

    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
    assert(functions.size() >= 2);
    assert(functions[0].name == "ps4_entry");
    const auto sse_fn = std::find_if(functions.begin(), functions.end(), [](const auto& fn) {
        return fn.name == "sub_400006";
    });
    assert(sse_fn != functions.end());
    assert(sse_fn->insns[0].kind == ps4::lifter::OpKind::XorpsRegReg);
    assert(sse_fn->insns[1].kind == ps4::lifter::OpKind::AddssRegReg);

    // 2. Test CppEmitter output (SSE + load_segments)
    const std::string tmp_out = (std::filesystem::temp_directory_path() / "ps4recomp_test_out").string();
    ps4::emitter::CppEmitter::emit_project(bin, functions, resolver, tmp_out);
    const std::filesystem::path main_cpp = std::filesystem::path(tmp_out) / "recompiled_main.cpp";
    assert(std::filesystem::exists(main_cpp));

    std::ifstream ifs(main_cpp);
    std::ostringstream ss;
    ss << ifs.rdbuf();
    const std::string generated = ss.str();
    assert(generated.find("load_segments(mem);") != std::string::npos);
    assert(generated.find("ctx.xmm[0].f32[0] += ctx.xmm[1].f32[0];") != std::string::npos);
    assert(generated.find("guest_pc=0x") != std::string::npos);
    assert(generated.find("MemorySpace::current_guest_pc()") != std::string::npos);
    assert(generated.find("video_stats.submitted_buffers") != std::string::npos);
    assert(generated.find("video_stats.draw_calls") != std::string::npos);
    ifs.close();
    std::filesystem::remove_all(tmp_out);

    // 3. Test Runtime CpuContext (XMM), MemorySpace & expanded Orbis HLE
    ps4::runtime::CpuContext ctx{};
    ctx.xmm[0].f32[0] = 1.5f;
    ctx.xmm[1].f32[0] = 2.5f;
    ctx.xmm[0].f32[0] += ctx.xmm[1].f32[0];
    assert(ctx.xmm[0].f32[0] == 4.0f);

    ps4::runtime::MemorySpace mem(1024 * 1024, 0x00400000);
    ps4::runtime::orbis::sceKernelGetProcessTimeCounter(ctx, mem);
    const uint64_t counter_before = ctx.rax();
    ps4::runtime::orbis::sceKernelGetProcessTimeCounter(ctx, mem);
    assert(ctx.rax() >= counter_before);
    ps4::runtime::orbis::sceKernelGetProcessTimeCounterFrequency(ctx, mem);
    assert(ctx.rax() == 1'000'000'000ULL);
    mem.write_bytes(0x00400300, "hello", 6);
    mem.write_bytes(0x00400320, " world", 7);
    ctx.rdi() = 0x00400300;
    ctx.rsi() = 0x00400320;
    ps4::runtime::orbis::scec_strcat(ctx, mem);
    assert(ctx.rax() == 0x00400300);
    char joined[12]{};
    mem.read_bytes(0x00400300, joined, sizeof(joined));
    assert(std::string(joined) == "hello world");
    mem.write_bytes(0x00400340, "", 1);
    ctx.rdi() = 0x00400300;
    ctx.rsi() = 0x00400340;
    ps4::runtime::orbis::scec_strcat(ctx, mem);
    assert(ctx.rax() == 0x00400300);
    mem.write_bytes(0x00400390, "hello world", 12);
    mem.write_bytes(0x00400360, "abcdefghijkl", 13);
    ctx.rdi() = 0x00400390;
    ctx.rsi() = 0x00400360;
    ctx.rdx() = 3;
    ps4::runtime::orbis::scec_strncat(ctx, mem);
    assert(ctx.rax() == 0x00400390);
    mem.write_bytes(0x004003A0, "YNIX_META188_TEST", 18);
    mem.write_bytes(0x004003C0, "first", 6);
    mem.write_bytes(0x004003E0, "second", 7);
    ctx.rdi() = 0x004003A0;
    ctx.rsi() = 0x004003C0;
    ctx.rdx() = 1;
    ps4::runtime::orbis::scec_setenv(ctx, mem);
    assert(ctx.rax() == 0 && std::string(std::getenv("YNIX_META188_TEST")) == "first");
    ctx.rsi() = 0x004003E0;
    ctx.rdx() = 0;
    ps4::runtime::orbis::scec_setenv(ctx, mem);
    assert(ctx.rax() == 0 && std::string(std::getenv("YNIX_META188_TEST")) == "first");
    ctx.rdx() = 1;
    ps4::runtime::orbis::scec_setenv(ctx, mem);
    assert(ctx.rax() == 0 && std::string(std::getenv("YNIX_META188_TEST")) == "second");
    mem.write_bytes(0x004003F0, "BAD=NAME", 9);
    ctx.rdi() = 0x004003F0;
    ctx.rsi() = 0x004003C0;
    ps4::runtime::orbis::scec_setenv(ctx, mem);
    assert(static_cast<int64_t>(ctx.rax()) == -1);
    ctx.rdi() = 0x00400800;
    ctx.rsi() = 0x00400808;
    ctx.xmm[0].f64[0] = 0.5235987755982988;
    ps4::runtime::orbis::scec_sincos(ctx, mem);
    double sine = 0.0, cosine = 0.0;
    mem.read_bytes(0x00400800, &sine, sizeof(sine));
    mem.read_bytes(0x00400808, &cosine, sizeof(cosine));
    assert(std::abs(sine - 0.5) < 1e-12 && std::abs(cosine - 0.8660254037844386) < 1e-12);
    ctx.rdi() = 0x00400810;
    ctx.rsi() = 0x00400814;
    ctx.xmm[0].f32[0] = 0.5235987755982988f;
    ps4::runtime::orbis::scec_sincosf(ctx, mem);
    float sinef = 0.0f, cosinef = 0.0f;
    mem.read_bytes(0x00400810, &sinef, sizeof(sinef));
    mem.read_bytes(0x00400814, &cosinef, sizeof(cosinef));
    assert(std::abs(sinef - 0.5f) < 1e-6f && std::abs(cosinef - 0.8660254f) < 1e-6f);
    ctx.xmm[0].f32[0] = 12.0f;
    ps4::runtime::orbis::scec_isfinitef(ctx, mem);
    assert(ctx.rax() == 1);
    ctx.xmm[0].f32[0] = std::numeric_limits<float>::infinity();
    ps4::runtime::orbis::scec_isfinitef(ctx, mem);
    assert(ctx.rax() == 0);
    ctx.xmm[0].f32[0] = std::numeric_limits<float>::quiet_NaN();
    ps4::runtime::orbis::scec_isfinitef(ctx, mem);
    assert(ctx.rax() == 0);
    // Meta 191: unsigned 128-bit division ABI (RDI:RSI / RDX:RCX -> RDX:RAX).
    ctx.rdi() = 0;
    ctx.rsi() = 1;
    ctx.rdx() = 10;
    ctx.rcx() = 0;
    ps4::runtime::orbis::scec_udivti3(ctx, mem);
    assert(ctx.rax() == 1844674407370955161ULL && ctx.rdx() == 0);
    ctx.rdi() = 0;
    ctx.rsi() = 1ULL << 63;
    ctx.rdx() = 0;
    ctx.rcx() = 1;
    ps4::runtime::orbis::scec_udivti3(ctx, mem);
    assert(ctx.rax() == (1ULL << 63) && ctx.rdx() == 0);
    ctx.rdi() = UINT64_MAX;
    ctx.rsi() = UINT64_MAX;
    ctx.rdx() = 0;
    ctx.rcx() = 0;
    ps4::runtime::orbis::scec_udivti3(ctx, mem);
    assert(ctx.rax() == UINT64_MAX && ctx.rdx() == UINT64_MAX);
    mem.write_bytes(0x00400420, "18446744073709551615tail", 25);
    ctx.rdi() = 0x00400420;
    ctx.rsi() = 0x00400410;
    ctx.rdx() = 10;
    ps4::runtime::orbis::scec_strtoull(ctx, mem);
    uint64_t endptr = 0;
    mem.read_bytes(0x00400410, &endptr, sizeof(endptr));
    assert(ctx.rax() == UINT64_MAX && endptr == 0x00400434);
    mem.write_bytes(0x00400440, "0x2a!", 5);
    ctx.rdi() = 0x00400440;
    ctx.rsi() = 0x00400418;
    ctx.rdx() = 0;
    ps4::runtime::orbis::scec_strtoull(ctx, mem);
    mem.read_bytes(0x00400418, &endptr, sizeof(endptr));
    assert(ctx.rax() == 42 && endptr == 0x00400444);
    const auto facet_calls_before = ps4::runtime::RuntimeLogger::instance().telemetry_snapshot().hle_calls;
    ctx.rdi() = 0x00400500;
    ps4::runtime::orbis::scec_locale_facet_register(ctx, mem);
    ctx.rdi() = 0x00400500;
    ps4::runtime::orbis::scec_locale_set_global(ctx, mem);
    ps4::runtime::orbis::scec_locale_get_global(ctx, mem);
    assert(ctx.rax() == 0x00400500);
    ctx.rdi() = 0;
    ps4::runtime::orbis::scec_locale_set_global(ctx, mem);
    assert(ps4::runtime::RuntimeLogger::instance().telemetry_snapshot().hle_calls == facet_calls_before + 1);
    char bounded[15]{};
    mem.read_bytes(0x00400390, bounded, sizeof(bounded));
    assert(std::string(bounded) == "hello worldabc");
    ctx.rdi() = 0x00400390;
    ctx.rsi() = 0;
    ctx.rdx() = 0;
    ps4::runtime::orbis::scec_strncat(ctx, mem);
    assert(ctx.rax() == 0x00400390);
    mem.write_bytes(0x00400380, "", 1);
    ctx.rsi() = 0x00400380;
    ctx.rdx() = 5;
    ps4::runtime::orbis::scec_strncat(ctx, mem);
    assert(ctx.rax() == 0x00400390);
    ctx.rdi() = 0x00400400;
    ps4::runtime::orbis::scePthreadMutexInit(ctx, mem);
    assert(ctx.rax() == 0 && mem.read64(0x00400400) != 0);
    ps4::runtime::orbis::scePthreadMutexLock(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::scePthreadMutexTrylock(ctx, mem);
    assert(ctx.rax() == 16);
    ps4::runtime::orbis::scePthreadMutexUnlock(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::scePthreadMutexTrylock(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::scePthreadMutexUnlock(ctx, mem);
    assert(ctx.rax() == 0);
    ctx.rdi() = 0x00400400;
    ps4::runtime::orbis::scePthreadMutexDestroy(ctx, mem);
    assert(ctx.rax() == 0);
    ctx.rdi() = 0x00400500;
    ps4::runtime::orbis::scePthreadMutexTrylock(ctx, mem);
    assert(ctx.rax() == 0 && mem.read64(ctx.rdi()) != 0);
    ps4::runtime::orbis::scePthreadMutexUnlock(ctx, mem);
    assert(ctx.rax() == 0);
    ps4::runtime::orbis::scePthreadMutexDestroy(ctx, mem);
    assert(ctx.rax() == 0);
    const uint64_t runtime_error_object = 0x00400600;
    mem.write_bytes(runtime_error_object + 0x10, "guest error", 12);
    mem.write64(runtime_error_object + 0x20, 11);
    mem.write64(runtime_error_object + 0x28, 15);
    ctx.rdi() = runtime_error_object;
    ps4::runtime::orbis::scec_ios_base_failure_destructor(ctx, mem);
    assert(mem.read64(runtime_error_object + 0x20) == 0);
    assert(mem.read64(runtime_error_object + 0x28) == 15);
    ps4::runtime::MemorySpace category_mem(16 * 1024 * 1024, 0x00400000);
    ps4::runtime::CpuContext category_ctx{};
    ps4::runtime::orbis::scec_iostream_category(category_ctx, category_mem);
    const uint64_t category = category_ctx.rax();
    ps4::runtime::orbis::scec_iostream_category(category_ctx, category_mem);
    assert(category != 0 && category_ctx.rax() == category);
    const uint64_t category_vtable = category_mem.read64(category);
    const uint64_t name_fn_addr = category_mem.read64(category_vtable + 32);
    const auto name_fn = ps4::runtime::SyncManager::instance().find_function(name_fn_addr);
    assert(name_fn != nullptr);
    category_ctx.rdi() = category;
    name_fn(category_ctx, category_mem);
    assert(category_mem.read64(category) == category_vtable);
    assert(category_ctx.rax() != 0);
    char category_name[9]{};
    category_mem.read_bytes(category_ctx.rax(), category_name, sizeof(category_name));
    assert(std::string(category_name) == "iostream");
    const uint64_t message_fn_addr = category_mem.read64(category_vtable + 40);
    const auto message_fn = ps4::runtime::SyncManager::instance().find_function(message_fn_addr);
    assert(message_fn != nullptr);
    const uint64_t message_out = ps4::runtime::HeapAllocator::instance().alloc(category_mem, 40, 8);
    category_ctx.rdi() = message_out;
    category_ctx.rsi() = category;
    category_ctx.rdx() = 2;
    message_fn(category_ctx, category_mem);
    assert(category_mem.read64(message_out + 24) > 0);
    ctx.xmm[0].f64[0] = 1.5707963267948966;
    ps4::runtime::orbis::scec_sin(ctx, mem);
    assert(std::abs(ctx.xmm[0].f64[0] - 1.0) < 1e-12);
    ctx.xmm[0].f64[0] = 3.0;
    ctx.xmm[1].f64[0] = 2.0;
    ps4::runtime::orbis::scec_pow(ctx, mem);
    assert(ctx.xmm[0].f64[0] == 9.0);
    ctx.xmm[0].f64[0] = 1.0;
    ctx.rdi() = 3;
    ps4::runtime::orbis::scec_ldexp(ctx, mem);
    assert(ctx.xmm[0].f64[0] == 8.0);
    ctx.xmm[0].f32[0] = 3.0f;
    ps4::runtime::orbis::scec_exp2f(ctx, mem);
    assert(ctx.xmm[0].f32[0] == 8.0f);
    ctx.rsp() = 0x00400000 + 512 * 1024;
    mem.write_bytes(0x00400200, "OrbisOS", 8);
    ctx.rdi() = 0x00400200;
    ps4::runtime::orbis::scec_strlen(ctx, mem);
    assert(ctx.rax() == 7);

    ctx.rdi() = 0x00400300;
    ps4::runtime::orbis::sceUserServiceGetInitialUser(ctx, mem);
    assert(ctx.rax() == 0);
    uint32_t user_id = 0;
    mem.read_bytes(0x00400300, &user_id, sizeof(user_id));
    assert(user_id == 1);

    // 4. Test Dynamic ELF64 (.prx/.sprx) PT_DYNAMIC & SHT_RELA relocations
    {
        // Build a minimal dynamic ELF64 with 1 PT_LOAD, 1 PT_DYNAMIC, .strtab, .dynsym, .rela
        const char strtab_data[] = "\0libScePad.sprx\0scePadInit\0";
        const size_t strtab_sz = sizeof(strtab_data);

        const uint64_t base_vaddr = 0x00400000;
        const size_t ph_count = 2;
        const size_t hdr_area = sizeof(ps4::loader::Elf64_Ehdr) + ph_count * sizeof(ps4::loader::Elf64_Phdr);

        // Layout inside single PT_LOAD: [strtab][dyn_table][dynsym][rela]
        const size_t strtab_off = hdr_area;
        const size_t dyn_off    = strtab_off + strtab_sz;
        const size_t dyn_sz     = 3 * sizeof(ps4::loader::Elf64_Dyn);
        const size_t dynsym_off = dyn_off + dyn_sz;
        const size_t dynsym_sz  = 2 * sizeof(ps4::loader::Elf64_Sym);
        const size_t rela_off   = dynsym_off + dynsym_sz;
        const size_t rela_sz    = 2 * sizeof(ps4::loader::Elf64_Rela);
        const size_t shdrs_off  = rela_off + rela_sz;
        const size_t total_sz   = shdrs_off + 4 * sizeof(ps4::loader::Elf64_Shdr);

        std::vector<uint8_t> dyn_elf(total_sz, 0);

        ps4::loader::Elf64_Ehdr eh{};
        eh.e_ident[0] = 0x7F; eh.e_ident[1] = 'E'; eh.e_ident[2] = 'L'; eh.e_ident[3] = 'F';
        eh.e_ident[4] = ps4::loader::ELFCLASS64; eh.e_ident[5] = 1; eh.e_ident[6] = 1;
        eh.e_type = ps4::loader::ET_SCE_DYNAMIC;
        eh.e_machine = ps4::loader::EM_X86_64;
        eh.e_version = 1;
        eh.e_entry = base_vaddr + hdr_area;
        eh.e_phoff = sizeof(ps4::loader::Elf64_Ehdr);
        eh.e_shoff = shdrs_off;
        eh.e_ehsize = sizeof(ps4::loader::Elf64_Ehdr);
        eh.e_phentsize = sizeof(ps4::loader::Elf64_Phdr);
        eh.e_phnum = ph_count;
        eh.e_shentsize = sizeof(ps4::loader::Elf64_Shdr);
        eh.e_shnum = 4;
        std::memcpy(dyn_elf.data(), &eh, sizeof(eh));

        ps4::loader::Elf64_Phdr ph_load{};
        ph_load.p_type = ps4::loader::PT_LOAD;
        ph_load.p_flags = ps4::loader::PF_R | ps4::loader::PF_X;
        ph_load.p_offset = hdr_area;
        ph_load.p_vaddr = base_vaddr + hdr_area;
        ph_load.p_filesz = shdrs_off - hdr_area;
        ph_load.p_memsz = shdrs_off - hdr_area;
        std::memcpy(dyn_elf.data() + sizeof(eh), &ph_load, sizeof(ph_load));

        ps4::loader::Elf64_Phdr ph_dyn{};
        ph_dyn.p_type = ps4::loader::PT_DYNAMIC;
        ph_dyn.p_offset = dyn_off;
        ph_dyn.p_vaddr = base_vaddr + dyn_off;
        ph_dyn.p_filesz = dyn_sz;
        ph_dyn.p_memsz = dyn_sz;
        std::memcpy(dyn_elf.data() + sizeof(eh) + sizeof(ph_load), &ph_dyn, sizeof(ph_dyn));

        std::memcpy(dyn_elf.data() + strtab_off, strtab_data, strtab_sz);

        ps4::loader::Elf64_Dyn dyns[3] = {
            {ps4::loader::DT_STRTAB, base_vaddr + strtab_off},
            {ps4::loader::DT_NEEDED, 1}, // "libScePad.sprx"
            {ps4::loader::DT_NULL,   0}
        };
        std::memcpy(dyn_elf.data() + dyn_off, dyns, sizeof(dyns));

        ps4::loader::Elf64_Sym syms[2]{};
        syms[1].st_name = 16; // "scePadInit"
        std::memcpy(dyn_elf.data() + dynsym_off, syms, sizeof(syms));

        ps4::loader::Elf64_Rela relas[2] = {
            {0x00401000, ps4::loader::R_X86_64_RELATIVE, 0x1234},
            {0x00401008, (1ULL << 32) | ps4::loader::R_X86_64_JUMP_SLOT, 0}
        };
        std::memcpy(dyn_elf.data() + rela_off, relas, sizeof(relas));

        ps4::loader::Elf64_Shdr shs[4]{};
        shs[1].sh_type = ps4::loader::SHT_STRTAB; shs[1].sh_offset = strtab_off; shs[1].sh_size = strtab_sz;
        shs[2].sh_type = ps4::loader::SHT_DYNSYM; shs[2].sh_offset = dynsym_off; shs[2].sh_size = dynsym_sz;
        shs[2].sh_entsize = sizeof(ps4::loader::Elf64_Sym); shs[2].sh_link = 1;
        shs[3].sh_type = ps4::loader::SHT_RELA;   shs[3].sh_offset = rela_off;   shs[3].sh_size = rela_sz;
        shs[3].sh_entsize = sizeof(ps4::loader::Elf64_Rela); shs[3].sh_link = 2;
        std::memcpy(dyn_elf.data() + shdrs_off, shs, sizeof(shs));

        const auto dbin = ps4::loader::BinaryLoader::load_from_bytes(dyn_elf, "test_module.prx");
        assert(dbin.elf_type == ps4::loader::ET_SCE_DYNAMIC);
        assert(dbin.dynamic_info.needed_modules.size() == 1);
        assert(dbin.dynamic_info.needed_modules[0] == "libScePad.sprx");
        assert(dbin.relocations.size() == 2);
        assert(dbin.relocations[0].type == ps4::loader::R_X86_64_RELATIVE);
        assert(dbin.relocations[1].type == ps4::loader::R_X86_64_JUMP_SLOT);
        assert(dbin.relocations[1].symbol_name == "scePadInit");
    }

    // 5. Test multi-segment PS4 SELF parsing via SelfHeader + SelfEntry table
    {
        const uint8_t seg0_code[] = { 0xB8, 0x07, 0x00, 0x00, 0x00, 0xC3 }; // mov eax, 7; ret
        const char    seg1_data[] = "PS4_SELF_RODATA";

        const size_t self_hdr_sz = sizeof(ps4::loader::SelfHeader);
        const size_t self_ent_sz = 2 * sizeof(ps4::loader::SelfEntry);
        const size_t elf_off     = self_hdr_sz + self_ent_sz;
        const size_t ph_off      = sizeof(ps4::loader::Elf64_Ehdr);
        const size_t seg0_off    = elf_off + ph_off + 2 * sizeof(ps4::loader::Elf64_Phdr);
        const size_t seg1_off    = seg0_off + sizeof(seg0_code);
        const size_t total_sz    = seg1_off + sizeof(seg1_data);

        std::vector<uint8_t> self_buf(total_sz, 0);

        ps4::loader::SelfHeader sh{};
        sh.magic = ps4::loader::PS4_SELF_MAGIC;
        sh.version = 1;
        sh.num_entries = 2;
        sh.header_size = static_cast<uint16_t>(elf_off);
        std::memcpy(self_buf.data(), &sh, sizeof(sh));

        ps4::loader::SelfEntry ses[2]{};
        // Entry 0 -> segment_index = 0, has_blocks = 1 (0x800)
        ses[0].flags = 0x800ULL | (0ULL << 20);
        ses[0].offset = seg0_off;
        ses[0].compressed_size = sizeof(seg0_code);
        ses[0].uncompressed_size = sizeof(seg0_code);
        // Entry 1 -> segment_index = 1, has_blocks = 1 (0x800)
        ses[1].flags = 0x800ULL | (1ULL << 20);
        ses[1].offset = seg1_off;
        ses[1].compressed_size = sizeof(seg1_data);
        ses[1].uncompressed_size = sizeof(seg1_data);
        std::memcpy(self_buf.data() + self_hdr_sz, ses, sizeof(ses));

        ps4::loader::Elf64_Ehdr eh{};
        eh.e_ident[0] = 0x7F; eh.e_ident[1] = 'E'; eh.e_ident[2] = 'L'; eh.e_ident[3] = 'F';
        eh.e_ident[4] = ps4::loader::ELFCLASS64; eh.e_ident[5] = 1; eh.e_ident[6] = 1;
        eh.e_type = ps4::loader::ET_SCE_EXEC;
        eh.e_machine = ps4::loader::EM_X86_64;
        eh.e_version = 1;
        eh.e_entry = 0x00400000;
        eh.e_phoff = ph_off;
        eh.e_ehsize = sizeof(ps4::loader::Elf64_Ehdr);
        eh.e_phentsize = sizeof(ps4::loader::Elf64_Phdr);
        eh.e_phnum = 2;
        std::memcpy(self_buf.data() + elf_off, &eh, sizeof(eh));

        ps4::loader::Elf64_Phdr phs[2]{};
        phs[0].p_type = ps4::loader::PT_LOAD; phs[0].p_flags = ps4::loader::PF_R | ps4::loader::PF_X;
        phs[0].p_vaddr = 0x00400000; phs[0].p_filesz = sizeof(seg0_code); phs[0].p_memsz = sizeof(seg0_code);
        phs[1].p_type = ps4::loader::PT_LOAD; phs[1].p_flags = ps4::loader::PF_R;
        phs[1].p_vaddr = 0x00401000; phs[1].p_filesz = sizeof(seg1_data); phs[1].p_memsz = sizeof(seg1_data);
        std::memcpy(self_buf.data() + elf_off + ph_off, phs, sizeof(phs));

        std::memcpy(self_buf.data() + seg0_off, seg0_code, sizeof(seg0_code));
        std::memcpy(self_buf.data() + seg1_off, seg1_data, sizeof(seg1_data));

        const auto sbin = ps4::loader::BinaryLoader::load_from_bytes(self_buf, "eboot.bin");
        assert(sbin.is_self);
        assert(sbin.segments.size() == 2);
        const auto ro = sbin.read_vaddr(0x00401000, 15);
        assert(std::string(ro.begin(), ro.end()) == "PS4_SELF_RODATA");
    }

    // 6. Test Meta 10 x86-64 instructions: imul, shl, shr, sar, and, or
    {
        const uint8_t alu_code[] = {
            0x48, 0x0F, 0xAF, 0xC1, // imul rax, rcx
            0x48, 0x6B, 0xC1, 0x03, // imul rax, rcx, 3
            0x48, 0xC1, 0xE0, 0x02, // shl rax, 2
            0x48, 0xC1, 0xE8, 0x01, // shr rax, 1
            0x48, 0xC1, 0xF8, 0x01, // sar rax, 1
            0x48, 0x83, 0xE0, 0x0F, // and rax, 0x0F
            0x48, 0x83, 0xC8, 0x10, // or  rax, 0x10
            0xC3                    // ret
        };
        const auto alu_fn = ps4::lifter::X86Lifter::lift_function(
            "test_alu", alu_code, sizeof(alu_code), 0x00400000);
        assert(alu_fn.insns.size() == 8);
        assert(alu_fn.insns[0].kind == ps4::lifter::OpKind::ImulRegReg);
        assert(alu_fn.insns[1].kind == ps4::lifter::OpKind::ImulRegRegImm);
        assert(alu_fn.insns[2].kind == ps4::lifter::OpKind::ShlRegImm);
        assert(alu_fn.insns[3].kind == ps4::lifter::OpKind::ShrRegImm);
        assert(alu_fn.insns[4].kind == ps4::lifter::OpKind::SarRegImm);
        assert(alu_fn.insns[5].kind == ps4::lifter::OpKind::AndRegImm32);
        assert(alu_fn.insns[6].kind == ps4::lifter::OpKind::OrRegImm32);
        assert(alu_fn.insns[7].kind == ps4::lifter::OpKind::Ret);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(alu_fn, {});
        assert(emitted.find("<<= 2;") != std::string::npos);
        assert(emitted.find(">>= 1;") != std::string::npos);
        assert(emitted.find("* static_cast<uint64_t>(3LL)") != std::string::npos);
    }

    {
        const uint8_t branch_code[] = {0x75, 0x02, 0x90, 0x90, 0xC3};
        const std::unordered_set<uint64_t> function_starts = {0x1000, 0x1002, 0x1004};
        const auto blocks = ps4::lifter::X86Lifter::recover_basic_blocks(
            branch_code, sizeof(branch_code), 0x1000, 64, nullptr, &function_starts);
        bool found_fallthrough = false;
        for (const auto& block : blocks) {
            for (const auto& insn : block.insns) {
                found_fallthrough = found_fallthrough || insn.address == 0x1002;
            }
        }
        assert(found_fallthrough);
    }

    // 7. Teste da Meta 17: recuperação de múltiplos blocos básicos com ret intermediário
    {
        const uint8_t cfg_code[] = {
            0x83, 0xF8, 0x00,             // cmp eax, 0
            0x74, 0x01,                   // je +1 (pula o primeiro ret)
            0xC3,                         // ret (retorno antecipado)
            0xB8, 0x63, 0x00, 0x00, 0x00, // mov eax, 99
            0xC3                          // ret
        };
        const auto blocks = ps4::lifter::X86Lifter::recover_basic_blocks(
            cfg_code, sizeof(cfg_code), 0x00400000);
        assert(blocks.size() == 3);

        const auto cfg_fn = ps4::lifter::X86Lifter::lift_function(
            "test_multi_ret", cfg_code, sizeof(cfg_code), 0x00400000);
        assert(cfg_fn.insns.size() == 5);
        assert(cfg_fn.insns[3].kind == ps4::lifter::OpKind::MovRegImm32);
        assert(cfg_fn.insns[3].imm == 99);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(cfg_fn, {});
        assert(emitted.find("if (ctx.zf) goto loc_400006;") != std::string::npos);
        assert(emitted.find("loc_400006:") != std::string::npos);
        assert(emitted.find("99ULL;") != std::string::npos);
    }

    // Meta 167: alvos de branch além do limite anterior de 512 instruções são recuperados.
    {
        std::vector<uint8_t> code(6 + 600 + 1, 0x90);
        code[0] = 0x0F; code[1] = 0x84;
        const int32_t displacement = 600;
        std::memcpy(code.data() + 2, &displacement, sizeof(displacement));
        code[6 + 600] = 0xC3;
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "branch_over_old_limit", code.data(), code.size(), 0x00400000);
        const uint64_t target = 0x00400000 + 6 + 600;
        assert(std::any_of(fn.insns.begin(), fn.insns.end(), [target](const auto& insn) {
            return insn.address == target;
        }));
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("loc_40025e:") != std::string::npos);
    }

    // 8. Teste da Meta 18: resolução de jump table em .rodata e emissão switch/goto
    {
        ps4::loader::Ps4Binary jbin;
        jbin.entry_point = 0x00400000;

        ps4::loader::LoadedSegment code_seg;
        code_seg.type = ps4::loader::PT_LOAD;
        code_seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        code_seg.vaddr = 0x00400000;
        code_seg.memsz = 0x100;
        // 0x400000: jmp rax (FF E0) | 0x400002: mov eax, 1; ret | 0x400008: mov eax, 2; ret
        code_seg.data = {
            0xFF, 0xE0,                         // 0x400000: jmp rax
            0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3, // 0x400002: mov eax, 1; ret
            0xB8, 0x02, 0x00, 0x00, 0x00, 0xC3  // 0x400008: mov eax, 2; ret
        };

        ps4::loader::LoadedSegment ro_seg;
        ro_seg.type = ps4::loader::PT_LOAD;
        ro_seg.flags = ps4::loader::PF_R;
        ro_seg.vaddr = 0x00401000;
        ro_seg.memsz = 16;
        ro_seg.data.resize(16, 0);
        const uint64_t t0 = 0x00400002ULL;
        const uint64_t t1 = 0x00400008ULL;
        std::memcpy(ro_seg.data.data() + 0, &t0, sizeof(t0));
        std::memcpy(ro_seg.data.data() + 8, &t1, sizeof(t1));

        jbin.segments.push_back(std::move(code_seg));
        jbin.segments.push_back(std::move(ro_seg));

        const auto jt = ps4::lifter::X86Lifter::resolve_jump_table(jbin, 0x00400000, 0x00401000);
        assert(jt.targets.size() == 2);
        assert(jt.targets[0] == 0x00400002ULL);
        assert(jt.targets[1] == 0x00400008ULL);

        ps4::lifter::LiftedFunction jfn;
        jfn.name = "test_switch";
        jfn.start_addr = 0x00400000;
        jfn.jump_tables.push_back(jt);
        jfn.insns.push_back(ps4::lifter::X86Lifter::decode_one(jbin.segments[0].data.data(), 2, 0x00400000));
        jfn.insns.push_back(ps4::lifter::X86Lifter::decode_one(jbin.segments[0].data.data() + 2, 5, 0x00400002));
        jfn.insns.push_back(ps4::lifter::X86Lifter::decode_one(jbin.segments[0].data.data() + 7, 1, 0x00400007));
        jfn.insns.push_back(ps4::lifter::X86Lifter::decode_one(jbin.segments[0].data.data() + 8, 5, 0x00400008));
        jfn.insns.push_back(ps4::lifter::X86Lifter::decode_one(jbin.segments[0].data.data() + 13, 1, 0x0040000D));

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(jfn, {});
        assert(emitted.find("switch (ctx.regs[0])") != std::string::npos);
        assert(emitted.find("goto loc_400002;") != std::string::npos);
        assert(emitted.find("goto loc_400008;") != std::string::npos);
    }

    // 9. Teste da Meta 19: call [rip+disp32] (GOT/PLT) ligado a stub Orbis HLE
    {
        ps4::loader::Ps4Binary gbin;
        gbin.source_path = "got_plt_test.elf";
        gbin.entry_point = 0x00400000;

        ps4::loader::LoadedSegment code_seg;
        code_seg.type = ps4::loader::PT_LOAD;
        code_seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        code_seg.vaddr = 0x00400000;
        code_seg.memsz = 0x20;
        // 0x400000: call qword ptr [rip + 0x0FFA] -> 0x400006 + 0x0FFA = 0x401000; ret
        code_seg.data = {
            0xFF, 0x15, 0xFA, 0x0F, 0x00, 0x00, // call [rip+0x0FFA] -> 0x401000
            0xC3                                // ret
        };
        gbin.segments.push_back(std::move(code_seg));

        ps4::loader::RelocationEntry rel;
        rel.offset = 0x00401000;
        rel.type = ps4::loader::R_X86_64_JUMP_SLOT;
        rel.symbol_name = "hv1luiJ5668#libScePad#libScePad"; // scePadInit
        gbin.relocations.push_back(rel);
        auto missing = rel;
        missing.offset = 0x00401008;
        missing.symbol_name = "unknownNID#lib#mod";
        gbin.relocations.push_back(missing);
        auto guard = rel;
        guard.offset = 0x00401010;
        guard.type = ps4::loader::R_X86_64_GLOB_DAT;
        guard.symbol_name = "f7uOxY9mM1U#k#N";
        gbin.relocations.push_back(guard);

        const auto gfuncs = ps4::lifter::X86Lifter::lift_program(gbin);
        assert(gfuncs.size() == 1);
        assert(gfuncs[0].insns[0].kind == ps4::lifter::OpKind::CallRipRelMem);
        assert(gfuncs[0].insns[0].target_addr == 0x00401000ULL);

        const std::string got_out = (std::filesystem::temp_directory_path() / "ps4_got_test_out").string();
        ps4::emitter::CppEmitter::emit_project(gbin, gfuncs, resolver, got_out);
        std::ifstream g_ifs(std::filesystem::path(got_out) / "recompiled_main.cpp");
        std::ostringstream g_ss;
        g_ss << g_ifs.rdbuf();
        g_ifs.close();
        std::filesystem::remove_all(got_out);
        assert(g_ss.str().find("ps4::runtime::orbis::scePadInit(ctx, mem);") != std::string::npos);
        assert(g_ss.str().find("Unresolved import unknownNID#lib#mod at 0x401008") != std::string::npos);
        assert(g_ss.str().find("arg0[0]=") != std::string::npos);
        assert(g_ss.str().find("ctx.rdi()") != std::string::npos);
        assert(g_ss.str().find("mem.write64(0x401010ULL") != std::string::npos);
    }

    // Meta 351: a defined module export with a known NID must keep its C++ body,
    // instead of being overwritten by the HLE mapping for that NID.
    {
        ps4::loader::Ps4Binary linked;
        linked.entry_point = 0x00400000;
        ps4::loader::LoadedSegment caller;
        caller.type = ps4::loader::PT_LOAD;
        caller.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        caller.vaddr = 0x00400000;
        caller.memsz = 6;
        // call 0x401000
        caller.data = {0xE8, 0xFB, 0x0F, 0x00, 0x00, 0xC3};
        linked.segments.push_back(std::move(caller));
        ps4::loader::LoadedSegment export_code;
        export_code.type = ps4::loader::PT_LOAD;
        export_code.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        export_code.vaddr = 0x00401000;
        export_code.memsz = 1;
        export_code.data = {0xC3};
        linked.segments.push_back(std::move(export_code));
        ps4::loader::LoadedSymbol export_symbol;
        export_symbol.name = "sqWytnhYdEg#o#n";
        export_symbol.address = 0x00401000;
        export_symbol.is_imported = false;
        linked.symbols.push_back(export_symbol);

        const auto linked_functions = ps4::lifter::X86Lifter::lift_program(linked);
        const auto linked_out = (std::filesystem::temp_directory_path() / "ps4_linked_export_test").string();
        ps4::emitter::CppEmitter::emit_project(linked, linked_functions, resolver, linked_out);
        std::ostringstream linked_ss;
        for (const auto& entry : std::filesystem::directory_iterator(linked_out)) {
            if (entry.path().extension() != ".cpp") continue;
            std::ifstream linked_ifs(entry.path());
            linked_ss << linked_ifs.rdbuf();
        }
        assert(linked_ss.str().find("fn_sqWytnhYdEg_o_n_sub_401000(ctx, mem);") != std::string::npos);
        assert(linked_ss.str().find("scec_ios_base_init(ctx, mem);") == std::string::npos);
        std::filesystem::remove_all(linked_out);
    }

    // 10. Teste da Meta 20: relatório de cobertura de instruções e NIDs
    {
        ps4::loader::Ps4Binary cbin;
        cbin.entry_point = 0x00400000;
        cbin.dynamic_info.needed_modules.resize(35);
        cbin.dynamic_info.needed_modules[34] = "libc.prx";
        cbin.dynamic_info.import_module_names[35] = "libc";
        cbin.dynamic_info.import_library_names[35] = "libc.prx";
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x00400000;
        seg.memsz = 16;
        // 3 instruções válidas (nop, mov eax 1, ret) + 1 desconhecida (0xF4 hlt)
        seg.data = { 0x90, 0xF4, 0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3 };
        cbin.segments.push_back(std::move(seg));

        ps4::loader::LoadedSymbol s1;
        s1.name = "scePadInit"; s1.is_imported = true;
        ps4::loader::LoadedSymbol s2;
        s2.name = "unknownNid123"; s2.is_imported = true;
        ps4::loader::LoadedSymbol s3;
        s3.name = "unknownContextNid#j#j"; s3.is_imported = true; s3.parse_import_context();
        cbin.symbols.push_back(s1);
        cbin.symbols.push_back(s2);
        cbin.symbols.push_back(s3);

        const auto rep = ps4::lifter::X86Lifter::analyze_coverage(cbin, resolver);
        assert(rep.function_count == 1);
        assert(rep.total_insns == 4);
        assert(rep.decoded_insns == 3);
        assert(rep.unknown_insns == 1);
        assert(rep.unknown_opcode_counts.size() == 1);
        assert(rep.unknown_opcode_counts[0].first == 0xF4 && rep.unknown_opcode_counts[0].second == 1);
        assert(rep.insn_coverage_percent() == 75.0);
        assert(rep.imported_symbols == 3);
        assert(rep.imports_with_context == 1);
        assert(rep.resolved_nids == 1);
        assert(rep.missing_nids.size() == 2 && rep.missing_nids[0] == "unknownNid123");
        assert(rep.nid_contexts.size() == 1);
        assert(rep.nid_contexts[0].module_index == s3.import_module_index);
        assert(rep.nid_contexts[0].library_index == s3.import_library_index);
        assert(rep.nid_contexts[0].unresolved == 1 && rep.nid_contexts[0].imports == 1);
        assert(rep.nid_contexts[0].module_name == "libc");
        assert(rep.nid_contexts[0].library_name == "libc.prx");
    }

    // Meta 95: distribuição das extensões ModRM das instruções FF desconhecidas.
    {
        ps4::loader::Ps4Binary cbin;
        cbin.entry_point = 0x500000;
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x500000;
        seg.memsz = 5;
        seg.data = {0xFF, 0xD8, 0xFF, 0xE8, 0xC3}; // /3, /5 e ret
        cbin.segments.push_back(std::move(seg));
        const auto rep = ps4::lifter::X86Lifter::analyze_coverage(cbin, resolver);
        assert(rep.unknown_ff_extensions.size() >= 2);
        assert((rep.unknown_ff_extensions[0] == std::make_pair<uint8_t, size_t>(3, 1)));
        assert((rep.unknown_ff_extensions[1] == std::make_pair<uint8_t, size_t>(5, 1)));
    }

    // Meta 97: byte seguinte ao prefixo 0x66 nas instruções não decodificadas.
    {
        ps4::loader::Ps4Binary cbin;
        cbin.entry_point = 0x510000;
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x510000;
        seg.memsz = 7;
        seg.data = {0x66, 0x0F, 0x3A, 0xC0, 0xC1, 0x01, 0xC3};
        cbin.segments.push_back(std::move(seg));
        const auto rep = ps4::lifter::X86Lifter::analyze_coverage(cbin, resolver);
        assert(!rep.unknown_66_next_bytes.empty());
        assert((rep.unknown_66_next_bytes[0] == std::make_pair<uint8_t, size_t>(0x0F, 1)));
    }

    // Meta 98: prefixos CS/SS/DS/ES são ignorados em modo x86-64.
    {
        const uint8_t segment_nop[] = {0x2E, 0x90, 0xC3};
        const auto nop = ps4::lifter::X86Lifter::lift_function("segment_nop", segment_nop, sizeof(segment_nop), 0x400000);
        assert(nop.insns.size() == 2 && nop.insns[0].kind == ps4::lifter::OpKind::Nop);
        assert(nop.insns[0].length == 2);

        const uint8_t combined_prefix[] = {0x66, 0x2E, 0x0F, 0x58, 0xC0, 0xC3};
        const auto sse = ps4::lifter::X86Lifter::lift_function("segment_sse", combined_prefix, sizeof(combined_prefix), 0x400000);
        assert(sse.insns.size() == 2 && sse.insns[0].kind == ps4::lifter::OpKind::Vec128DoubleReg);
        assert(sse.insns[0].length == 5);
    }

    // Meta 99: segundo byte das instruções desconhecidas 0x0F.
    {
        ps4::loader::Ps4Binary cbin;
        cbin.entry_point = 0x520000;
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x520000;
        seg.memsz = 4;
        seg.data = {0x0F, 0x3A, 0xC0, 0xC3};
        cbin.segments.push_back(std::move(seg));
        const auto rep = ps4::lifter::X86Lifter::analyze_coverage(cbin, resolver);
        assert(!rep.unknown_0f_next_bytes.empty());
        assert((rep.unknown_0f_next_bytes[0] == std::make_pair<uint8_t, size_t>(0x3A, 1)));

        ps4::loader::Ps4Binary three_byte_bin;
        three_byte_bin.entry_point = 0x530000;
        ps4::loader::LoadedSegment three_byte_seg;
        three_byte_seg.type = ps4::loader::PT_LOAD;
        three_byte_seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        three_byte_seg.vaddr = 0x530000;
        three_byte_seg.memsz = 4;
        three_byte_seg.data = {0x0F, 0x38, 0x04, 0xC3};
        three_byte_bin.segments.push_back(std::move(three_byte_seg));
        const auto three_byte_rep = ps4::lifter::X86Lifter::analyze_coverage(three_byte_bin, resolver);
        assert(!three_byte_rep.unknown_0f38_next_bytes.empty());
        assert((three_byte_rep.unknown_0f38_next_bytes[0] == std::make_pair<uint8_t, size_t>(0x04, 1)));
    }

    // Meta 229: ciclo de vida FIOS e resolução do NID de inicialização.
    {
        assert(resolver.resolve_symbol("wAKZ-det+yo#O#P")->hle_stub_name == "ps4::runtime::orbis::sceFiosInitialize");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x10000);
        ps4::runtime::orbis::sceFiosTerminate(ctx, mem);
        ps4::runtime::orbis::sceFiosIsInitialized(ctx, mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::sceFiosInitialize(ctx, mem);
        ps4::runtime::orbis::sceFiosIsInitialized(ctx, mem);
        assert(ctx.rax() == 1);
        ps4::runtime::orbis::sceFiosTerminate(ctx, mem);
    }

    // Meta 257: libkernel sceKernelIsNeoMode.
    {
        const auto resolved = resolver.resolve_symbol("WslcK1FQcGI#p#n");
        assert(resolved.has_value());
        assert(resolved->symbol_name == "sceKernelIsNeoMode");
        assert(resolved->hle_stub_name == "ps4::runtime::orbis::sceKernelIsNeoMode");
    }

    // Meta 232: semáforos pthread e VANDPS de memória.
    {
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem;
        ctx.rdi() = 0x400100; ctx.rsi() = 0; ctx.rdx() = 1;
        ps4::runtime::orbis::scePthreadSemInit(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400100));
        ps4::runtime::orbis::scePthreadSemTrywait(ctx, mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::scePthreadSemTrywait(ctx, mem);
        assert(ctx.rax() == 0x80020023);
        ps4::runtime::orbis::scePthreadSemPost(ctx, mem);
        ps4::runtime::orbis::scePthreadSemWait(ctx, mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::scePthreadSemDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400100) == 0);
        const uint8_t code[] = {0xC5, 0xE0, 0x54, 0x9D, 0x60, 0xFF, 0xFF, 0xFF, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vandps", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBitwise3OpMem);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].index_reg == 3 && fn.insns[0].mem_disp == -160);
    }

    // Meta 256: VANDPS com operando relativo a RIP preserva o alvo e a instrução seguinte.
    {
        const uint8_t code[] = {0xC5, 0xF0, 0x54, 0x1D, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vandps_rip", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBitwise3OpRipRel);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].index_reg == 1);
        assert(fn.insns[0].target_addr == 0x1018 && fn.insns[0].length == 8);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x1018ULL, b, 16)") != std::string::npos);
        assert(emitted.find("a.u64[i] & b[i]") != std::string::npos);
        assert(emitted.find("ctx.xmm[3].u64[i] = a.u64[i]") != std::string::npos);
    }

    // Meta 231: protocolo preservado ao alterar o tipo e VSQRTPS.
    {
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem;
        ctx.rdi() = 0x400100;
        ps4::runtime::orbis::scePthreadMutexattrInit(ctx, mem);
        ctx.rsi() = 1;
        ps4::runtime::orbis::scePthreadMutexattrSetprotocol(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rsi() = 2;
        ps4::runtime::orbis::scePthreadMutexattrSettype(ctx, mem);
        ctx.rsi() = 0x400110;
        ps4::runtime::orbis::scePthreadMutexattrGetprotocol(ctx, mem);
        assert(mem.read32(0x400110) == 1);
        ps4::runtime::orbis::scePthreadMutexattrDestroy(ctx, mem);
        const uint8_t code[] = {0xC5, 0xF8, 0x51, 0xDB, 0xC5, 0xFC, 0x51, 0xC1, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("sqrtps", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexSqrtpsReg);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexSqrtpsReg && fn.insns[1].is_64bit);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("std::sqrt(high.f32[i])") != std::string::npos);
    }

    // Meta 230: atributos de mutex e VMOVLHPS.
    {
        assert(resolver.resolve_symbol("F8bUHwAG284#p#n")->hle_stub_name == "ps4::runtime::orbis::scePthreadMutexattrInit");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x400100);
        ctx.rdi() = 0x400100;
        ps4::runtime::orbis::scePthreadMutexattrInit(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400100) != 0);
        ctx.rsi() = 2;
        ps4::runtime::orbis::scePthreadMutexattrSettype(ctx, mem);
        ctx.rsi() = 0x400110;
        ps4::runtime::orbis::scePthreadMutexattrGettype(ctx, mem);
        assert(mem.read32(0x400110) == 2);
        ps4::runtime::orbis::scePthreadMutexattrDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400100) == 0);
        const uint8_t code[] = {0xC5, 0xE0, 0x16, 0xDD, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("movlhps", code, sizeof(code), 0x400100);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexMovlhpsReg);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].index_reg == 3 && fn.insns[0].src_reg == 5);
    }

    // Meta 287-290: ciclo de vida e configuração de ScePthreadAttr.
    {
        const auto attr_init = resolver.resolve_nid("nsYoNRywwNg", ps4::loader::SdkProfile::OrbisPS4);
        assert(attr_init.has_value());
        assert(attr_init->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrInit");
        const auto attr_set_stack = resolver.resolve_nid("UTXzJbWhhTE", ps4::loader::SdkProfile::OrbisPS4);
        assert(attr_set_stack.has_value());
        assert(attr_set_stack->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrSetstacksize");
        const auto attr_set_sched = resolver.resolve_nid("DzES9hQF4f4", ps4::loader::SdkProfile::OrbisPS4);
        assert(attr_set_sched.has_value());
        assert(attr_set_sched->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrSetschedparam");
        const auto attr_destroy = resolver.resolve_nid("62KCwEMmzcM", ps4::loader::SdkProfile::OrbisPS4);
        assert(attr_destroy.has_value());
        assert(attr_destroy->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrDestroy");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x1000000);
        ctx.rdi() = 0x400100;
        ps4::runtime::orbis::scePthreadAttrInit(ctx, mem);
        const uint64_t attr = mem.read64(0x400100);
        assert(ctx.rax() == 0 && attr != 0);
        assert(ps4::runtime::HeapAllocator::instance().owns(attr));
        assert(mem.read64(attr) == 0 && mem.read64(attr + 0x38) == 0);
        ctx.rdi() = 0x400100;
        ctx.rsi() = 0x100000;
        ps4::runtime::orbis::scePthreadAttrSetstacksize(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(attr) == 0x100000);
        ctx.rsi() = 0x1000;
        ps4::runtime::orbis::scePthreadAttrSetstacksize(ctx, mem);
        assert(ctx.rax() == 22 && mem.read64(attr) == 0x100000);
        mem.write32(0x400200, 7);
        ctx.rdi() = 0x400100;
        ctx.rsi() = 0x400200;
        ps4::runtime::orbis::scePthreadAttrSetschedparam(ctx, mem);
        assert(ctx.rax() == 0 && mem.read32(attr + 8) == 7);
        ctx.rsi() = 0;
        ps4::runtime::orbis::scePthreadAttrSetschedparam(ctx, mem);
        assert(ctx.rax() == 22 && mem.read32(attr + 8) == 7);
        ps4::runtime::orbis::scePthreadAttrDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400100) == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scePthreadAttrInit(ctx, mem);
        assert(ctx.rax() == 22);
    }

    // Meta 476: inicialização de atributos para condition variables.
    {
        const auto condattr = resolver.resolve_nid("m5-2bsNfv7s", ps4::loader::SdkProfile::OrbisPS4);
        assert(condattr.has_value() && condattr->symbol_name == "scePthreadCondattrInit" &&
               condattr->hle_stub_name == "ps4::runtime::orbis::scePthreadCondattrInit");
        const auto condattr_destroy = resolver.resolve_nid("waPcxYiR3WA", ps4::loader::SdkProfile::OrbisPS4);
        assert(condattr_destroy.has_value() && condattr_destroy->symbol_name == "scePthreadCondattrDestroy" &&
               condattr_destroy->hle_stub_name == "ps4::runtime::orbis::scePthreadCondattrDestroy");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x1000000);
        ctx.rdi() = 0x400180;
        ps4::runtime::orbis::scePthreadCondattrInit(ctx, mem);
        const uint64_t attr = mem.read64(0x400180);
        assert(ctx.rax() == 0 && attr != 0 && ps4::runtime::HeapAllocator::instance().owns(attr));
        assert(mem.read64(attr) == 0);
        ps4::runtime::orbis::scePthreadCondattrDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400180) == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::scePthreadCondattrInit(ctx, mem);
        assert(ctx.rax() == 22);
    }

    // Meta 477: armazenamento de detach state em ScePthreadAttr.
    {
        const auto detach = resolver.resolve_nid("-Wreprtu0Qs", ps4::loader::SdkProfile::OrbisPS4);
        assert(detach.has_value() && detach->symbol_name == "scePthreadAttrSetdetachstate" &&
               detach->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrSetdetachstate");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x1000000);
        ctx.rdi() = 0x400240;
        ps4::runtime::orbis::scePthreadAttrInit(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rsi() = 1;
        ps4::runtime::orbis::scePthreadAttrSetdetachstate(ctx, mem);
        assert(ctx.rax() == 0 && mem.read32(mem.read64(0x400240) + 12) == 1);
        ctx.rsi() = 2;
        ps4::runtime::orbis::scePthreadAttrSetdetachstate(ctx, mem);
        assert(ctx.rax() == 22);
        ps4::runtime::orbis::scePthreadAttrDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400240) == 0);
    }

    // Meta 478: armazenamento do modo inheritsched em ScePthreadAttr.
    {
        const auto inherit = resolver.resolve_nid("eXbUSpEaTsA", ps4::loader::SdkProfile::OrbisPS4);
        assert(inherit.has_value() && inherit->symbol_name == "scePthreadAttrSetinheritsched" &&
               inherit->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrSetinheritsched");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x1000000);
        ctx.rdi() = 0x400280;
        ps4::runtime::orbis::scePthreadAttrInit(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rsi() = 1;
        ps4::runtime::orbis::scePthreadAttrSetinheritsched(ctx, mem);
        assert(ctx.rax() == 0 && mem.read32(mem.read64(0x400280) + 16) == 1);
        ctx.rsi() = 2;
        ps4::runtime::orbis::scePthreadAttrSetinheritsched(ctx, mem);
        assert(ctx.rax() == 22);
        ps4::runtime::orbis::scePthreadAttrDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400280) == 0);
    }

    // Meta 479: armazenamento da máscara de afinidade do atributo.
    {
        const auto affinity = resolver.resolve_nid("3qxgM4ezETA", ps4::loader::SdkProfile::OrbisPS4);
        assert(affinity.has_value() && affinity->symbol_name == "scePthreadAttrSetaffinity" &&
               affinity->hle_stub_name == "ps4::runtime::orbis::scePthreadAttrSetaffinity");
        ps4::runtime::CpuContext ctx;
        ps4::runtime::MemorySpace mem(0x1000000);
        ctx.rdi() = 0x4002A0;
        ps4::runtime::orbis::scePthreadAttrInit(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rsi() = 0x63;
        ps4::runtime::orbis::scePthreadAttrSetaffinity(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(mem.read64(0x4002A0) + 24) == 0x63);
        ctx.rsi() = 0x80;
        ps4::runtime::orbis::scePthreadAttrSetaffinity(ctx, mem);
        assert(ctx.rax() == 22);
        ps4::runtime::orbis::scePthreadAttrDestroy(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x4002A0) == 0);
    }

    // Meta 293: vsprintf consome a va_list guest e termina o buffer.
    {
        ps4::runtime::MemorySpace mem(0x1000, 0x400000);
        ps4::runtime::CpuContext ctx{};
        const uint64_t dst = 0x400100, format = 0x400200, ap = 0x400300;
        const uint64_t overflow = 0x400340, text = 0x400380;
        const char fmt[] = "%d:%s";
        const char word[] = "ok";
        mem.write_bytes(format, fmt, sizeof(fmt));
        mem.write_bytes(text, word, sizeof(word));
        mem.write64(ap, 48);
        mem.write64(ap + 8, overflow);
        mem.write64(ap + 16, 0x4003C0);
        mem.write64(overflow, 42);
        mem.write64(overflow + 8, text);
        ctx.rdi() = dst;
        ctx.rsi() = format;
        ctx.rdx() = ap;
        ps4::runtime::orbis::scec_vsprintf(ctx, mem);
        assert(ctx.rax() == 5);
        char output[6]{};
        mem.read_bytes(dst, output, sizeof(output));
        assert(std::string(output) == "42:ok");
    }

    // Meta 295/296: criação e alteração de event flag.
    {
        ps4::loader::NidResolver resolver;
        const auto create = resolver.resolve_nid("BpFoboUJoZU", ps4::loader::SdkProfile::OrbisPS4);
        assert(create.has_value());
        assert(create->hle_stub_name == "ps4::runtime::orbis::sceKernelCreateEventFlag");
        const auto set = resolver.resolve_nid("IOnSvHzqu6A", ps4::loader::SdkProfile::OrbisPS4);
        assert(set.has_value());
        assert(set->hle_stub_name == "ps4::runtime::orbis::sceKernelSetEventFlag");
        ps4::runtime::MemorySpace mem(0x1000, 0x400000);
        ps4::runtime::CpuContext ctx{};
        ctx.rdi() = 0x400100;
        ctx.rsi() = 0;
        ctx.rdx() = 0x20;
        ctx.rcx() = 0xA5;
        ps4::runtime::orbis::sceKernelCreateEventFlag(ctx, mem);
        const uint64_t handle = mem.read64(0x400100);
        uint64_t bits = 0;
        assert(ctx.rax() == 0 && handle != 0);
        assert(ps4::runtime::SyncManager::instance().get_event_flag_bits(handle, bits) == 0);
        assert(bits == 0xA5);
        ctx.rdi() = handle;
        ctx.rsi() = 0x10;
        ps4::runtime::orbis::sceKernelSetEventFlag(ctx, mem);
        assert(ctx.rax() == 0);
        assert(ps4::runtime::SyncManager::instance().get_event_flag_bits(handle, bits) == 0);
        assert(bits == 0xB5);
        ctx.rdi() = UINT64_MAX;
        ps4::runtime::orbis::sceKernelSetEventFlag(ctx, mem);
        assert(ctx.rax() == 3);
        ctx.rdi() = 0;
        ps4::runtime::orbis::sceKernelCreateEventFlag(ctx, mem);
        assert(ctx.rax() == 22);
        ps4::runtime::SyncManager::instance().reset_for_tests();
    }

    // Meta 298: retorno de ldiv pelo ABI x86-64.
    {
        ps4::loader::NidResolver resolver;
        const auto ldiv = resolver.resolve_nid("gfP0im5Z3g0");
        assert(ldiv.has_value());
        assert(ldiv->symbol_name == "ldiv");
        assert(ldiv->hle_stub_name == "ps4::runtime::orbis::scec_ldiv");
        ps4::runtime::MemorySpace mem(0x1000, 0x400000);
        ps4::runtime::CpuContext ctx{};
        ctx.rdi() = static_cast<uint64_t>(-17LL);
        ctx.rsi() = 5;
        ps4::runtime::orbis::scec_ldiv(ctx, mem);
        assert(static_cast<int64_t>(ctx.rax()) == -3);
        assert(static_cast<int64_t>(ctx.rdx()) == -2);
    }

    // Meta 228: VUNPCKLPS preserva fontes sobrepostas.
    {
        const uint8_t code[] = {0xC5, 0xE0, 0x14, 0xDC, 0xC5, 0xE4, 0x14, 0xDC, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("unpcklps", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexUnpcklpsReg);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].index_reg == 3 && fn.insns[0].src_reg == 4);
        assert(fn.insns[1].is_64bit);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.ymm_hi[3] = {};") != std::string::npos);
        assert(emitted.find("ctx.ymm_hi[3].u32[3] = bh.u32[1]") != std::string::npos);
    }

    // Meta 227: endereço de callback e VBROADCASTSS de registrador.
    {
        ps4::loader::Ps4Binary bin;
        bin.entry_point = 0x1000;
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x1000;
        seg.data = {0x48, 0x8D, 0x3D, 0x06, 0, 0, 0, 0xE8, 0x00, 0x01, 0, 0, 0xC3, 0xC3};
        seg.memsz = seg.data.size();
        bin.segments.push_back(std::move(seg));
        const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
        bool found = false;
        for (const auto& fn : functions) if (fn.start_addr == 0x100D) found = true;
        assert(found);
        const uint8_t code[] = {0xC4, 0x62, 0x79, 0x18, 0xC0, 0xC4, 0xE2, 0x7D, 0x18, 0xC1, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("broadcast", code, sizeof(code), 0x2000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBroadcastSsReg && fn.insns[0].dst_reg == 8);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexBroadcastSsReg && fn.insns[1].is_64bit);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.ymm_hi[8] = {};") != std::string::npos);
    }

    // Meta 226: VEXTRACTPS e caminho de exceção UD2.
    {
        const uint8_t code[] = {0xC4, 0xE3, 0x79, 0x17, 0x55, 0xD4, 0x02,
                                0xC4, 0xE3, 0x79, 0x17, 0xD0, 0x03, 0x0F, 0x0B, 0x90};
        const auto fn = ps4::lifter::X86Lifter::lift_function("extract_trap", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexExtractpsMem && fn.insns[0].imm == 2);
        assert(fn.insns[0].src_reg == 2 && fn.insns[0].index_reg == 5 && fn.insns[0].mem_disp == -44);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexExtractpsReg && fn.insns[1].dst_reg == 0);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::Ud2);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write32(") != std::string::npos);
        assert(emitted.find("Guest UD2 at 0x100D") != std::string::npos);
    }

    // Meta 225: VMOVDQU de memória com base, índice e RIP.
    {
        const uint8_t code[] = {0xC5, 0xFA, 0x7F, 0x00,
                                0xC5, 0xFA, 0x6F, 0x44, 0x88, 0x10,
                                0xC5, 0xFA, 0x7F, 0x05, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vmovdqu", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 4);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexXmmStore && fn.insns[0].index_reg == 0);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexXmmLoad && fn.insns[1].mem_index == 1);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::VexXmmStore && fn.insns[2].target_addr == 0x1022);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.ymm_hi[0] = {};") != std::string::npos);
    }

    // Meta 224: VPSHUFD de 128 e 256 bits.
    {
        const uint8_t code[] = {0xC5, 0xF9, 0x70, 0xC0, 0x00,
                                0xC5, 0xFD, 0x70, 0xD1, 0x1B, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vpshufd", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexPshufdRegImm && !fn.insns[0].is_64bit);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexPshufdRegImm && fn.insns[1].is_64bit);
        assert(fn.insns[1].dst_reg == 2 && fn.insns[1].src_reg == 1 && fn.insns[1].imm == 0x1B);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.ymm_hi[0] = {};") != std::string::npos);
        assert(emitted.find("ctx.ymm_hi[2].u32[0] = high.u32[3]") != std::string::npos);
    }

    // Meta 223: VMOVD/VMOVQ entre registradores.
    {
        const uint8_t code[] = {0xC5, 0xF9, 0x6E, 0xC6,
                                0xC4, 0x41, 0xF9, 0x6E, 0xC1,
                                0xC5, 0x79, 0x7E, 0xC0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vmovd", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 4);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexMovqXmmReg);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].src_reg == 6 && !fn.insns[0].is_64bit);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexMovqXmmReg);
        assert(fn.insns[1].dst_reg == 8 && fn.insns[1].src_reg == 9 && fn.insns[1].is_64bit);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::VexMovqRegXmm);
        assert(fn.insns[2].dst_reg == 0 && fn.insns[2].src_reg == 8);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.ymm_hi[0] = {};") != std::string::npos);
    }

    // Meta 222: Jcc rel8, incluindo deslocamentos negativos.
    {
        for (unsigned op = 0x70; op <= 0x7F; ++op) {
            const uint8_t bytes[] = {static_cast<uint8_t>(op), 0xFC};
            const auto insn = ps4::lifter::X86Lifter::decode_one(bytes, sizeof(bytes), 0x400000);
            assert(insn.kind != ps4::lifter::OpKind::Unknown);
            assert(insn.length == 2 && insn.target_addr == 0x3FFFFE);
            if (insn.kind == ps4::lifter::OpKind::JccRel) assert(insn.imm == (op & 15));
        }
        const uint8_t bytes[] = {0x79, 0x02, 0xC3, 0x90, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("jns", bytes, sizeof(bytes), 0x1000);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("if (!ctx.sf) goto loc_1004;") != std::string::npos);
    }

    // Meta 100: família completa de Jcc rel32 (0F 80–8F).
    {
        for (uint8_t op2 = 0x80; op2 <= 0x8F; ++op2) {
            const uint8_t bytes[] = {0x0F, op2, 0x01, 0x00, 0x00, 0x00};
            const auto insn = ps4::lifter::X86Lifter::decode_one(bytes, sizeof(bytes), 0x400000);
            assert(insn.kind == ps4::lifter::OpKind::JccRel);
            assert(insn.length == 6 && insn.imm == (op2 & 0x0F));
            assert(insn.target_addr == 0x400007);
        }

        ps4::lifter::LiftedFunction fn;
        fn.name = "jcc_overflow";
        ps4::lifter::DecodedInsn branch;
        branch.address = 0x400000;
        branch.length = 6;
        branch.kind = ps4::lifter::OpKind::JccRel;
        branch.imm = 0;
        branch.target_addr = 0x400007;
        fn.insns.push_back(branch);
        ps4::lifter::DecodedInsn ret;
        ret.address = 0x400007;
        ret.kind = ps4::lifter::OpKind::Ret;
        ret.raw_mnemonic = "ret";
        fn.insns.push_back(ret);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("if (ctx.of) goto loc_400007;") != std::string::npos);
    }

    // Meta 101: segundo byte das instruções desconhecidas iniciadas por REX.W (0x48).
    {
        ps4::loader::Ps4Binary cbin;
        cbin.entry_point = 0x530000;
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x530000;
        seg.memsz = 3;
        seg.data = {0x48, 0x06, 0xC3};
        cbin.segments.push_back(std::move(seg));
        const auto rep = ps4::lifter::X86Lifter::analyze_coverage(cbin, resolver);
        assert(!rep.unknown_48_next_bytes.empty());
        assert((rep.unknown_48_next_bytes[0] == std::make_pair<uint8_t, size_t>(0x06, 1)));
    }

    // Meta 102: MOVSXD r64, r/m32 em registrador, memória SIB e RIP-relative.
    {
        const uint8_t reg_bytes[] = {0x48, 0x63, 0xC1};
        const auto reg = ps4::lifter::X86Lifter::decode_one(reg_bytes, sizeof(reg_bytes), 0x540000);
        assert(reg.kind == ps4::lifter::OpKind::MovsxRegReg && reg.dst_reg == 0 && reg.src_reg == 1);
        assert(reg.length == 3 && reg.imm == 32 && reg.is_64bit);

        const uint8_t sib_bytes[] = {0x4C, 0x63, 0x54, 0x8B, 0x10};
        const auto sib = ps4::lifter::X86Lifter::decode_one(sib_bytes, sizeof(sib_bytes), 0x540100);
        assert(sib.kind == ps4::lifter::OpKind::MovsxRegMem && sib.dst_reg == 10);
        assert(sib.src_reg == 3 && sib.mem_index == 1 && sib.mem_scale == 4 && sib.mem_disp == 0x10);

        const uint8_t rip_bytes[] = {0x48, 0x63, 0x05, 0x10, 0x00, 0x00, 0x00};
        const auto rip = ps4::lifter::X86Lifter::decode_one(rip_bytes, sizeof(rip_bytes), 0x540200);
        assert(rip.kind == ps4::lifter::OpKind::MovsxRegRipMem && rip.target_addr == 0x540217);

        ps4::lifter::LiftedFunction fn;
        fn.name = "movsxd_mem";
        fn.insns.push_back(sib);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("static_cast<int32_t>(mem.read32(ctx.regs[3] + ctx.regs[1] * 4ULL") != std::string::npos);
    }

    // Meta 103: CMP r/m64, r64 preserva o destino e emite flags de subtração.
    {
        const uint8_t reg_bytes[] = {0x48, 0x39, 0xD8};
        const auto reg = ps4::lifter::X86Lifter::decode_one(reg_bytes, sizeof(reg_bytes), 0x550000);
        assert(reg.kind == ps4::lifter::OpKind::CmpRegReg && reg.dst_reg == 0 && reg.src_reg == 3 && reg.is_64bit);

        const uint8_t mem_bytes[] = {0x48, 0x39, 0x5C, 0x8B, 0x10};
        const auto mem = ps4::lifter::X86Lifter::decode_one(mem_bytes, sizeof(mem_bytes), 0x550100);
        assert(mem.kind == ps4::lifter::OpKind::CmpMemReg && mem.dst_reg == 3 && mem.src_reg == 3);
        assert(mem.mem_index == 1 && mem.mem_scale == 4 && mem.mem_disp == 0x10);

        ps4::lifter::LiftedFunction fn;
        fn.name = "cmp_mem_reg";
        fn.insns.push_back(mem);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.cf = (lhs < rhs)") != std::string::npos);
        assert(emitted.find("ctx.of = (((lhs ^ rhs) & (lhs ^ res)") != std::string::npos);
        assert(emitted.find("mem.write") == std::string::npos);
    }

    // Meta 104/262: extensão /6 de 48 83 agora é XOR reg, imm8.
    {
        ps4::loader::Ps4Binary cbin;
        cbin.entry_point = 0x560000;
        ps4::loader::LoadedSegment seg;
        seg.type = ps4::loader::PT_LOAD;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.vaddr = 0x560000;
        seg.memsz = 5;
        seg.data = {0x48, 0x83, 0xF0, 0x01, 0xC3};
        cbin.segments.push_back(std::move(seg));
        const auto rep = ps4::lifter::X86Lifter::analyze_coverage(cbin, resolver);
        assert(rep.unknown_48_83_extensions.empty());
        assert(rep.unknown_insns == 0 && rep.decoded_insns == 2);
    }

    // Meta 105: CMP qword ptr [RIP+disp32], imm8.
    {
        const uint8_t bytes[] = {0x48, 0x83, 0x3D, 0x10, 0x00, 0x00, 0x00, 0xFF};
        const auto insn = ps4::lifter::X86Lifter::decode_one(bytes, sizeof(bytes), 0x570000);
        assert(insn.kind == ps4::lifter::OpKind::CmpRipImm);
        assert(insn.target_addr == 0x570018 && insn.imm == -1 && insn.length == sizeof(bytes));
        ps4::lifter::LiftedFunction fn;
        fn.name = "cmp_rip_imm8";
        fn.insns.push_back(insn);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read64(0x570018ULL)") != std::string::npos);
        assert(emitted.find("ctx.cf = (lhs < rhs)") != std::string::npos);
        assert(emitted.find("mem.write") == std::string::npos);
    }

    // Meta 257: CMP dword ptr [RIP+disp32], imm8 without REX.W.
    {
        const uint8_t bytes[] = {0x83, 0x3D, 0x10, 0x00, 0x00, 0x00, 0x00};
        const auto insn = ps4::lifter::X86Lifter::decode_one(bytes, sizeof(bytes), 0x571000);
        assert(insn.kind == ps4::lifter::OpKind::CmpRipImm);
        assert(!insn.is_64bit && insn.target_addr == 0x571017 && insn.imm == 0);
        assert(insn.length == sizeof(bytes));
        ps4::lifter::LiftedFunction fn;
        fn.name = "cmp_rip_imm8_32";
        fn.insns.push_back(insn);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read32(0x571017ULL)") != std::string::npos);
        assert(emitted.find("0x80000000U") != std::string::npos);
    }

    // Meta 106: OR byte em registrador, high-byte e memória SIB/RIP.
    {
        const uint8_t or_al_imm[] = {0x0C, 0x40}; // or al, 0x40
        const auto immediate = ps4::lifter::X86Lifter::decode_one(or_al_imm, sizeof(or_al_imm), 0x580000);
        assert(immediate.kind == ps4::lifter::OpKind::AluByteRegImm);
        assert(immediate.dst_reg == 0 && immediate.imm == 0x40 && immediate.scale == 1);
        assert(immediate.length == sizeof(or_al_imm));
        ps4::lifter::LiftedFunction immediate_fn;
        immediate_fn.name = "or_al_imm8";
        immediate_fn.insns.push_back(immediate);
        const auto immediate_cpp = ps4::emitter::CppEmitter::emit_function_cpp(immediate_fn, {});
        assert(immediate_cpp.find("lhs | rhs") != std::string::npos);
        assert(immediate_cpp.find("ctx.regs[0]") != std::string::npos);

        const uint8_t reg_bytes[] = {0x08, 0xE0}; // or al, ah
        const auto reg = ps4::lifter::X86Lifter::decode_one(reg_bytes, sizeof(reg_bytes), 0x580000);
        assert(reg.kind == ps4::lifter::OpKind::OrByteRegReg && reg.dst_reg == 0 && reg.src_reg == 0);
        assert(!reg.dst_byte_high && reg.src_byte_high);

        const uint8_t sib_bytes[] = {0x0A, 0x44, 0x8B, 0x10}; // or al, [rbx+rcx*4+16]
        const auto sib = ps4::lifter::X86Lifter::decode_one(sib_bytes, sizeof(sib_bytes), 0x580100);
        assert(sib.kind == ps4::lifter::OpKind::OrByteRegMem && sib.dst_reg == 0 && sib.src_reg == 3);
        assert(sib.mem_index == 1 && sib.mem_scale == 4 && sib.mem_disp == 0x10);

        const uint8_t rip_bytes[] = {0x08, 0x05, 0x10, 0x00, 0x00, 0x00};
        const auto rip = ps4::lifter::X86Lifter::decode_one(rip_bytes, sizeof(rip_bytes), 0x580200);
        assert(rip.kind == ps4::lifter::OpKind::OrByteRipMemReg && rip.target_addr == 0x580216);
        ps4::lifter::LiftedFunction fn;
        fn.name = "or_byte_mem";
        fn.insns.push_back(sib);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.cf = false; ctx.of = false") != std::string::npos);
    }

    // Meta 107: CMP EAX/RAX, imm32 com semântica de largura correta.
    {
        const uint8_t bytes32[] = {0x3D, 0xFF, 0xFF, 0xFF, 0xFF};
        const auto cmp32 = ps4::lifter::X86Lifter::decode_one(bytes32, sizeof(bytes32), 0x590000);
        assert(cmp32.kind == ps4::lifter::OpKind::CmpRegImm32 && cmp32.dst_reg == 0);
        assert(!cmp32.is_64bit && cmp32.imm == -1 && cmp32.length == sizeof(bytes32));

        const uint8_t bytes64[] = {0x48, 0x3D, 0x00, 0x00, 0x00, 0x80};
        const auto cmp64 = ps4::lifter::X86Lifter::decode_one(bytes64, sizeof(bytes64), 0x590100);
        assert(cmp64.kind == ps4::lifter::OpKind::CmpRegImm32 && cmp64.is_64bit);
        assert(cmp64.imm == static_cast<int32_t>(0x80000000U) && cmp64.length == sizeof(bytes64));
        ps4::lifter::LiftedFunction fn;
        fn.name = "cmp_rax_imm32";
        fn.insns.push_back(cmp64);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0]") != std::string::npos);
        assert(emitted.find("ctx.of = (((lhs ^ rhs) & (lhs ^ res)") != std::string::npos);
        assert(emitted.find("ctx.regs[0] =") == std::string::npos);
    }

    // Meta 96: ADD com destino em memória e endereço SIB.
    {
        const uint8_t add_mem_reg[] = {0x01, 0x4C, 0x88, 0x08, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("add_mem_reg_sib", add_mem_reg, sizeof(add_mem_reg), 0x400000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::AddMemReg);
        assert(!fn.insns[0].is_64bit && fn.insns[0].src_reg == 1);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].mem_index == 1);
        assert(fn.insns[0].mem_scale == 4 && fn.insns[0].mem_disp == 8);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] + ctx.regs[1] * 4ULL + static_cast<int64_t>(8LL)") != std::string::npos);
        assert(emitted.find("ctx.cf = (res < lhs)") != std::string::npos);
    }

    // Meta 281: OR r/m32, r32 preserva REX e os modos base/SIB usados pelo alocador.
    {
        const uint8_t base_disp[] = {0x41, 0x09, 0x5E, 0x28}; // or dword [r14+0x28], ebx
        const auto base = ps4::lifter::X86Lifter::decode_one(base_disp, sizeof(base_disp), 0x199805);
        assert(base.kind == ps4::lifter::OpKind::OrMemReg && base.length == sizeof(base_disp));
        assert(!base.is_64bit && base.dst_reg == 14 && base.src_reg == 3);
        assert(base.mem_index == 4 && base.mem_disp == 0x28);

        const uint8_t sib_disp[] = {0x43, 0x09, 0x7C, 0x86, 0x2C}; // or dword [r14+r8*4+0x2c], edi
        const auto sib = ps4::lifter::X86Lifter::decode_one(sib_disp, sizeof(sib_disp), 0x199809);
        assert(sib.kind == ps4::lifter::OpKind::OrMemReg && sib.length == sizeof(sib_disp));
        assert(!sib.is_64bit && sib.dst_reg == 14 && sib.src_reg == 7);
        assert(sib.mem_index == 8 && sib.mem_scale == 4 && sib.mem_disp == 0x2C);

        const uint8_t rip_disp[] = {0x09, 0x0D, 0x10, 0, 0, 0};
        const auto rip = ps4::lifter::X86Lifter::decode_one(rip_disp, sizeof(rip_disp), 0x199900);
        assert(rip.kind == ps4::lifter::OpKind::OrRipMemReg && rip.length == sizeof(rip_disp));
        assert(rip.target_addr == 0x199916 && rip.src_reg == 1 && !rip.is_64bit);

        ps4::lifter::LiftedFunction fn;
        fn.name = "or_mem_reg";
        fn.insns.push_back(sib);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[14] + ctx.regs[8] * 4ULL + static_cast<int64_t>(44LL)") != std::string::npos);
        assert(emitted.find("lhs | rhs") != std::string::npos);
        assert(emitted.find("mem.write_bytes") != std::string::npos);
        assert(emitted.find("ctx.cf = false; ctx.of = false") != std::string::npos);

        const uint8_t reg_mem64[] = {0x4C, 0x0B, 0xBD, 0x60, 0xFF, 0xFF, 0xFF};
        const auto reg_mem = ps4::lifter::X86Lifter::decode_one(reg_mem64, sizeof(reg_mem64), 0x29865);
        assert(reg_mem.kind == ps4::lifter::OpKind::OrRegMem && reg_mem.length == sizeof(reg_mem64));
        assert(reg_mem.is_64bit && reg_mem.dst_reg == 15 && reg_mem.src_reg == 5);
        assert(reg_mem.imm == -160);
        ps4::lifter::LiftedFunction or_fn;
        or_fn.name = "or_reg_mem64";
        or_fn.insns.push_back(reg_mem);
        const auto or_emitted = ps4::emitter::CppEmitter::emit_function_cpp(or_fn, {});
        assert(or_emitted.find("mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(-160LL), &rhs, 8)") != std::string::npos);
        assert(or_emitted.find("ctx.regs[15]) | static_cast<uint64_t>(rhs)") != std::string::npos);
    }

    // 14. Teste da Meta 25: zero-extension 32-bit e flags CF (jb/ja)
    // 14b. Meta 92: soma de 8 bits nos dois sentidos, inclusive SIB.
    {
        const uint8_t add_rm8_r8[] = {0x00, 0xC1, 0xC3}; // add cl, al; ret
        const auto rr = ps4::lifter::X86Lifter::lift_function("add8_rr", add_rm8_r8, sizeof(add_rm8_r8), 0x400000);
        assert(rr.insns.size() == 2 && rr.insns[0].kind == ps4::lifter::OpKind::AddByteRegReg);
        assert(rr.insns[0].dst_reg == 1 && rr.insns[0].src_reg == 0);

        const uint8_t add_r8_rm8[] = {0x02, 0xC1, 0xC3}; // add al, cl; ret
        const auto rr_rev = ps4::lifter::X86Lifter::lift_function("add8_rr_rev", add_r8_rm8, sizeof(add_r8_rm8), 0x400000);
        assert(rr_rev.insns.size() == 2 && rr_rev.insns[0].dst_reg == 0 && rr_rev.insns[0].src_reg == 1);

        const uint8_t add_mem_reg[] = {0x00, 0x04, 0x88, 0xC3}; // add [rax+rcx*4], al; ret
        const auto mr = ps4::lifter::X86Lifter::lift_function("add8_mem_reg", add_mem_reg, sizeof(add_mem_reg), 0x400000);
        assert(mr.insns.size() == 2 && mr.insns[0].kind == ps4::lifter::OpKind::AddByteMemReg);
        assert(mr.insns[0].mem_index == 1 && mr.insns[0].mem_scale == 4);

        const uint8_t add_reg_mem[] = {0x02, 0x04, 0x88, 0xC3}; // add al, [rax+rcx*4]; ret
        const auto rm = ps4::lifter::X86Lifter::lift_function("add8_reg_mem", add_reg_mem, sizeof(add_reg_mem), 0x400000);
        assert(rm.insns.size() == 2 && rm.insns[0].kind == ps4::lifter::OpKind::AddByteRegMem);
        const auto emitted8 = ps4::emitter::CppEmitter::emit_function_cpp(mr, {});
        assert(emitted8.find("mem.write_bytes(ctx.regs[0] + ctx.regs[1] * 4") != std::string::npos);
    }

    // Meta 93: NOP multi-byte precisa consumir todo o operando ModRM/SIB.
    {
        const uint8_t nop_reg[] = {0x0F, 0x1F, 0xC0, 0xC3};
        const auto nr = ps4::lifter::X86Lifter::lift_function("nop_reg", nop_reg, sizeof(nop_reg), 0x400000);
        assert(nr.insns.size() == 2 && nr.insns[0].kind == ps4::lifter::OpKind::Nop);
        assert(nr.insns[0].length == 3);

        const uint8_t nop_sib_disp[] = {0x0F, 0x1F, 0x44, 0x88, 0x10, 0xC3};
        const auto ns = ps4::lifter::X86Lifter::lift_function("nop_sib", nop_sib_disp, sizeof(nop_sib_disp), 0x400000);
        assert(ns.insns.size() == 2 && ns.insns[0].kind == ps4::lifter::OpKind::Nop);
        assert(ns.insns[0].length == 5);

        const uint8_t nop_rip[] = {0x0F, 0x1F, 0x05, 0x10, 0x00, 0x00, 0x00, 0xC3};
        const auto np = ps4::lifter::X86Lifter::lift_function("nop_rip", nop_rip, sizeof(nop_rip), 0x400000);
        assert(np.insns.size() == 2 && np.insns[0].kind == ps4::lifter::OpKind::Nop);
        assert(np.insns[0].length == 7);
    }

    // Meta 94: FF /6 PUSH em registrador e memória com SIB.
    {
        const uint8_t push_reg[] = {0xFF, 0xF0, 0xC3}; // push rax; ret
        const auto pr = ps4::lifter::X86Lifter::lift_function("push_ff_reg", push_reg, sizeof(push_reg), 0x400000);
        assert(pr.insns.size() == 2 && pr.insns[0].kind == ps4::lifter::OpKind::PushReg);
        assert(pr.insns[0].dst_reg == 0);

        const uint8_t push_sib[] = {0xFF, 0x74, 0x88, 0x08, 0xC3}; // push [rax+rcx*4+8]; ret
        const auto pm = ps4::lifter::X86Lifter::lift_function("push_ff_sib", push_sib, sizeof(push_sib), 0x400000);
        assert(pm.insns.size() == 2 && pm.insns[0].kind == ps4::lifter::OpKind::PushMem);
        assert(pm.insns[0].mem_index == 1 && pm.insns[0].mem_scale == 4 && pm.insns[0].mem_disp == 8);
        const auto push_cpp = ps4::emitter::CppEmitter::emit_function_cpp(pm, {});
        assert(push_cpp.find("mem.read64(ctx.regs[0] + ctx.regs[1] * 4ULL + static_cast<int64_t>(8LL))") != std::string::npos);
    }

    // 14. Teste da Meta 25: zero-extension 32-bit e flags CF (jb/ja)
    {
        const uint8_t test32_code[] = {0x85, 0xC0, 0xC3}; // test eax, eax; ret
        const auto test32_fn = ps4::lifter::X86Lifter::lift_function(
            "test_test32_sign", test32_code, sizeof(test32_code), 0x00400000);
        const std::string test32_cpp = ps4::emitter::CppEmitter::emit_function_cpp(test32_fn, {});
        assert(test32_cpp.find("const uint32_t res = static_cast<uint32_t>(ctx.regs[0] & ctx.regs[0]);") != std::string::npos);
        assert(test32_cpp.find("ctx.sf = (static_cast<int32_t>(res) < 0);") != std::string::npos);

        const uint8_t zext_code[] = {
            0x89, 0xC8,       // mov eax, ecx (32-bit -> zero-extension)
            0x83, 0xF8, 0x05, // cmp eax, 5 (32-bit)
            0x72, 0x02,       // jb +2 (pula nop; nop)
            0x90, 0x90,       // nop; nop
            0xC3              // ret
        };
        const auto zfn = ps4::lifter::X86Lifter::lift_function(
            "test_zext_cf", zext_code, sizeof(zext_code), 0x00400000);
        assert(zfn.insns.size() == 6);
        assert(!zfn.insns[0].is_64bit);
        assert(!zfn.insns[1].is_64bit);
        assert(zfn.insns[2].kind == ps4::lifter::OpKind::JbRel);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(zfn, {});
        assert(emitted.find("static_cast<uint32_t>(ctx.regs[1])") != std::string::npos);
        assert(emitted.find("ctx.cf = (lhs < rhs);") != std::string::npos);
        assert(emitted.find("if (ctx.cf) goto loc_400009;") != std::string::npos);
    }

    // 15. Teste da Meta 26: movzx / movsx / movsxd
    {
        const uint8_t ext_code[] = {
            0x0F, 0xB6, 0xC1,       // movzx eax, cl
            0x48, 0x0F, 0xB7, 0xC1, // movzx rax, cx
            0x48, 0x0F, 0xBE, 0xC1, // movsx rax, cl
            0x48, 0x63, 0xC1,       // movsxd rax, ecx
            0xC3                    // ret
        };
        const auto efn = ps4::lifter::X86Lifter::lift_function(
            "test_ext", ext_code, sizeof(ext_code), 0x00400000);
        assert(efn.insns.size() == 5);
        assert(efn.insns[0].kind == ps4::lifter::OpKind::MovzxRegReg && efn.insns[0].imm == 8);
        assert(efn.insns[1].kind == ps4::lifter::OpKind::MovzxRegReg && efn.insns[1].imm == 16);
        assert(efn.insns[2].kind == ps4::lifter::OpKind::MovsxRegReg && efn.insns[2].imm == 8);
        assert(efn.insns[3].kind == ps4::lifter::OpKind::MovsxRegReg && efn.insns[3].imm == 32);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(efn, {});
        assert(emitted.find("static_cast<uint8_t>(ctx.regs[1])") != std::string::npos);
        assert(emitted.find("static_cast<uint16_t>(ctx.regs[1])") != std::string::npos);
        assert(emitted.find("static_cast<int8_t>(ctx.regs[1])") != std::string::npos);
        assert(emitted.find("static_cast<int32_t>(ctx.regs[1])") != std::string::npos);
    }

    // 11. Teste da Meta 21: descompactação Zlib/Deflate e SELF comprimido
    {
        // Fluxo Zlib válido (0x78 0x9C) com bloco Deflate stored (BTYPE=0) contendo "PS4_ZLIB" (8 bytes)
        const std::vector<uint8_t> zlib_stream = {
            0x78, 0x9C,             // Cabeçalho Zlib
            0x01,                   // BFINAL=1, BTYPE=00 (stored)
            0x08, 0x00,             // LEN=8
            0xF7, 0xFF,             // NLEN=~8
            'P', 'S', '4', '_', 'Z', 'L', 'I', 'B',
            0x00, 0x00, 0x00, 0x00  // Adler32 placeholder
        };
        const auto raw = ps4::loader::ZlibInflate::decompress_zlib(zlib_stream.data(), zlib_stream.size());
        assert(std::string(raw.begin(), raw.end()) == "PS4_ZLIB");

        // Monta um SELF com 1 segmento comprimido via Zlib
        const size_t self_hdr_sz = sizeof(ps4::loader::SelfHeader);
        const size_t self_ent_sz = sizeof(ps4::loader::SelfEntry);
        const size_t elf_off     = self_hdr_sz + self_ent_sz;
        const size_t ph_off      = sizeof(ps4::loader::Elf64_Ehdr);
        const size_t seg_off     = elf_off + ph_off + sizeof(ps4::loader::Elf64_Phdr);
        const size_t total_sz    = seg_off + zlib_stream.size();

        std::vector<uint8_t> cself(total_sz, 0);
        ps4::loader::SelfHeader sh{};
        sh.magic = ps4::loader::PS4_SELF_MAGIC; sh.version = 1; sh.num_entries = 1;
        std::memcpy(cself.data(), &sh, sizeof(sh));

        ps4::loader::SelfEntry se{};
        se.flags = 0x800ULL | 0x08ULL; // has_blocks | is_compressed
        se.offset = seg_off;
        se.compressed_size = zlib_stream.size();
        se.uncompressed_size = 8;
        std::memcpy(cself.data() + self_hdr_sz, &se, sizeof(se));

        ps4::loader::Elf64_Ehdr eh{};
        eh.e_ident[0] = 0x7F; eh.e_ident[1] = 'E'; eh.e_ident[2] = 'L'; eh.e_ident[3] = 'F';
        eh.e_ident[4] = ps4::loader::ELFCLASS64; eh.e_ident[5] = 1; eh.e_ident[6] = 1;
        eh.e_type = ps4::loader::ET_SCE_EXEC; eh.e_machine = ps4::loader::EM_X86_64;
        eh.e_entry = 0x00400000; eh.e_phoff = ph_off;
        eh.e_ehsize = sizeof(ps4::loader::Elf64_Ehdr); eh.e_phentsize = sizeof(ps4::loader::Elf64_Phdr); eh.e_phnum = 1;
        std::memcpy(cself.data() + elf_off, &eh, sizeof(eh));

        ps4::loader::Elf64_Phdr ph{};
        ph.p_type = ps4::loader::PT_LOAD; ph.p_flags = ps4::loader::PF_R;
        ph.p_vaddr = 0x00400000; ph.p_filesz = 8; ph.p_memsz = 8;
        std::memcpy(cself.data() + elf_off + ph_off, &ph, sizeof(ph));
        std::memcpy(cself.data() + seg_off, zlib_stream.data(), zlib_stream.size());

        const auto zbin = ps4::loader::BinaryLoader::load_from_bytes(cself, "compressed.self");
        assert(zbin.is_self && zbin.segments.size() == 1);
        const auto out_bytes = zbin.read_vaddr(0x00400000, 8);
        assert(std::string(out_bytes.begin(), out_bytes.end()) == "PS4_ZLIB");
    }

    // 12. Teste da Meta 22: lea r64, [rsp/rbp + disp]
    {
        const uint8_t lea_code[] = {
            0x48, 0x8D, 0x7C, 0x24, 0x20, // lea rdi, [rsp + 0x20]
            0x48, 0x8D, 0x45, 0xF0,       // lea rax, [rbp - 0x10]
            0xC3                          // ret
        };
        const auto lfn = ps4::lifter::X86Lifter::lift_function(
            "test_lea_stack", lea_code, sizeof(lea_code), 0x00400000);
        assert(lfn.insns.size() == 3);
        assert(lfn.insns[0].kind == ps4::lifter::OpKind::LeaRegBaseDisp);
        assert(lfn.insns[0].dst_reg == 7 && lfn.insns[0].src_reg == 4 && lfn.insns[0].imm == 32);
        assert(lfn.insns[1].kind == ps4::lifter::OpKind::LeaRegBaseDisp);
        assert(lfn.insns[1].dst_reg == 0 && lfn.insns[1].src_reg == 5 && lfn.insns[1].imm == -16);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(lfn, {});
        assert(emitted.find("ctx.regs[7] = ctx.regs[4] + static_cast<int64_t>(32LL);") != std::string::npos);
        assert(emitted.find("ctx.regs[0] = ctx.regs[5] + static_cast<int64_t>(-16LL);") != std::string::npos);
    }

    // 13. Teste da Meta 24: despacho dinâmico em call reg via SyncManager
    {
        const uint8_t callreg_code[] = {
            0xFF, 0xD0, // call rax
            0xC3        // ret
        };
        const auto cr_fn = ps4::lifter::X86Lifter::lift_function(
            "test_call_reg", callreg_code, sizeof(callreg_code), 0x00400000);
        assert(cr_fn.insns.size() == 2);
        assert(cr_fn.insns[0].kind == ps4::lifter::OpKind::CallReg);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(cr_fn, {});
        assert(emitted.find("SyncManager::instance().find_function(ctx.regs[0])") != std::string::npos);
        assert(emitted.find("RuntimeLogger::instance().log_unresolved_target(\"CallReg\"") != std::string::npos);
        assert(emitted.find("throw std::runtime_error(\"Unresolved CallReg at 0x400000\")") != std::string::npos);
    }

    // 14. Teste da Meta 30: rep movsb / rep stosb / rep movsq / rep stosq
    {
        const uint8_t rep_code[] = {
            0xF3, 0xA4,             // rep movsb
            0xF3, 0xAA,             // rep stosb
            0xF3, 0x48, 0xA5,       // rep movsq
            0xF3, 0x48, 0xAB,       // rep stosq
            0xC3                    // ret
        };
        const auto rep_fn = ps4::lifter::X86Lifter::lift_function(
            "test_rep_string_ops", rep_code, sizeof(rep_code), 0x00400000);
        assert(rep_fn.insns.size() == 5);
        assert(rep_fn.insns[0].kind == ps4::lifter::OpKind::RepMovs && rep_fn.insns[0].imm == 1);
        assert(rep_fn.insns[0].raw_mnemonic == "rep movsb");
        assert(rep_fn.insns[1].kind == ps4::lifter::OpKind::RepStos && rep_fn.insns[1].imm == 1);
        assert(rep_fn.insns[1].raw_mnemonic == "rep stosb");
        assert(rep_fn.insns[2].kind == ps4::lifter::OpKind::RepMovs && rep_fn.insns[2].imm == 8);
        assert(rep_fn.insns[2].raw_mnemonic == "rep movsq");
        assert(rep_fn.insns[3].kind == ps4::lifter::OpKind::RepStos && rep_fn.insns[3].imm == 8);
        assert(rep_fn.insns[3].raw_mnemonic == "rep stosq");

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(rep_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.rsi(), buf, 1);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.rdi(), &val, 1);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.rsi(), buf, 8);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.rdi(), &val, 8);") != std::string::npos);
        assert(emitted.find("ctx.rcx() = 0;") != std::string::npos);
    }

    // 15. Teste da Meta 33: jmp qword ptr [rip + disp32] (0xFF 0x25)
    {
        const uint8_t jmp_got_code[] = {
            0xFF, 0x25, 0x10, 0x00, 0x00, 0x00 // jmp qword ptr [rip + 0x10] -> 0x00400016
        };
        const auto thunk_fn = ps4::lifter::X86Lifter::lift_function(
            "test_jmp_got", jmp_got_code, sizeof(jmp_got_code), 0x00400000);
        assert(thunk_fn.insns.size() == 1);
        assert(thunk_fn.insns[0].kind == ps4::lifter::OpKind::JmpRipRelMem);
        assert(thunk_fn.insns[0].target_addr == 0x00400016ULL);

        std::unordered_map<uint64_t, std::string> targets;
        targets[0x00400016ULL] = "ps4::runtime::orbis::scec_malloc";
        const std::string emitted_resolved = ps4::emitter::CppEmitter::emit_function_cpp(thunk_fn, targets);
        assert(emitted_resolved.find("ps4::runtime::orbis::scec_malloc(ctx, mem);") != std::string::npos);
        assert(emitted_resolved.find("return;") != std::string::npos);

        const std::string emitted_dynamic = ps4::emitter::CppEmitter::emit_function_cpp(thunk_fn, {});
        assert(emitted_dynamic.find("SyncManager::instance().find_function(mem.read64(") != std::string::npos);
        assert(emitted_dynamic.find("throw std::runtime_error(\"Unresolved JmpRipRelMem at 0x400000\")") != std::string::npos);
        assert(emitted_dynamic.find("return;") != std::string::npos);

        const uint8_t jmp_reg_code[] = {0xFF, 0xE0}; // jmp rax
        const auto jmp_reg_fn = ps4::lifter::X86Lifter::lift_function(
            "test_jmp_reg", jmp_reg_code, sizeof(jmp_reg_code), 0x00401000);
        assert(jmp_reg_fn.insns.size() == 1);
        assert(jmp_reg_fn.insns[0].kind == ps4::lifter::OpKind::JmpReg);
        const std::string emitted_jmp_reg = ps4::emitter::CppEmitter::emit_function_cpp(jmp_reg_fn, {});
        assert(emitted_jmp_reg.find("throw std::runtime_error(\"Unresolved JmpReg at 0x401000\")") != std::string::npos);
    }
    {
        ps4::loader::Ps4Binary binary;
        binary.source_path = "tail_plt_hle_test.elf";
        binary.entry_point = 0x400000;
        ps4::loader::LoadedSegment segment;
        segment.type = ps4::loader::PT_LOAD;
        segment.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        segment.vaddr = 0x400000;
        segment.memsz = 0x16;
        segment.data = {0xE8, 0x0B, 0, 0, 0, 0xC3};
        segment.data.resize(0x10, 0x90);
        segment.data.insert(segment.data.end(), {0xFF, 0x25, 0xEA, 0x0F, 0, 0});
        binary.segments.push_back(std::move(segment));
        ps4::loader::RelocationEntry rel;
        rel.offset = 0x401000;
        rel.type = ps4::loader::R_X86_64_JUMP_SLOT;
        rel.symbol_name = "jg33rEKLfVs#f#f";
        binary.relocations.push_back(rel);
        const auto functions = ps4::lifter::X86Lifter::lift_program(binary);
        assert(std::any_of(functions.begin(), functions.end(), [](const auto& fn) {
            return fn.start_addr == 0x400010 && fn.insns.front().kind == ps4::lifter::OpKind::JmpRipRelMem;
        }));
        const std::string output = (std::filesystem::current_path() / "tail_plt_hle_test").string();
        const ps4::loader::NidResolver resolver;
        ps4::emitter::CppEmitter::emit_project(binary, functions, resolver, output);
        std::ifstream main_file(std::filesystem::path(output) / "recompiled_main.cpp");
        std::ostringstream main_text;
        main_text << main_file.rdbuf();
        main_file.close();
        assert(main_text.str().find("register_function(0x400010ULL, &sub_400010)") != std::string::npos);
        assert(main_text.str().find("ps4::runtime::orbis::sceGnmIsUserPaEnabled(ctx, mem);") != std::string::npos);
        std::filesystem::remove_all(output);
    }

    // 16. Teste da Meta 35: cmovcc e setcc (branchless code)
    {
        const uint8_t setcc_mem_code[] = {
            0x0F, 0x94, 0x81, 0x88, 0x00, 0x00, 0x00, // sete byte ptr [rcx+0x88]
            0x0F, 0x95, 0x05, 0x10, 0x00, 0x00, 0x00, // setne byte ptr [rip+0x10]
            0xC3
        };
        const auto setcc_mem_fn = ps4::lifter::X86Lifter::lift_function(
            "test_setcc_memory", setcc_mem_code, sizeof(setcc_mem_code), 0x00400000);
        assert(setcc_mem_fn.insns.size() == 3);
        assert(setcc_mem_fn.insns[0].kind == ps4::lifter::OpKind::SetccMem);
        assert(setcc_mem_fn.insns[0].src_reg == 1 && setcc_mem_fn.insns[0].mem_disp == 0x88);
        assert(setcc_mem_fn.insns[0].imm == 4);
        assert(setcc_mem_fn.insns[1].kind == ps4::lifter::OpKind::SetccRipMem);
        assert(setcc_mem_fn.insns[1].target_addr == 0x0040001E);
        assert(setcc_mem_fn.insns[1].imm == 5);
        const std::string emitted_setcc_mem = ps4::emitter::CppEmitter::emit_function_cpp(setcc_mem_fn, {});
        assert(emitted_setcc_mem.find("mem.write_bytes(ctx.regs[1] + static_cast<int64_t>(136LL), &value, 1)") != std::string::npos);
        assert(emitted_setcc_mem.find("mem.write_bytes(0x40001EULL, &value, 1)") != std::string::npos);
    }

    {
        const uint8_t cond_code[] = {
            0x48, 0x0F, 0x44, 0xC3, // cmove rax, rbx
            0x0F, 0x45, 0xCA,       // cmovne ecx, edx (32-bit)
            0x0F, 0x94, 0xC0,       // sete al
            0x0F, 0x9C, 0xC2,       // setl dl
            0xC3                    // ret
        };
        const auto c_fn = ps4::lifter::X86Lifter::lift_function(
            "test_cmov_setcc", cond_code, sizeof(cond_code), 0x00400000);
        assert(c_fn.insns.size() == 5);
        assert(c_fn.insns[0].kind == ps4::lifter::OpKind::CmovccRegReg && c_fn.insns[0].is_64bit);
        assert(c_fn.insns[0].dst_reg == 0 && c_fn.insns[0].src_reg == 3 && c_fn.insns[0].imm == 4);
        assert(c_fn.insns[1].kind == ps4::lifter::OpKind::CmovccRegReg && !c_fn.insns[1].is_64bit);
        assert(c_fn.insns[1].dst_reg == 1 && c_fn.insns[1].src_reg == 2 && c_fn.insns[1].imm == 5);
        assert(c_fn.insns[2].kind == ps4::lifter::OpKind::SetccReg && c_fn.insns[2].dst_reg == 0 && c_fn.insns[2].imm == 4);
        assert(c_fn.insns[3].kind == ps4::lifter::OpKind::SetccReg && c_fn.insns[3].dst_reg == 2 && c_fn.insns[3].imm == 12);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(c_fn, {});
        assert(emitted.find("if (ctx.zf) ctx.regs[0] = ctx.regs[3];") != std::string::npos);
        assert(emitted.find("if (!ctx.zf) ctx.regs[1] = static_cast<uint32_t>(ctx.regs[2]);") != std::string::npos);
        assert(emitted.find("ctx.regs[0] = (ctx.regs[0] & ~0xFFULL) | (ctx.zf ? 1ULL : 0ULL);") != std::string::npos);
        assert(emitted.find("ctx.regs[2] = (ctx.regs[2] & ~0xFFULL) | ((ctx.sf != ctx.of) ? 1ULL : 0ULL);") != std::string::npos);
    }

    // CMOVcc com operando em memória, usado pelo alocador do PS5.
    {
        const uint8_t cmov_mem_code[] = {
            0x48, 0x0F, 0x45, 0x85, 0xC0, 0xFC, 0xFF, 0xFF, // cmovne rax, [rbp-0x340]
            0x0F, 0x44, 0x05, 0x10, 0x00, 0x00, 0x00,       // cmove eax, [rip+0x10]
            0xC3
        };
        const auto cmov_mem_fn = ps4::lifter::X86Lifter::lift_function(
            "test_cmov_memory", cmov_mem_code, sizeof(cmov_mem_code), 0x00400000);
        assert(cmov_mem_fn.insns.size() == 3);
        assert(cmov_mem_fn.insns[0].kind == ps4::lifter::OpKind::CmovccRegMem);
        assert(cmov_mem_fn.insns[0].length == 8 && cmov_mem_fn.insns[0].dst_reg == 0);
        assert(cmov_mem_fn.insns[0].src_reg == 5 && cmov_mem_fn.insns[0].mem_disp == -0x340);
        assert(cmov_mem_fn.insns[1].kind == ps4::lifter::OpKind::CmovccRegRipMem);
        assert(cmov_mem_fn.insns[1].length == 7 && cmov_mem_fn.insns[1].scale == 4);
        assert(cmov_mem_fn.insns[1].target_addr == 0x00400000 + 8 + 7 + 0x10);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(cmov_mem_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(-832LL), &source, 8);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(0x40001FULL, &source, 4);") != std::string::npos);
    }

    // CMP r16, imm16 precisa consumir apenas dois bytes de imediato.
    {
        const uint8_t cmp16_code[] = {
            0x66, 0x41, 0x81, 0xFF, 0xA6, 0x00, // cmp r15w, 0xA6
            0x0F, 0x87, 0xA3, 0x00, 0x00, 0x00, // ja 0xA3 adiante
            0xC3
        };
        const auto cmp16_fn = ps4::lifter::X86Lifter::lift_function(
            "test_cmp_reg_imm16", cmp16_code, sizeof(cmp16_code), 0x007C21F9);
        assert(cmp16_fn.insns.size() == 3);
        assert(cmp16_fn.insns[0].kind == ps4::lifter::OpKind::CmpRegImm16);
        assert(cmp16_fn.insns[0].dst_reg == 15 && cmp16_fn.insns[0].imm == 0xA6);
        assert(cmp16_fn.insns[0].length == 6);
        assert(cmp16_fn.insns[1].length == 6 && cmp16_fn.insns[1].target_addr == 0x007C22A8);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(cmp16_fn, {});
        assert(emitted.find("const uint16_t lhs = static_cast<uint16_t>(ctx.regs[15]);") != std::string::npos);
        assert(emitted.find("const uint16_t rhs = static_cast<uint16_t>(166LL);") != std::string::npos);
    }

    // 17. Teste da Meta 36: endereçamento SIB [base + index*scale + disp]
    {
        const uint8_t sib_code[] = {
            0x48, 0x8B, 0x44, 0xB7, 0x10, // mov rax, [rdi + rsi*4 + 0x10]
            0x48, 0x89, 0x04, 0xCF,       // mov [rdi + rcx*8], rax
            0x48, 0x8D, 0x54, 0x58, 0x04, // lea rdx, [rax + rbx*2 + 4]
            0xC3                          // ret
        };
        const auto s_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sib_addr", sib_code, sizeof(sib_code), 0x00400000);
        assert(s_fn.insns.size() == 4);
        assert(s_fn.insns[0].kind == ps4::lifter::OpKind::MovRegMemSib);
        assert(s_fn.insns[0].dst_reg == 0 && s_fn.insns[0].src_reg == 7 &&
               s_fn.insns[0].index_reg == 6 && s_fn.insns[0].mem_scale == 4 && s_fn.insns[0].scale == 8 && s_fn.insns[0].imm == 16);
        assert(s_fn.insns[1].kind == ps4::lifter::OpKind::MovMemSibReg);
        assert(s_fn.insns[1].dst_reg == 7 && s_fn.insns[1].src_reg == 0 &&
               s_fn.insns[1].index_reg == 1 && s_fn.insns[1].mem_scale == 8 && s_fn.insns[1].imm == 0);
        assert(s_fn.insns[2].kind == ps4::lifter::OpKind::LeaRegSib);
        assert(s_fn.insns[2].dst_reg == 2 && s_fn.insns[2].src_reg == 0 &&
               s_fn.insns[2].index_reg == 3 && s_fn.insns[2].scale == 2 && s_fn.insns[2].imm == 4);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(s_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[7] + ctx.regs[6] * 4ULL + static_cast<int64_t>(16LL), &value, 8)") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[7] + ctx.regs[1] * 8ULL + static_cast<int64_t>(0LL), &value, 8)") != std::string::npos);
        assert(emitted.find("ctx.regs[2] = ctx.regs[0] + ctx.regs[3] * 2ULL + static_cast<int64_t>(4LL);") != std::string::npos);
    }

    // LEA SIB with no base: lea edx, [rax*4 + 0].
    {
        const uint8_t no_base_sib[] = {0x8D, 0x14, 0x85, 0x00, 0x00, 0x00, 0x00, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_lea_sib_no_base", no_base_sib, sizeof(no_base_sib), 0x00401000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::LeaRegSib);
        assert(fn.insns[0].dst_reg == 2 && fn.insns[0].src_reg == 0xFF);
        assert(fn.insns[0].index_reg == 0 && fn.insns[0].scale == 4);
        assert(fn.insns[0].imm == 0 && fn.insns[0].length == 7);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] * 4ULL + static_cast<int64_t>(0LL)") != std::string::npos);
    }

    // 18. Teste da Meta 38: neg, not, inc, dec, cdq, cqo
    {
        const uint8_t unary_code[] = {
            0x48, 0xF7, 0xD8, // neg rax
            0xF7, 0xD1,       // not ecx
            0x48, 0xFF, 0xC2, // inc rdx
            0xFF, 0xCB,       // dec ebx
            0x99,             // cdq
            0x48, 0x99,       // cqo
            0xC3              // ret
        };
        const auto u_fn = ps4::lifter::X86Lifter::lift_function(
            "test_unary_ops", unary_code, sizeof(unary_code), 0x00400000);
        assert(u_fn.insns.size() == 7);
        assert(u_fn.insns[0].kind == ps4::lifter::OpKind::NegReg && u_fn.insns[0].is_64bit && u_fn.insns[0].dst_reg == 0);
        assert(u_fn.insns[1].kind == ps4::lifter::OpKind::NotReg && !u_fn.insns[1].is_64bit && u_fn.insns[1].dst_reg == 1);
        assert(u_fn.insns[2].kind == ps4::lifter::OpKind::IncReg && u_fn.insns[2].is_64bit && u_fn.insns[2].dst_reg == 2);
        assert(u_fn.insns[3].kind == ps4::lifter::OpKind::DecReg && !u_fn.insns[3].is_64bit && u_fn.insns[3].dst_reg == 3);
        assert(u_fn.insns[4].kind == ps4::lifter::OpKind::CdqCqo && !u_fn.insns[4].is_64bit);
        assert(u_fn.insns[5].kind == ps4::lifter::OpKind::CdqCqo && u_fn.insns[5].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(u_fn, {});
        assert(emitted.find("-static_cast<int64_t>(ctx.regs[0])") != std::string::npos);
        assert(emitted.find("~static_cast<uint32_t>(ctx.regs[1])") != std::string::npos);
        assert(emitted.find("ctx.regs[2] = ctx.regs[2] + 1;") != std::string::npos);
        assert(emitted.find("static_cast<uint32_t>(ctx.regs[3]) - 1") != std::string::npos);
        assert(emitted.find("0xFFFFFFFFULL : 0ULL;") != std::string::npos);
        assert(emitted.find("~0ULL : 0ULL;") != std::string::npos);
    }

    // 19. Teste da Meta 39: div e idiv (32/64 bits)
    {
        const uint8_t div_code[] = {
            0xF7, 0xF1,       // div ecx
            0x48, 0xF7, 0xFB, // idiv rbx
            0xC3              // ret
        };
        const auto d_fn = ps4::lifter::X86Lifter::lift_function(
            "test_div_ops", div_code, sizeof(div_code), 0x00400000);
        assert(d_fn.insns.size() == 3);
        assert(d_fn.insns[0].kind == ps4::lifter::OpKind::DivReg && !d_fn.insns[0].is_64bit && d_fn.insns[0].dst_reg == 1);
        assert(d_fn.insns[1].kind == ps4::lifter::OpKind::IdivReg && d_fn.insns[1].is_64bit && d_fn.insns[1].dst_reg == 3);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(d_fn, {});
        assert(emitted.find("const uint64_t dividend =") != std::string::npos);
        assert(emitted.find("const __int128 dividend =") != std::string::npos);
        assert(emitted.find("dividend / divisor") != std::string::npos);
        assert(emitted.find("dividend % divisor") != std::string::npos);
    }

    // 20. Teste da Meta 40: conversões SSE2 (cvtsi2ss, cvtsi2sd, cvttss2si, cvttsd2si)
    {
        const uint8_t cvt_code[] = {
            0xF3, 0x0F, 0x2A, 0xC0,       // cvtsi2ss xmm0, eax
            0xF2, 0x48, 0x0F, 0x2A, 0xCB, // cvtsi2sd xmm1, rbx
            0xF3, 0x0F, 0x2C, 0xC0,       // cvttss2si eax, xmm0
            0xF2, 0x48, 0x0F, 0x2C, 0xD1, // cvttsd2si rdx, xmm1
            0xC3                          // ret
        };
        const auto cvt_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_cvt", cvt_code, sizeof(cvt_code), 0x00400000);
        assert(cvt_fn.insns.size() == 5);
        assert(cvt_fn.insns[0].kind == ps4::lifter::OpKind::Cvtsi2ssXmmReg && !cvt_fn.insns[0].is_64bit);
        assert(cvt_fn.insns[1].kind == ps4::lifter::OpKind::Cvtsi2sdXmmReg && cvt_fn.insns[1].is_64bit);
        assert(cvt_fn.insns[2].kind == ps4::lifter::OpKind::Cvttss2siRegXmm && !cvt_fn.insns[2].is_64bit);
        assert(cvt_fn.insns[3].kind == ps4::lifter::OpKind::Cvttsd2siRegXmm && cvt_fn.insns[3].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(cvt_fn, {});
        assert(emitted.find("ctx.xmm[0].f32[0] = static_cast<float>(static_cast<int32_t>(ctx.regs[0]));") != std::string::npos);
        assert(emitted.find("ctx.xmm[1].f64[0] = static_cast<double>(static_cast<int64_t>(ctx.regs[3]));") != std::string::npos);
        assert(emitted.find("ctx.regs[0] = static_cast<uint32_t>(static_cast<int32_t>(ctx.xmm[0].f32[0]));") != std::string::npos);
        assert(emitted.find("ctx.regs[2] = static_cast<uint64_t>(static_cast<int64_t>(ctx.xmm[1].f64[0]));") != std::string::npos);
    }

    // 21. Teste da Meta 47: bsf, bsr, bt
    {
        const uint8_t bit_code[] = {
            0x48, 0x0F, 0xBC, 0xC3, // bsf rax, rbx
            0x0F, 0xBD, 0xCA,       // bsr ecx, edx
            0x48, 0x0F, 0xA3, 0xD8, // bt rax, rbx
            0xC3                    // ret
        };
        const auto b_fn = ps4::lifter::X86Lifter::lift_function(
            "test_bit_ops", bit_code, sizeof(bit_code), 0x00400000);
        assert(b_fn.insns.size() == 4);
        assert(b_fn.insns[0].kind == ps4::lifter::OpKind::BsfRegReg && b_fn.insns[0].is_64bit);
        assert(b_fn.insns[0].dst_reg == 0 && b_fn.insns[0].src_reg == 3);
        assert(b_fn.insns[1].kind == ps4::lifter::OpKind::BsrRegReg && !b_fn.insns[1].is_64bit);
        assert(b_fn.insns[1].dst_reg == 1 && b_fn.insns[1].src_reg == 2);
        assert(b_fn.insns[2].kind == ps4::lifter::OpKind::BtRegReg && b_fn.insns[2].is_64bit);
        assert(b_fn.insns[2].dst_reg == 0 && b_fn.insns[2].src_reg == 3);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(b_fn, {});
        assert(emitted.find("std::countr_zero(val)") != std::string::npos);
        assert(emitted.find("31 - std::countl_zero(val)") != std::string::npos);
        assert(emitted.find("ctx.cf = ((ctx.regs[0] >> (ctx.regs[3] & 63ULL)) & 1ULL) != 0;") != std::string::npos);
    }

    // 22. Teste da Meta 48: bswap, popcnt, lzcnt, tzcnt
    {
        const uint8_t bcnt_code[] = {
            0x48, 0x0F, 0xC8,             // bswap rax
            0x0F, 0xC9,                   // bswap ecx
            0xF3, 0x48, 0x0F, 0xB8, 0xC3, // popcnt rax, rbx
            0xF3, 0x0F, 0xBD, 0xCA,       // lzcnt ecx, edx
            0xF3, 0x48, 0x0F, 0xBC, 0xD6, // tzcnt rdx, rsi
            0xC3                          // ret
        };
        const auto bc_fn = ps4::lifter::X86Lifter::lift_function(
            "test_bit_count_swap", bcnt_code, sizeof(bcnt_code), 0x00400000);
        assert(bc_fn.insns.size() == 6);
        assert(bc_fn.insns[0].kind == ps4::lifter::OpKind::BswapReg && bc_fn.insns[0].is_64bit && bc_fn.insns[0].dst_reg == 0);
        assert(bc_fn.insns[1].kind == ps4::lifter::OpKind::BswapReg && !bc_fn.insns[1].is_64bit && bc_fn.insns[1].dst_reg == 1);
        assert(bc_fn.insns[2].kind == ps4::lifter::OpKind::PopcntRegReg && bc_fn.insns[2].is_64bit);
        assert(bc_fn.insns[3].kind == ps4::lifter::OpKind::LzcntRegReg && !bc_fn.insns[3].is_64bit);
        assert(bc_fn.insns[4].kind == ps4::lifter::OpKind::TzcntRegReg && bc_fn.insns[4].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(bc_fn, {});
        assert(emitted.find("0x00000000000000FFULL") != std::string::npos);
        assert(emitted.find("0x000000FFu") != std::string::npos);
        assert(emitted.find("std::popcount(val)") != std::string::npos);
        assert(emitted.find("std::countl_zero(val)") != std::string::npos);
        assert(emitted.find("std::countr_zero(val)") != std::string::npos);
    }

    // 23. Teste da Meta 49: xchg, cmpxchg e prefixo lock
    {
        const uint8_t atomic_code[] = {
            0x48, 0x93,                   // xchg rax, rbx
            0x87, 0xCA,                   // xchg edx, ecx
            0xF0, 0x48, 0x0F, 0xB1, 0xCB, // lock cmpxchg rbx, rcx
            0xC3                          // ret
        };
        const auto a_fn = ps4::lifter::X86Lifter::lift_function(
            "test_atomic_ops", atomic_code, sizeof(atomic_code), 0x00400000);
        assert(a_fn.insns.size() == 4);
        assert(a_fn.insns[0].kind == ps4::lifter::OpKind::XchgRegReg && a_fn.insns[0].is_64bit);
        assert(a_fn.insns[0].dst_reg == 0 && a_fn.insns[0].src_reg == 3);
        assert(a_fn.insns[1].kind == ps4::lifter::OpKind::XchgRegReg && !a_fn.insns[1].is_64bit);
        assert(a_fn.insns[1].dst_reg == 2 && a_fn.insns[1].src_reg == 1);
        assert(a_fn.insns[2].kind == ps4::lifter::OpKind::CmpxchgRegReg && a_fn.insns[2].is_64bit);
        assert(a_fn.insns[2].dst_reg == 3 && a_fn.insns[2].src_reg == 1);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(a_fn, {});
        assert(emitted.find("const uint64_t tmp = ctx.regs[0];") != std::string::npos);
        assert(emitted.find("const uint32_t tmp = static_cast<uint32_t>(ctx.regs[2]);") != std::string::npos);
        assert(emitted.find("if (acc == dst)") != std::string::npos);
        assert(emitted.find("ctx.zf = acc == dst;") != std::string::npos);
    }

    // 24. Teste da Meta 50: ucomiss, ucomisd, comiss, comisd
    {
        const uint8_t fcmp_code[] = {
            0x0F, 0x2E, 0xC1,       // ucomiss xmm0, xmm1
            0x66, 0x0F, 0x2E, 0xD3, // ucomisd xmm2, xmm3
            0x0F, 0x2F, 0xC2,       // comiss xmm0, xmm2
            0x66, 0x0F, 0x2F, 0xCA, // comisd xmm1, xmm2
            0xC3                    // ret
        };
        const auto fc_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_cmp", fcmp_code, sizeof(fcmp_code), 0x00400000);
        assert(fc_fn.insns.size() == 5);
        assert(fc_fn.insns[0].kind == ps4::lifter::OpKind::UcomissXmmXmm && fc_fn.insns[0].raw_mnemonic == "ucomiss");
        assert(fc_fn.insns[1].kind == ps4::lifter::OpKind::UcomisdXmmXmm && fc_fn.insns[1].raw_mnemonic == "ucomisd");
        assert(fc_fn.insns[2].kind == ps4::lifter::OpKind::UcomissXmmXmm && fc_fn.insns[2].raw_mnemonic == "comiss");
        assert(fc_fn.insns[3].kind == ps4::lifter::OpKind::UcomisdXmmXmm && fc_fn.insns[3].raw_mnemonic == "comisd");

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fc_fn, {});
        assert(emitted.find("const float a = ctx.xmm[0].f32[0];") != std::string::npos);
        assert(emitted.find("const double a = ctx.xmm[2].f64[0];") != std::string::npos);
        assert(emitted.find("std::isnan(a) || std::isnan(b)") != std::string::npos);
    }

    // 25. Teste da Meta 51: subsd, mulsd, divsd, movd, movq
    {
        const uint8_t dbl_code[] = {
            0xF2, 0x0F, 0x5C, 0xC1,       // subsd xmm0, xmm1
            0xF2, 0x0F, 0x59, 0xD3,       // mulsd xmm2, xmm3
            0xF2, 0x0F, 0x5E, 0xC2,       // divsd xmm0, xmm2
            0x66, 0x48, 0x0F, 0x6E, 0xC3, // movq xmm0, rbx
            0x66, 0x0F, 0x7E, 0xC8,       // movd eax, xmm1
            0xC3                          // ret
        };
        const auto d_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_double_movq", dbl_code, sizeof(dbl_code), 0x00400000);
        assert(d_fn.insns.size() == 6);
        assert(d_fn.insns[0].kind == ps4::lifter::OpKind::SubsdRegReg);
        assert(d_fn.insns[1].kind == ps4::lifter::OpKind::MulsdRegReg);
        assert(d_fn.insns[2].kind == ps4::lifter::OpKind::DivsdRegReg);
        assert(d_fn.insns[3].kind == ps4::lifter::OpKind::MovqXmmReg && d_fn.insns[3].is_64bit);
        assert(d_fn.insns[4].kind == ps4::lifter::OpKind::MovqRegXmm && !d_fn.insns[4].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(d_fn, {});
        assert(emitted.find("ctx.xmm[0].f64[0] -= ctx.xmm[1].f64[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].f64[0] *= ctx.xmm[3].f64[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].f64[0] /= ctx.xmm[2].f64[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].u64[0] = ctx.regs[3];") != std::string::npos);
        assert(emitted.find("ctx.regs[0] = ctx.xmm[1].u32[0];") != std::string::npos);
    }

    // 26. Teste da Meta 52: cvtss2sd, cvtsd2ss, sqrtss, sqrtsd
    {
        const uint8_t sq_code[] = {
            0xF3, 0x0F, 0x5A, 0xC1, // cvtss2sd xmm0, xmm1
            0xF2, 0x0F, 0x5A, 0xD3, // cvtsd2ss xmm2, xmm3
            0xF3, 0x0F, 0x51, 0xC0, // sqrtss xmm0, xmm0
            0xF2, 0x0F, 0x51, 0xD2, // sqrtsd xmm2, xmm2
            0xC3                    // ret
        };
        const auto sq_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_cvt_sqrt", sq_code, sizeof(sq_code), 0x00400000);
        assert(sq_fn.insns.size() == 5);
        assert(sq_fn.insns[0].kind == ps4::lifter::OpKind::Cvtss2sdXmmXmm);
        assert(sq_fn.insns[1].kind == ps4::lifter::OpKind::Cvtsd2ssXmmXmm);
        assert(sq_fn.insns[2].kind == ps4::lifter::OpKind::SqrtssXmmXmm);
        assert(sq_fn.insns[3].kind == ps4::lifter::OpKind::SqrtsdXmmXmm);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(sq_fn, {});
        assert(emitted.find("ctx.xmm[0].f64[0] = static_cast<double>(ctx.xmm[1].f32[0]);") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].f32[0] = static_cast<float>(ctx.xmm[3].f64[0]);") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].f32[0] = std::sqrt(ctx.xmm[0].f32[0]);") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].f64[0] = std::sqrt(ctx.xmm[2].f64[0]);") != std::string::npos);
    }

    // 27. Teste da Meta 53: movss/movsd com operando de memória [base + disp]
    {
        const uint8_t ssemem_code[] = {
            0xF3, 0x0F, 0x10, 0x47, 0x10,       // movss xmm0, [rdi + 0x10]
            0xF3, 0x0F, 0x11, 0x4C, 0x24, 0x20, // movss [rsp + 0x20], xmm1
            0xF2, 0x0F, 0x10, 0x55, 0xF8,       // movsd xmm2, [rbp - 8]
            0xF2, 0x0F, 0x11, 0x18,             // movsd [rax], xmm3
            0xC3                                // ret
        };
        const auto sm_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_mem_ops", ssemem_code, sizeof(ssemem_code), 0x00400000);
        assert(sm_fn.insns.size() == 5);
        assert(sm_fn.insns[0].kind == ps4::lifter::OpKind::MovssXmmMem && sm_fn.insns[0].imm == 16);
        assert(sm_fn.insns[1].kind == ps4::lifter::OpKind::MovssMemXmm && sm_fn.insns[1].dst_reg == 4 && sm_fn.insns[1].imm == 32);
        assert(sm_fn.insns[2].kind == ps4::lifter::OpKind::MovsdXmmMem && sm_fn.insns[2].src_reg == 5 && sm_fn.insns[2].imm == -8);
        assert(sm_fn.insns[3].kind == ps4::lifter::OpKind::MovsdMemXmm && sm_fn.insns[3].dst_reg == 0 && sm_fn.insns[3].imm == 0);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(sm_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[7] + static_cast<int64_t>(16LL), &ctx.xmm[0].u32[0], 4);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[4] + static_cast<int64_t>(32LL), &ctx.xmm[1].u32[0], 4);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(-8LL), &ctx.xmm[2].u64[0], 8);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[0] + static_cast<int64_t>(0LL), &ctx.xmm[3].u64[0], 8);") != std::string::npos);
    }

    // 28. Teste da Meta 54: movaps, movups, movdqa, movdqu (128-bit)
    {
        const uint8_t vec_code[] = {
            0x0F, 0x28, 0x47, 0x10,             // movaps xmm0, [rdi + 0x10]
            0x0F, 0x11, 0x4C, 0x24, 0x20,       // movups [rsp + 0x20], xmm1
            0x66, 0x0F, 0x6F, 0x10,             // movdqa xmm2, [rax]
            0xF3, 0x0F, 0x7F, 0x5D, 0xF0,       // movdqu [rbp - 0x10], xmm3
            0xC3                                // ret
        };
        const auto v_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_vec128_mem", vec_code, sizeof(vec_code), 0x00400000);
        assert(v_fn.insns.size() == 5);
        assert(v_fn.insns[0].kind == ps4::lifter::OpKind::MovXmm128Mem && v_fn.insns[0].raw_mnemonic == "movaps");
        assert(v_fn.insns[1].kind == ps4::lifter::OpKind::MovMemXmm128 && v_fn.insns[1].raw_mnemonic == "movups");
        assert(v_fn.insns[2].kind == ps4::lifter::OpKind::MovXmm128Mem && v_fn.insns[2].raw_mnemonic == "movdqa");
        assert(v_fn.insns[3].kind == ps4::lifter::OpKind::MovMemXmm128 && v_fn.insns[3].raw_mnemonic == "movdqu");

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(v_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[7] + static_cast<int64_t>(16LL), &ctx.xmm[0], 16);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[4] + static_cast<int64_t>(32LL), &ctx.xmm[1], 16);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[0] + static_cast<int64_t>(0LL), &ctx.xmm[2], 16);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[5] + static_cast<int64_t>(-16LL), &ctx.xmm[3], 16);") != std::string::npos);
    }

    // 29. Teste da Meta 55: vetores empacotados SSE (addps, subps, mulps, divps, andps, orps)
    {
        const uint8_t vecop_code[] = {
            0x0F, 0x58, 0xC1, // addps xmm0, xmm1
            0x0F, 0x5C, 0xD3, // subps xmm2, xmm3
            0x0F, 0x59, 0xC2, // mulps xmm0, xmm2
            0x0F, 0x5E, 0xCB, // divps xmm1, xmm3
            0x0F, 0x54, 0xC1, // andps xmm0, xmm1
            0x0F, 0x56, 0xD3, // orps xmm2, xmm3
            0xC3              // ret
        };
        const auto vo_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_packed_ps", vecop_code, sizeof(vecop_code), 0x00400000);
        assert(vo_fn.insns.size() == 7);
        assert(vo_fn.insns[0].kind == ps4::lifter::OpKind::AddpsRegReg);
        assert(vo_fn.insns[1].kind == ps4::lifter::OpKind::SubpsRegReg);
        assert(vo_fn.insns[2].kind == ps4::lifter::OpKind::MulpsRegReg);
        assert(vo_fn.insns[3].kind == ps4::lifter::OpKind::DivpsRegReg);
        assert(vo_fn.insns[4].kind == ps4::lifter::OpKind::AndpsRegReg);
        assert(vo_fn.insns[5].kind == ps4::lifter::OpKind::OrpsRegReg);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(vo_fn, {});
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[0].f32[i] += ctx.xmm[1].f32[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[2].f32[i] -= ctx.xmm[3].f32[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[0].f32[i] *= ctx.xmm[2].f32[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[1].f32[i] /= ctx.xmm[3].f32[i];") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].u64[0] &= ctx.xmm[1].u64[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].u64[1] |= ctx.xmm[3].u64[1];") != std::string::npos);
    }

    // 30. Teste da Meta 56: shufps e pshufd
    {
        const uint8_t shuf_code[] = {
            0x0F, 0xC6, 0xC1, 0xE4,       // shufps xmm0, xmm1, 0xE4 (0,1,2,3)
            0x66, 0x0F, 0x70, 0xD3, 0x00, // pshufd xmm2, xmm3, 0x00 (splat lane 0)
            0xC3                          // ret
        };
        const auto sh_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_shuffle", shuf_code, sizeof(shuf_code), 0x00400000);
        assert(sh_fn.insns.size() == 3);
        assert(sh_fn.insns[0].kind == ps4::lifter::OpKind::ShufpsXmmImm && sh_fn.insns[0].imm == 0xE4);
        assert(sh_fn.insns[1].kind == ps4::lifter::OpKind::PshufdXmmImm && sh_fn.insns[1].imm == 0x00);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(sh_fn, {});
        assert(emitted.find("ctx.xmm[0].u32[0], ctx.xmm[0].u32[1], ctx.xmm[1].u32[2], ctx.xmm[1].u32[3]") != std::string::npos);
        assert(emitted.find("ctx.xmm[3].u32[0], ctx.xmm[3].u32[0], ctx.xmm[3].u32[0], ctx.xmm[3].u32[0]") != std::string::npos);
    }

    // Meta 168: PSHUFB SSSE3 register and memory forms.
    {
        const uint8_t reg_code[] = {0x66, 0x0F, 0x38, 0x00, 0xC1}; // pshufb xmm0, xmm1
        const auto reg = ps4::lifter::X86Lifter::decode_one(reg_code, sizeof(reg_code), 0x1000);
        assert(reg.kind == ps4::lifter::OpKind::PshufbXmmReg);
        assert(reg.dst_reg == 0 && reg.src_reg == 1 && reg.length == sizeof(reg_code));
        const uint8_t mem_code[] = {0x66, 0x0F, 0x38, 0x00, 0x48, 0x10}; // pshufb xmm1, [rax+16]
        const auto mem = ps4::lifter::X86Lifter::decode_one(mem_code, sizeof(mem_code), 0x2000);
        assert(mem.kind == ps4::lifter::OpKind::PshufbXmmMem);
        assert(mem.dst_reg == 1 && mem.src_reg == 0 && mem.mem_disp == 16);
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_pshufb", reg_code, sizeof(reg_code), 0x1000);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("(ctl & 0x80) ? 0 : dst[ctl & 0x0F]") != std::string::npos);
    }

    // Meta 170: MOVBE load/store widths and RIP-relative memory addressing.
    {
        const uint8_t load32[] = {0x0F, 0x38, 0xF0, 0x08}; // movbe ecx, [rax]
        const auto l32 = ps4::lifter::X86Lifter::decode_one(load32, sizeof(load32), 0x3000);
        assert(l32.kind == ps4::lifter::OpKind::MovbeRegMem && l32.dst_reg == 1 && l32.imm == 4);
        const uint8_t load16[] = {0x66, 0x0F, 0x38, 0xF0, 0x48, 0x10};
        const auto l16 = ps4::lifter::X86Lifter::decode_one(load16, sizeof(load16), 0x3000);
        assert(l16.kind == ps4::lifter::OpKind::MovbeRegMem && l16.imm == 2 && l16.mem_disp == 16);
        const uint8_t store64_rip[] = {0x48, 0x0F, 0x38, 0xF1, 0x0D, 0x10, 0, 0, 0};
        const auto s64 = ps4::lifter::X86Lifter::decode_one(store64_rip, sizeof(store64_rip), 0x4000);
        assert(s64.kind == ps4::lifter::OpKind::MovbeMemReg && s64.imm == 8 && s64.src_reg == 0xFF);
        assert(s64.target_addr == 0x4010 + sizeof(store64_rip));
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_movbe", load16, sizeof(load16), 0x3000);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("value = (value << 8) | raw[i]") != std::string::npos);
    }

    // Meta 171: short accumulator ADD EAX, imm32 semantics.
    {
        const uint8_t add_code[] = {0x05, 0xFF, 0xFF, 0xFF, 0xFF};
        const auto add = ps4::lifter::X86Lifter::decode_one(add_code, sizeof(add_code), 0x5000);
        assert(add.kind == ps4::lifter::OpKind::AddEaxImm32);
        assert(add.imm == 0xFFFFFFFFULL && add.length == sizeof(add_code));
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_add_eax_imm32", add_code, sizeof(add_code), 0x5000);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("const uint32_t res = static_cast<uint32_t>(wide)") != std::string::npos);
        assert(emitted.find("ctx.cf = (wide >> 32) != 0") != std::string::npos);
        assert(emitted.find("ctx.of = ((~(lhs ^ rhs) & (lhs ^ res)") != std::string::npos);
    }

    // Meta 284: short accumulator OR EAX, imm32 keeps the instruction stream aligned.
    {
        const uint8_t or_code[] = {0x0D, 0x00, 0x40, 0x92, 0x00};
        const auto decoded = ps4::lifter::X86Lifter::decode_one(or_code, sizeof(or_code), 0x2257BF);
        assert(decoded.kind == ps4::lifter::OpKind::OrRegImm32);
        assert(decoded.dst_reg == 0 && !decoded.is_64bit);
        assert(decoded.imm == 0x924000 && decoded.length == sizeof(or_code));
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_or_eax_imm32", or_code, sizeof(or_code), 0x2257BF);
        assert(fn.insns.size() == 1);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] | static_cast<uint64_t>(9584640LL)") != std::string::npos);
    }

    // Meta 303: ADD AL, imm8 preserves the upper RAX bits and updates byte flags.
    {
        const uint8_t add_code[] = {0x04, 0xBF}; // add al, 0xbf
        const auto decoded = ps4::lifter::X86Lifter::decode_one(add_code, sizeof(add_code), 0x7F0C5);
        assert(decoded.kind == ps4::lifter::OpKind::AddAlImm8);
        assert(decoded.imm == 0xBF && decoded.length == sizeof(add_code));
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_add_al_imm8", add_code, sizeof(add_code), 0x7F0C5);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] = (ctx.regs[0] & ~0xFFULL) | res") != std::string::npos);
        assert(emitted.find("ctx.cf = wide > 0xFF") != std::string::npos);
        assert(emitted.find("ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80U)") != std::string::npos);
    }

    // Meta 286: SUB r32,r32 must zero-extend its result and set flags for JGE.
    {
        const uint8_t sub_code[] = {0x29, 0xF0}; // sub eax, esi
        const auto decoded = ps4::lifter::X86Lifter::decode_one(sub_code, sizeof(sub_code), 0x362C7A);
        assert(decoded.kind == ps4::lifter::OpKind::SubRegReg);
        assert(decoded.dst_reg == 0 && decoded.src_reg == 6);
        assert(!decoded.is_64bit && decoded.length == sizeof(sub_code));
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_sub_eax_esi_flags", sub_code, sizeof(sub_code), 0x362C7A);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("const uint32_t lhs = static_cast<uint32_t>(ctx.regs[0])") != std::string::npos);
        assert(emitted.find("ctx.regs[0] = res") != std::string::npos);
        assert(emitted.find("ctx.cf = (lhs < rhs)") != std::string::npos);
        assert(emitted.find("ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80000000U)") != std::string::npos);
        assert(emitted.find("ctx.pf = ((0x9669U") != std::string::npos);
    }

    // Meta 282: ADD RCX, imm8 updates flags consumed by the following JE.
    {
        const uint8_t add_code[] = {0x48, 0x83, 0xC1, 0x20}; // add rcx, 32
        const auto add = ps4::lifter::X86Lifter::decode_one(add_code, sizeof(add_code), 0x19965C);
        assert(add.kind == ps4::lifter::OpKind::AddRegImm32);
        assert(add.dst_reg == 1 && add.is_64bit && add.imm == 32 && add.length == sizeof(add_code));
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_add_rcx_imm8_flags", add_code, sizeof(add_code), 0x19965C);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[1] = res;") != std::string::npos);
        assert(emitted.find("ctx.zf = (res == 0)") != std::string::npos);
        assert(emitted.find("ctx.cf = res < lhs") != std::string::npos);
        assert(emitted.find("ctx.of = (((lhs ^ res) & (rhs ^ res)") != std::string::npos);
        assert(emitted.find("ctx.pf = ((0x9669U") != std::string::npos);
    }

    // Meta 310: ADD reg, reg updates flags consumed by a following conditional jump.
    {
        const uint8_t add64_code[] = {
            0x48, 0x01, 0xC2, // add rdx, rax
            0x74, 0x01,       // je +1
            0xC3, 0xC3
        };
        const auto add64 = ps4::lifter::X86Lifter::decode_one(add64_code, sizeof(add64_code), 0x1A97BF);
        assert(add64.kind == ps4::lifter::OpKind::AddRegReg);
        assert(add64.dst_reg == 2 && add64.src_reg == 0 && add64.is_64bit);
        const auto fn64 = ps4::lifter::X86Lifter::lift_function(
            "test_add_rdx_rax_flags", add64_code, sizeof(add64_code), 0x1A97BF);
        const std::string emitted64 = ps4::emitter::CppEmitter::emit_function_cpp(fn64, {});
        const size_t zf64 = emitted64.find("ctx.zf = (res == 0)");
        const size_t je64 = emitted64.find("if (ctx.zf) goto");
        assert(zf64 != std::string::npos && je64 != std::string::npos && zf64 < je64);
        assert(emitted64.find("ctx.cf = res < lhs") != std::string::npos);
        assert(emitted64.find("ctx.of = (((lhs ^ res) & (rhs ^ res) & 0x8000000000000000ULL)") != std::string::npos);
        assert(emitted64.find("ctx.pf = ((0x9669U") != std::string::npos);

        const uint8_t add32_code[] = {0x01, 0xD0}; // add eax, edx
        const auto add32 = ps4::lifter::X86Lifter::decode_one(add32_code, sizeof(add32_code), 0x1A97BF);
        assert(add32.kind == ps4::lifter::OpKind::AddRegReg);
        assert(add32.dst_reg == 0 && add32.src_reg == 2 && !add32.is_64bit);
        const auto fn32 = ps4::lifter::X86Lifter::lift_function(
            "test_add_eax_edx_flags", add32_code, sizeof(add32_code), 0x1A97BF);
        const std::string emitted32 = ps4::emitter::CppEmitter::emit_function_cpp(fn32, {});
        assert(emitted32.find("const uint64_t wide = static_cast<uint64_t>(lhs) + rhs") != std::string::npos);
        assert(emitted32.find("ctx.regs[0] = res") != std::string::npos);
        assert(emitted32.find("ctx.cf = (wide >> 32) != 0") != std::string::npos);
        assert(emitted32.find("ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80000000U)") != std::string::npos);
    }

    // Meta 172: TEST byte register/memory forms and AH high-byte selection.
    {
        const uint8_t reg_code[] = {0x84, 0xE0}; // test al, ah
        const auto reg = ps4::lifter::X86Lifter::decode_one(reg_code, sizeof(reg_code), 0x6000);
        assert(reg.kind == ps4::lifter::OpKind::TestByteRegReg);
        assert(reg.dst_reg == 0 && !reg.dst_byte_high && reg.src_reg == 0 && reg.src_byte_high);
        const uint8_t mem_code[] = {0x84, 0x48, 0x10}; // test byte ptr [rax+16], cl
        const auto mem = ps4::lifter::X86Lifter::decode_one(mem_code, sizeof(mem_code), 0x6000);
        assert(mem.kind == ps4::lifter::OpKind::TestByteMemReg);
        assert(mem.dst_reg == 0 && mem.src_reg == 1 && mem.mem_disp == 16);
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_byte_test", mem_code, sizeof(mem_code), 0x6000);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("const uint8_t res = lhs & rhs") != std::string::npos);
        assert(emitted.find("ctx.cf = false; ctx.of = false") != std::string::npos);
    }

    // 31. Teste da Meta 57: minss, maxss, minsd, maxsd, minps, maxps
    {
        const uint8_t mm_code[] = {
            0xF3, 0x0F, 0x5D, 0xC1, // minss xmm0, xmm1
            0xF3, 0x0F, 0x5F, 0xD3, // maxss xmm2, xmm3
            0xF2, 0x0F, 0x5D, 0xC1, // minsd xmm0, xmm1
            0xF2, 0x0F, 0x5F, 0xD3, // maxsd xmm2, xmm3
            0x0F, 0x5D, 0xC1,       // minps xmm0, xmm1
            0x0F, 0x5F, 0xD3,       // maxps xmm2, xmm3
            0xC3                    // ret
        };
        const auto mm_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_minmax", mm_code, sizeof(mm_code), 0x00400000);
        assert(mm_fn.insns.size() == 7);
        assert(mm_fn.insns[0].kind == ps4::lifter::OpKind::MinssXmmXmm);
        assert(mm_fn.insns[1].kind == ps4::lifter::OpKind::MaxssXmmXmm);
        assert(mm_fn.insns[2].kind == ps4::lifter::OpKind::MinsdXmmXmm);
        assert(mm_fn.insns[3].kind == ps4::lifter::OpKind::MaxsdXmmXmm);
        assert(mm_fn.insns[4].kind == ps4::lifter::OpKind::MinpsXmmXmm);
        assert(mm_fn.insns[5].kind == ps4::lifter::OpKind::MaxpsXmmXmm);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(mm_fn, {});
        assert(emitted.find("ctx.xmm[0].f32[0] = (ctx.xmm[0].f32[0] < ctx.xmm[1].f32[0])") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].f64[0] = (ctx.xmm[2].f64[0] > ctx.xmm[3].f64[0])") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[0].f32[i] = (ctx.xmm[0].f32[i] < ctx.xmm[1].f32[i])") != std::string::npos);
    }

    // Meta 460: scalar VEX min/max register and memory forms.
    {
        const uint8_t vex_minmax_code[] = {
            0xC5, 0xFB, 0x5D, 0xC9, // vminsd xmm1, xmm0, xmm1
            0xC5, 0xFA, 0x5D, 0x03, // vminss xmm0, xmm0, dword ptr [rbx]
            0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_vex_scalar_minmax", vex_minmax_code, sizeof(vex_minmax_code), 0x00400000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexScalarFloat3Op);
        assert(fn.insns[0].scale == 0x5D && fn.insns[0].is_64bit);
        assert(fn.insns[0].dst_reg == 1 && fn.insns[0].index_reg == 0 && fn.insns[0].src_reg == 1);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexScalarFloat3OpMem);
        assert(fn.insns[1].scale == 0x5D && !fn.insns[1].is_64bit);
        assert(fn.insns[1].dst_reg == 0 && fn.insns[1].index_reg == 0 && fn.insns[1].src_reg == 3);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("std::isnan(lhs) || std::isnan(rhs) || lhs == rhs") != std::string::npos);
        assert(emitted.find("ctx.xmm[1] = ctx.xmm[0]") != std::string::npos);
        assert(emitted.find("ctx.ymm_hi[1] = {}") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[3] + static_cast<int64_t>(0LL), &rhs, 4)") != std::string::npos);
    }

    // 32. Teste da Meta 58: acesso de memória 8-bit e 16-bit (0x88, 0x8A, 0x66 0x89, movzx [base+disp])
    {
        const uint8_t sz_code[] = {
            0x88, 0x47, 0x04,       // mov byte ptr [rdi + 4], al
            0x8A, 0x4E, 0x08,       // mov cl, byte ptr [rsi + 8]
            0x66, 0x89, 0x54, 0x24, 0x10, // mov word ptr [rsp + 0x10], dx
            0x0F, 0xB6, 0x00,       // movzx eax, byte ptr [rax]
            0x0F, 0xB7, 0x5D, 0xFE, // movzx ebx, word ptr [rbp - 2]
            0xC3                    // ret
        };
        const auto sz_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sized_mem", sz_code, sizeof(sz_code), 0x00400000);
        assert(sz_fn.insns.size() == 6);
        assert(sz_fn.insns[0].kind == ps4::lifter::OpKind::MovSizedMemReg && sz_fn.insns[0].scale == 1);
        assert(sz_fn.insns[1].kind == ps4::lifter::OpKind::MovSizedRegMem && sz_fn.insns[1].scale == 1);
        assert(sz_fn.insns[2].kind == ps4::lifter::OpKind::MovSizedMemReg && sz_fn.insns[2].scale == 2 && sz_fn.insns[2].dst_reg == 4);
        assert(sz_fn.insns[3].kind == ps4::lifter::OpKind::MovSizedRegMem && sz_fn.insns[3].scale == 1);
        assert(sz_fn.insns[4].kind == ps4::lifter::OpKind::MovSizedRegMem && sz_fn.insns[4].scale == 2 && sz_fn.insns[4].imm == -2);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(sz_fn, {});
        assert(emitted.find("mem.write_bytes(ctx.regs[7] + static_cast<int64_t>(4LL), &tmp, 1);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[6] + static_cast<int64_t>(8LL), &tmp, 1);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[4] + static_cast<int64_t>(16LL), &tmp, 2);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(-2LL), &tmp, 2);") != std::string::npos);
    }

    // 33. Teste da Meta 59: largura explícita 32-bit vs 64-bit em mov [base+disp]
    {
        const uint8_t m32_code[] = {
            0x8B, 0x47, 0x04,       // mov eax, [rdi + 4]   (4 bytes)
            0x89, 0x4E, 0x0C,       // mov [rsi + 12], ecx  (4 bytes)
            0x48, 0x8B, 0x47, 0x08, // mov rax, [rdi + 8]   (8 bytes)
            0xC3                    // ret
        };
        const auto m32_fn = ps4::lifter::X86Lifter::lift_function(
            "test_mem32_vs_64", m32_code, sizeof(m32_code), 0x00400000);
        assert(m32_fn.insns.size() == 4);
        assert(m32_fn.insns[0].kind == ps4::lifter::OpKind::MovSizedRegMem && m32_fn.insns[0].scale == 4);
        assert(m32_fn.insns[1].kind == ps4::lifter::OpKind::MovSizedMemReg && m32_fn.insns[1].scale == 4);
        assert(m32_fn.insns[2].kind == ps4::lifter::OpKind::MovRegMemDisp);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m32_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[7] + static_cast<int64_t>(4LL), &tmp, 4);") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[6] + static_cast<int64_t>(12LL), &tmp, 4);") != std::string::npos);
        assert(emitted.find("mem.read64(ctx.regs[7] + static_cast<int64_t>(8LL));") != std::string::npos);
    }

    // 34. Teste da Meta 60: add/sub/cmp r, [base+disp] e cmp [base+disp], imm8
    {
        const uint8_t alumem_code[] = {
            0x48, 0x03, 0x47, 0x08, // add rax, [rdi + 8]
            0x2B, 0x4E, 0x04,       // sub ecx, [rsi + 4]
            0x48, 0x3B, 0x45, 0xF8, // cmp rax, [rbp - 8]
            0x83, 0x3F, 0x00,       // cmp dword ptr [rdi], 0
            0xC3                    // ret
        };
        const auto am_fn = ps4::lifter::X86Lifter::lift_function(
            "test_alu_mem", alumem_code, sizeof(alumem_code), 0x00400000);
        assert(am_fn.insns.size() == 5);
        assert(am_fn.insns[0].kind == ps4::lifter::OpKind::AddRegMem && am_fn.insns[0].is_64bit && am_fn.insns[0].imm == 8);
        assert(am_fn.insns[1].kind == ps4::lifter::OpKind::SubRegMem && !am_fn.insns[1].is_64bit && am_fn.insns[1].imm == 4);
        assert(am_fn.insns[2].kind == ps4::lifter::OpKind::CmpRegMem && am_fn.insns[2].is_64bit && am_fn.insns[2].imm == -8);
        assert(am_fn.insns[3].kind == ps4::lifter::OpKind::CmpMemImm && !am_fn.insns[3].is_64bit && am_fn.insns[3].imm == 0);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(am_fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[7] + static_cast<int64_t>(8LL), &rhs, 8);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[6] + static_cast<int64_t>(4LL), &rhs, 4);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(-8LL), &rhs, 8);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(ctx.regs[7] + static_cast<int64_t>(0LL), &raw, 4);") != std::string::npos);
    }

    // Meta 283: AND r32, r/m32 no caminho de seleção de blocos do alocador Limbo.
    {
        const uint8_t code[] = {
            0x23, 0x54, 0x8F, 0x2C, // and edx, [rdi + rcx*4 + 0x2c]
            0x75, 0x01,             // jne +1 (consome as flags do AND)
            0x90, 0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_and_reg_sib", code, sizeof(code), 0x1993EE);
        assert(!fn.insns.empty());
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AndRegMem);
        assert(fn.insns[0].dst_reg == 2 && fn.insns[0].src_reg == 7);
        assert(fn.insns[0].mem_index == 1 && fn.insns[0].mem_scale == 4 && fn.insns[0].imm == 0x2C);
        assert(fn.insns[0].length == 4 && !fn.insns[0].is_64bit);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[2]) & static_cast<uint32_t>(rhs)") != std::string::npos);
        assert(emitted.find("ctx.cf = false; ctx.of = false;") != std::string::npos);
    }

    // Meta 283: ANDN BMI1 com SIB e AND r/m32, r32 usados pelo mesmo alocador.
    {
        const uint8_t andn_code[] = {
            0xC4, 0xA2, 0x48, 0xF2, 0x4C, 0x87, 0x2C, // andn ecx, esi, [rdi+r8*4+0x2c]
            0xC3
        };
        const auto andn = ps4::lifter::X86Lifter::lift_function("test_andn_sib", andn_code, sizeof(andn_code), 0x2000);
        assert(andn.insns.size() == 2 && andn.insns[0].kind == ps4::lifter::OpKind::VexAndnMem);
        assert(andn.insns[0].dst_reg == 1 && andn.insns[0].index_reg == 6 && andn.insns[0].src_reg == 7);
        assert(andn.insns[0].mem_index == 8 && andn.insns[0].mem_scale == 4 && andn.insns[0].mem_disp == 0x2C);
        assert(andn.insns[0].length == 7 && !andn.insns[0].is_64bit);
        const auto andn_emitted = ps4::emitter::CppEmitter::emit_function_cpp(andn, {});
        assert(andn_emitted.find("static_cast<uint32_t>(~ctx.regs[6]) & source") != std::string::npos);
        assert(andn_emitted.find("mem.read32(ctx.regs[7] + ctx.regs[8] * 4ULL") != std::string::npos);

        const uint8_t and_mem_code[] = {0x21, 0x47, 0x28, 0xC3}; // and [rdi+0x28], eax
        const auto and_mem = ps4::lifter::X86Lifter::lift_function("test_and_mem_reg", and_mem_code,
                                                                    sizeof(and_mem_code), 0x3000);
        assert(and_mem.insns.size() == 2 && and_mem.insns[0].kind == ps4::lifter::OpKind::AndMemReg);
        assert(and_mem.insns[0].dst_reg == 7 && and_mem.insns[0].src_reg == 0 && and_mem.insns[0].mem_disp == 0x28);
        const auto and_mem_emitted = ps4::emitter::CppEmitter::emit_function_cpp(and_mem, {});
        assert(and_mem_emitted.find("mem.write_bytes(ctx.regs[7] + static_cast<int64_t>(40LL), &res, 4)") != std::string::npos);

        const uint8_t sub_mem_code[] = {0x48, 0x29, 0x47, 0x20, 0xC3}; // sub qword ptr [rdi+0x20], rax
        const auto sub_mem = ps4::lifter::X86Lifter::lift_function("test_sub_mem_reg", sub_mem_code,
                                                                    sizeof(sub_mem_code), 0x4000);
        assert(sub_mem.insns.size() == 2 && sub_mem.insns[0].kind == ps4::lifter::OpKind::SubMemReg);
        assert(sub_mem.insns[0].dst_reg == 7 && sub_mem.insns[0].src_reg == 0);
        assert(sub_mem.insns[0].mem_disp == 0x20 && sub_mem.insns[0].is_64bit);
        const auto sub_mem_emitted = ps4::emitter::CppEmitter::emit_function_cpp(sub_mem, {});
        assert(sub_mem_emitted.find("mem.write_bytes(ctx.regs[7] + static_cast<int64_t>(32LL), &res, 8)") != std::string::npos);
        assert(sub_mem_emitted.find("ctx.cf = (lhs < rhs)") != std::string::npos);

        const uint8_t xor_byte_code[] = {0x30, 0xDB, 0xC3}; // xor bl, bl
        const auto xor_byte = ps4::lifter::X86Lifter::lift_function("test_xor_byte_reg", xor_byte_code,
                                                                     sizeof(xor_byte_code), 0x5000);
        assert(xor_byte.insns.size() == 2 && xor_byte.insns[0].kind == ps4::lifter::OpKind::XorByteRegReg);
        assert(xor_byte.insns[0].dst_reg == 3 && xor_byte.insns[0].src_reg == 3);
        const auto xor_byte_emitted = ps4::emitter::CppEmitter::emit_function_cpp(xor_byte, {});
        assert(xor_byte_emitted.find("static_cast<uint8_t>(lhs ^ rhs)") != std::string::npos);
    }

    // Meta 196: comparação RIP relativa de 32 e 64 bits.
    {
        const uint8_t code[] = {
            0x48, 0x3B, 0x1D, 0xF9, 0xFF, 0xFF, 0xFF,
            0x3B, 0x05, 0x10, 0x00, 0x00, 0x00, 0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_cmp_rip", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::CmpRegRipRel && fn.insns[0].is_64bit);
        assert(fn.insns[0].target_addr == 0x1000 && fn.insns[0].dst_reg == 3 && fn.insns[0].length == 7);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::CmpRegRipRel && !fn.insns[1].is_64bit);
        assert(fn.insns[1].target_addr == 0x101D && fn.insns[1].length == 6);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x1000ULL, &rhs, 8)") != std::string::npos);
        assert(emitted.find("mem.read_bytes(0x101DULL, &rhs, 4)") != std::string::npos);
    }

    // Meta 221: CMP de bytes preserva registradores altos e REX.
    {
        const uint8_t code[] = {0x45, 0x38, 0xC8, 0x38, 0xCC, 0x3A, 0xC1, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_cmp_bytes", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 4 && fn.insns[0].kind == ps4::lifter::OpKind::CmpByteRegReg);
        assert(fn.insns[0].dst_reg == 8 && fn.insns[0].src_reg == 9);
        assert(fn.insns[1].dst_reg == 0 && fn.insns[1].dst_byte_high && fn.insns[1].src_reg == 1);
        assert(fn.insns[2].dst_reg == 0 && fn.insns[2].src_reg == 1);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("static_cast<uint8_t>(ctx.regs[0] >> 8)") != std::string::npos);
        assert(emitted.find("ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80)") != std::string::npos);
    }

    // Meta 220: MOVSX de memória preserva o tamanho e a extensão de sinal.
    {
        const uint8_t code[] = {0x48, 0x0F, 0xBE, 0x8D, 0x88, 0xFD, 0xFF, 0xFF,
                                0x0F, 0xBF, 0x05, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_movsx_mem", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3 && fn.insns[0].kind == ps4::lifter::OpKind::MovsxSizedRegMem);
        assert(fn.insns[0].is_64bit && fn.insns[0].scale == 1 && fn.insns[0].mem_disp == -632);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::MovsxSizedRipMem && fn.insns[1].scale == 2);
        assert(!fn.insns[1].is_64bit && fn.insns[1].target_addr == 0x101F);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("int8_t value{}; mem.read_bytes(ctx.regs[5]") != std::string::npos);
        assert(emitted.find("int16_t value{}; mem.read_bytes(0x101FULL") != std::string::npos);
    }

    // Meta 219: CMP AL, imm8 calcula as flags de subtração.
    {
        const uint8_t code[] = {0x3C, 0x01, 0x74, 0x00, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_cmp_al", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::CmpRegImm8);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].imm == 1 && fn.insns[0].length == 2);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.sf = (res & 0x80)") != std::string::npos);
        assert(emitted.find("ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80)") != std::string::npos);
    }

    // Meta 218: VMOVDQU YMM usa 32 bytes.
    {
        const uint8_t code[] = {0xC5, 0xFE, 0x6F, 0x05, 0x10, 0, 0, 0,
                                0xC5, 0xFE, 0x7F, 0x45, 0xE0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vmovdqu_ymm", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3 && fn.insns[0].kind == ps4::lifter::OpKind::VexYmmLoad);
        assert(fn.insns[0].target_addr == 0x1018 && fn.insns[0].index_reg == 0xFF);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexYmmStore && fn.insns[1].mem_disp == -32);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes((0x1018ULL) + 16, &ctx.ymm_hi[0], 16)") != std::string::npos);
    }

    // Meta 214: VMOVUPD YMM preserva 32 bytes na memória.
    {
        const uint8_t code[] = {0xC5, 0xFD, 0x11, 0x45, 0xB4,
                                0xC5, 0xFD, 0x10, 0x05, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_ymmmov", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3 && fn.insns[0].kind == ps4::lifter::OpKind::VexYmmStore);
        assert(fn.insns[0].index_reg == 5 && fn.insns[0].mem_disp == -76 && fn.insns[0].src_reg == 0);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexYmmLoad && fn.insns[1].target_addr == 0x101D);
        assert(fn.insns[1].index_reg == 0xFF);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("&ctx.ymm_hi[0], 16)") != std::string::npos);
        assert(emitted.find("ctx.regs[5] + static_cast<int64_t>(-76LL)") != std::string::npos);
    }

    // Meta 213: VSHUFPD YMM seleciona cada par de doubles separadamente.
    {
        const uint8_t code[] = {0xC5, 0xFD, 0xC6, 0xC1, 0x02, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vshufpd", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexShufpdRegImm);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].index_reg == 0 && fn.insns[0].src_reg == 1);
        assert(fn.insns[0].scale == 32 && fn.insns[0].imm == 2);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.xmm[0].u64[1] = b0.u64[1]") != std::string::npos);
        assert(emitted.find("ctx.ymm_hi[0].u64[0] = a1.u64[0]") != std::string::npos);
    }

    // Meta 212: VINSERTF128 substitui uma metade sem perder os operandos.
    {
        const uint8_t code[] = {0xC4, 0xE3, 0x75, 0x18, 0xC0, 0x01, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vinsertf128", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexInsertf128RegImm);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].index_reg == 1 && fn.insns[0].src_reg == 0);
        assert(fn.insns[0].imm == 1 && fn.insns[0].length == 6);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.xmm[0] = low; ctx.ymm_hi[0] = insert") != std::string::npos);
    }

    // Meta 211: VINSERTPS seleciona uma pista e aplica a máscara de zero.
    {
        const uint8_t code[] = {0xC4, 0xE3, 0x71, 0x21, 0xC8, 0x32, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vinsertps", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexInsertpsRegImm);
        assert(fn.insns[0].dst_reg == 1 && fn.insns[0].index_reg == 1 && fn.insns[0].src_reg == 0);
        assert(fn.insns[0].imm == 0x32 && fn.insns[0].length == 6);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("lanes[3] = ctx.xmm[0].u32[0]") != std::string::npos);
        assert(emitted.find("lanes[1] = 0") != std::string::npos);
    }

    // Meta 210: preflight percorre os caminhos e informa instruções desconhecidas.
    {
        using L = ps4::lifter::X86Lifter;
        using S = ps4::lifter::PreflightStatus;
        const uint8_t good[] = {0x90, 0xC3};
        auto r = L::preflight_function(good, sizeof(good), 0x1000);
        assert(r.status == S::Decoded && r.instruction_count == 2);
        const uint8_t bad[] = {0x74, 0x01, 0xC3, 0x0F};
        r = L::preflight_function(bad, sizeof(bad), 0x1000);
        assert(r.status == S::UnknownInstruction && r.address == 0x1003);
        r = L::preflight_function(good, sizeof(good), 0x1000, 1);
        assert(r.status == S::Incomplete);
    }

    // Meta 357: FXSAVE/FXRSTOR consomem todo o operando de memória sem desalinhamento.
    {
        const uint8_t save_bytes[] = {0x0F, 0xAE, 0x87, 0x20, 0x01, 0x00, 0x00, 0xC3};
        const auto save = ps4::lifter::X86Lifter::decode_one(save_bytes, sizeof(save_bytes), 0x1000);
        assert(save.kind == ps4::lifter::OpKind::FxSaveMem);
        assert(save.src_reg == 7 && save.mem_disp == 0x120 && save.length == 7);
        auto report = ps4::lifter::X86Lifter::preflight_function(save_bytes, sizeof(save_bytes), 0x1000);
        assert(report.status == ps4::lifter::PreflightStatus::Decoded && report.instruction_count == 2);
        const auto save_fn = ps4::lifter::X86Lifter::lift_function("test_fxsave", save_bytes, sizeof(save_bytes), 0x1000);
        const auto save_cpp = ps4::emitter::CppEmitter::emit_function_cpp(save_fn, {});
        assert(save_cpp.find("mem.fxsave(ctx,") != std::string::npos);

        const uint8_t restore_bytes[] = {0x0F, 0xAE, 0x8F, 0x20, 0x01, 0x00, 0x00, 0xC3};
        const auto restore = ps4::lifter::X86Lifter::decode_one(restore_bytes, sizeof(restore_bytes), 0x2000);
        assert(restore.kind == ps4::lifter::OpKind::FxRestoreMem);
        assert(restore.src_reg == 7 && restore.mem_disp == 0x120 && restore.length == 7);
        const auto restore_fn = ps4::lifter::X86Lifter::lift_function("test_fxrstor", restore_bytes,
                                                                       sizeof(restore_bytes), 0x2000);
        const auto restore_cpp = ps4::emitter::CppEmitter::emit_function_cpp(restore_fn, {});
        assert(restore_cpp.find("mem.fxrstor(ctx,") != std::string::npos);
    }

    // Meta 358: PUSHFQ consome um byte e emite as flags representadas no CpuContext.
    {
        const uint8_t code[] = {0x9C, 0x8F, 0x87, 0xF0, 0x00, 0x00, 0x00, 0xC3};
        const auto pushf = ps4::lifter::X86Lifter::decode_one(code, sizeof(code), 0x1000);
        assert(pushf.kind == ps4::lifter::OpKind::PushFlags);
        assert(pushf.length == 1 && pushf.raw_mnemonic == "pushfq");
        const auto report = ps4::lifter::X86Lifter::preflight_function(code, sizeof(code), 0x1000);
        assert(report.status == ps4::lifter::PreflightStatus::Decoded && report.instruction_count == 3);
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_pushfq", code, sizeof(code), 0x1000);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.push64(ctx, ctx.rflags());") != std::string::npos);
        assert(emitted.find("mem.write64(ctx.regs[7] + static_cast<int64_t>(240LL), mem.pop64(ctx));") != std::string::npos);
    }

    // Meta 359: MOV [RDI+0xE8], CS preserva o seletor de segmento de 16 bits.
    {
        const uint8_t code[] = {0x8C, 0x8F, 0xE8, 0x00, 0x00, 0x00, 0xC3};
        const auto mov_seg = ps4::lifter::X86Lifter::decode_one(code, sizeof(code), 0x5000);
        assert(mov_seg.kind == ps4::lifter::OpKind::MovSegMem);
        assert(mov_seg.src_reg == 1 && mov_seg.dst_reg == 7);
        assert(mov_seg.mem_disp == 0xE8 && mov_seg.length == 6);
        const auto report = ps4::lifter::X86Lifter::preflight_function(code, sizeof(code), 0x5000);
        assert(report.status == ps4::lifter::PreflightStatus::Decoded && report.instruction_count == 2);
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_mov_cs_mem", code, sizeof(code), 0x5000);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write_bytes(ctx.regs[7] + static_cast<int64_t>(232LL), &ctx.segment_selectors[1], 2);") != std::string::npos);
    }

    // Meta 209: aritmética VEX empacotada com três operandos.
    {
        const uint8_t code[] = {0xC5, 0xD0, 0x59, 0x0D, 0x10, 0, 0, 0,
                                0xC5, 0xD0, 0x59, 0xC2, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vmulps", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexPackedFloatRipRel);
        assert(fn.insns[0].dst_reg == 1 && fn.insns[0].index_reg == 5 && fn.insns[0].target_addr == 0x1018);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexPackedFloat3Op);
        assert(fn.insns[1].dst_reg == 0 && fn.insns[1].index_reg == 5 && fn.insns[1].src_reg == 2);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x1018ULL, rhs, 16)") != std::string::npos);
        assert(emitted.find("ctx.xmm[5].f32[i] * ctx.xmm[2].f32[i]") != std::string::npos);
    }

    // Meta 208: VUCOMISS/VUCOMISD com memória relativa a RIP.
    {
        const uint8_t code[] = {0xC5, 0xF8, 0x2E, 0x1D, 0x10, 0, 0, 0,
                                0xC5, 0xF9, 0x2E, 0x0D, 0xF0, 0xFF, 0xFF, 0xFF, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_ucomi_rip", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::UcomiRipRel && !fn.insns[0].is_64bit);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].target_addr == 0x1018);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::UcomiRipRel && fn.insns[1].is_64bit);
        assert(fn.insns[1].target_addr == 0x1000);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.pf = unordered") != std::string::npos);
        assert(emitted.find("&rhs, 8)") != std::string::npos);
    }

    // Meta 207: VDPPS selects products and output lanes.
    {
        const uint8_t code[] = {0xC4, 0xE3, 0x61, 0x40, 0xDA, 0x7F, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vdpps", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexDppsRegImm);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].index_reg == 3 && fn.insns[0].src_reg == 2);
        assert(fn.insns[0].imm == 0x7F && fn.insns[0].length == 6);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("products[2] = ctx.xmm[3].f32[2] * ctx.xmm[2].f32[2]") != std::string::npos);
        assert(emitted.find("products[3] =") == std::string::npos);
        assert(emitted.find("ctx.xmm[3].f32[3] = sum") != std::string::npos);
    }

    // Meta 206: VSHUFPS uses both sources before writing the destination.
    {
        const uint8_t code[] = {0xC5, 0xF0, 0xC6, 0xD8, 0xC9, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vshufps", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexShufpsRegImm);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].index_reg == 1 && fn.insns[0].src_reg == 0);
        assert(fn.insns[0].imm == 0xC9 && fn.insns[0].length == 5);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.xmm[1].u32[1], ctx.xmm[1].u32[2], ctx.xmm[0].u32[0], ctx.xmm[0].u32[3]") != std::string::npos);
    }

    // Meta 205: VMOVLPS stores the low 64 bits to RIP-relative memory.
    {
        const uint8_t code[] = {0xC5, 0xF8, 0x13, 0x0D, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vmovlps", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexRipRelStore);
        assert(fn.insns[0].src_reg == 1 && fn.insns[0].scale == 8 && fn.insns[0].target_addr == 0x1018);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write_bytes(0x1018ULL, &ctx.xmm[1], 8)") != std::string::npos);
    }

    // Meta 204: instructions used by the PS5 static initializer.
    {
        const uint8_t code[] = {
            0xC5, 0xFB, 0x12, 0x0D, 0x10, 0, 0, 0,
            0xC5, 0xF9, 0x14, 0x05, 0xE8, 0xFF, 0xFF, 0xFF,
            0x88, 0x0D, 0x10, 0, 0, 0,
            0x88, 0x25, 0, 0, 0, 0, 0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_init_ops", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 5);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexMovddupRipRel && fn.insns[0].target_addr == 0x1018);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexUnpcklpdRipRel && fn.insns[1].target_addr == 0xFF8);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::MovRipMemReg && fn.insns[2].scale == 1);
        assert(fn.insns[3].src_byte_high && fn.insns[3].dst_reg == 0);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.xmm[1].u64[1] = value") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].u64[0] = ctx.xmm[0].u64[0]") != std::string::npos);
        assert(emitted.find("ctx.regs[0] >> 8") != std::string::npos);
    }

    // Meta 202: MOVZX byte/word from RIP-relative memory.
    {
        const uint8_t code[] = {0x0F, 0xB6, 0x05, 0x10, 0, 0, 0, 0x4C, 0x0F, 0xB7, 0x0D, 0xF0, 0xFF, 0xFF, 0xFF, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_movzx_rip", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovzxRegRipMem && fn.insns[0].scale == 1);
        assert(fn.insns[0].target_addr == 0x1017);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::MovzxRegRipMem && fn.insns[1].scale == 2);
        assert(fn.insns[1].dst_reg == 9 && fn.insns[1].target_addr == 0xFFF);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x1017ULL, &value, 1)") != std::string::npos);
    }
    // Meta 395: MOVZX preserves SIB index and scale for memory operands.
    {
        const uint8_t code[] = {
            0x0F, 0xB6, 0x5C, 0x31, 0x34,       // movzx ebx, byte ptr [rcx+rsi+0x34]
            0x44, 0x0F, 0xB6, 0x7C, 0x31, 0x35, // movzx r15d, byte ptr [rcx+rsi+0x35]
            0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_movzx_sib", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovSizedRegMem);
        assert(fn.insns[0].dst_reg == 3 && fn.insns[0].src_reg == 1);
        assert(fn.insns[0].index_reg == 6 && fn.insns[0].mem_scale == 1);
        assert(fn.insns[0].scale == 1 && fn.insns[0].imm == 0x34);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::MovSizedRegMem);
        assert(fn.insns[1].dst_reg == 15 && fn.insns[1].src_reg == 1);
        assert(fn.insns[1].index_reg == 6 && fn.insns[1].mem_scale == 1);
        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[1] + ctx.regs[6] * 1ULL + static_cast<int64_t>(52LL)") != std::string::npos);
        assert(emitted.find("ctx.regs[15] = tmp") != std::string::npos);
    }

    // Meta 201: VBROADCASTSS xmm, [rip+disp32].
    {
        const uint8_t code[] = {0xC4, 0xE2, 0x79, 0x18, 0x05, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_broadcast", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBroadcastSsRipRel);
        assert(fn.insns[0].length == 9 && fn.insns[0].target_addr == 0x1019);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::Ret);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x1019ULL, &value, 4)") != std::string::npos);
    }
    // Meta 248: VBROADCASTF128 ymm, [rip+disp32].
    {
        const uint8_t code[] = {0xC4, 0xE2, 0x7D, 0x1A, 0x05, 0x4F, 0x02, 0xB1, 0x01, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_broadcast_f128", code, sizeof(code), 0x2FDF88);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBroadcastF128RipRel);
        assert(fn.insns[0].length == 9 && fn.insns[0].dst_reg == 0);
        assert(fn.insns[0].target_addr == 0x1E0E1E0 && fn.insns[0].is_64bit);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(0x1E0E1E0ULL, &value, 16)") != std::string::npos);
        assert(emitted.find("ctx.ymm_hi[0] = value") != std::string::npos);
    }
    // Meta 250: JRCXZ rel8 branches on RCX without consulting flags.
    {
        const uint8_t code[] = {0xE3, 0x02, 0x90, 0xC3, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_jrcxz", code, sizeof(code), 0x1000);
        assert(!fn.insns.empty() && fn.insns[0].kind == ps4::lifter::OpKind::JrcxzRel);
        assert(fn.insns[0].length == 2 && fn.insns[0].target_addr == 0x1004);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("if ((ctx.regs[1] == 0)) goto loc_1004;") != std::string::npos);
    }
    // Meta 250: VPEXTRB register and RIP-relative memory destinations.
    {
        const uint8_t reg_code[] = {0xC4, 0xE3, 0x79, 0x14, 0xC0, 0x03, 0xC3};
        const auto reg_fn = ps4::lifter::X86Lifter::lift_function("test_vpextrb_reg", reg_code, sizeof(reg_code), 0x1000);
        assert(reg_fn.insns.size() == 2 && reg_fn.insns[0].kind == ps4::lifter::OpKind::VexPextrbRegImm);
        assert(reg_fn.insns[0].src_reg == 0 && reg_fn.insns[0].dst_reg == 0 && reg_fn.insns[0].imm == 3);
        const auto reg_emitted = ps4::emitter::CppEmitter::emit_function_cpp(reg_fn, {});
        assert(reg_emitted.find("ctx.regs[0] = ctx.xmm[0].u8[3]") != std::string::npos);

        const uint8_t mem_code[] = {0xC4, 0xE3, 0x79, 0x14, 0x05, 0x10, 0, 0, 0, 0x02, 0xC3};
        const auto mem_fn = ps4::lifter::X86Lifter::lift_function("test_vpextrb_mem", mem_code, sizeof(mem_code), 0x2000);
        assert(mem_fn.insns.size() == 2 && mem_fn.insns[0].kind == ps4::lifter::OpKind::VexPextrbMemImm);
        assert(mem_fn.insns[0].target_addr == 0x201A && mem_fn.insns[0].imm == 2);
        const auto mem_emitted = ps4::emitter::CppEmitter::emit_function_cpp(mem_fn, {});
        assert(mem_emitted.find("mem.write8(0x201AULL, ctx.xmm[0].u8[2])") != std::string::npos);
    }
    // Meta 251: BEXTR register and RIP-relative memory sources.
    {
        const uint8_t reg_code[] = {0xC4, 0xE2, 0x70, 0xF7, 0xC1, 0xC3};
        const auto reg_fn = ps4::lifter::X86Lifter::lift_function("test_bextr_reg", reg_code, sizeof(reg_code), 0x3000);
        assert(reg_fn.insns.size() == 2 && reg_fn.insns[0].kind == ps4::lifter::OpKind::VexBextrReg);
        assert(reg_fn.insns[0].dst_reg == 0 && reg_fn.insns[0].src_reg == 1 && reg_fn.insns[0].index_reg == 1);
        assert(!reg_fn.insns[0].is_64bit);
        const auto reg_emitted = ps4::emitter::CppEmitter::emit_function_cpp(reg_fn, {});
        assert(reg_emitted.find("const uint32_t control = static_cast<uint32_t>(ctx.regs[1])") != std::string::npos);
        assert(reg_emitted.find("ctx.zf = (result == 0)") != std::string::npos);

        const uint8_t mem_code[] = {0xC4, 0xE2, 0x70, 0xF7, 0x05, 0x10, 0, 0, 0, 0xC3};
        const auto mem_fn = ps4::lifter::X86Lifter::lift_function("test_bextr_mem", mem_code, sizeof(mem_code), 0x2000);
        assert(mem_fn.insns.size() == 2 && mem_fn.insns[0].kind == ps4::lifter::OpKind::VexBextrMem);
        assert(mem_fn.insns[0].target_addr == 0x2019 && mem_fn.insns[0].src_reg == 0xFF);
        const auto mem_emitted = ps4::emitter::CppEmitter::emit_function_cpp(mem_fn, {});
        assert(mem_emitted.find("mem.read32(0x2019ULL)") != std::string::npos);
    }
    // Meta 252: LOOP, LOOPE and LOOPNE rel8 preserve arithmetic flags.
    {
        const uint8_t loop_bytes[] = {0xE2, 0xFC};
        const uint8_t loope_bytes[] = {0xE1, 0x02};
        const uint8_t loopne_bytes[] = {0xE0, 0xFE};
        const auto loop = ps4::lifter::X86Lifter::decode_one(loop_bytes, sizeof(loop_bytes), 0x400000);
        const auto loope = ps4::lifter::X86Lifter::decode_one(loope_bytes, sizeof(loope_bytes), 0x1000);
        const auto loopne = ps4::lifter::X86Lifter::decode_one(loopne_bytes, sizeof(loopne_bytes), 0x1000);
        assert(loop.kind == ps4::lifter::OpKind::LoopRel && loop.target_addr == 0x3FFFFE);
        assert(loope.kind == ps4::lifter::OpKind::LoopeRel && loope.target_addr == 0x1004);
        assert(loopne.kind == ps4::lifter::OpKind::LoopneRel && loopne.target_addr == 0x1000);
        ps4::lifter::LiftedFunction fn;
        fn.name = "test_loop";
        fn.insns.push_back(loop);
        ps4::lifter::DecodedInsn ret;
        ret.address = 0x3FFFFE; ret.kind = ps4::lifter::OpKind::Ret; ret.raw_mnemonic = "ret";
        fn.insns.push_back(ret);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("--ctx.regs[1]") != std::string::npos);
        assert(emitted.find("if ((ctx.regs[1] != 0)) goto loc_3ffffe;") != std::string::npos);
    }
    {
        const uint8_t code[] = {0xC5, 0xF8, 0x11, 0x05, 0x10, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_vex_store", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 2 && fn.insns[0].kind == ps4::lifter::OpKind::VexRipRelStore);
        assert(fn.insns[0].target_addr == 0x1018 && fn.insns[0].scale == 16);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write_bytes(0x1018ULL, &ctx.xmm[0], 16)") != std::string::npos);
    }

    // Meta 199: calls place the guest return address on the stack.
    {
        const uint8_t code[] = {0xE8, 0, 0, 0, 0, 0xFF, 0xD0, 0xFF, 0x50, 0x18, 0xFF, 0x60, 0x18};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_guest_calls", code, sizeof(code), 0x1000);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {{0x1005, "callee"}});
        assert(emitted.find("mem.push64(ctx, 0x1005ULL)") != std::string::npos);
        assert(emitted.find("mem.push64(ctx, 0x1007ULL)") != std::string::npos);
        assert(emitted.find("mem.push64(ctx, 0x100AULL)") != std::string::npos);
        assert(emitted.find("const uint64_t saved[] = {ctx.regs[3], ctx.regs[4], ctx.regs[5], ctx.regs[12], ctx.regs[13], ctx.regs[14], ctx.regs[15]};") != std::string::npos);
        assert(emitted.find("ctx.regs[registers[i]] = saved[i]") != std::string::npos);
        size_t saves = 0, pos = 0;
        while ((pos = emitted.find("const uint64_t saved[]", pos)) != std::string::npos) { ++saves; ++pos; }
        assert(saves == 3); // Chamadas diretas e indiretas preservam os registradores do ABI.
    }

    // Meta 378: a listed global is published immediately before its re-entrant constructor call.
    {
        const uint8_t code[] = {0xE8, 0, 0, 0, 0, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_early_global_publication",
            code, sizeof(code), 0x1000);
        const std::vector<ps4::loader::EarlyGlobalPublication> publications = {
            {0x1000, 0x1005, 0x516E28, 3}
        };
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn,
            {{0x1005, "constructor"}}, publications);
        const auto publication = emitted.find("mem.write64(0x516E28ULL, ctx.regs[3])");
        const auto call = emitted.find("constructor(ctx, mem)");
        assert(publication != std::string::npos && call != std::string::npos && publication < call);
        assert(emitted.find("mem.write64(0x516E28ULL", publication + 1) == std::string::npos);
    }

    // Meta 198: MOV loads and stores using RIP-relative addressing.
    {
        const uint8_t code[] = {
            0x48, 0x89, 0x0D, 0x10, 0, 0, 0,
            0x8B, 0x05, 0xF3, 0xFF, 0xFF, 0xFF,
            0x66, 0x8B, 0x15, 0, 0, 0, 0, 0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_mov_rip", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 4);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovRipMemReg && fn.insns[0].scale == 8);
        assert(fn.insns[0].target_addr == 0x1017 && fn.insns[0].dst_reg == 1);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::MovRegRipMem && fn.insns[1].scale == 4);
        assert(fn.insns[1].target_addr == 0x1000);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::MovRegRipMem && fn.insns[2].scale == 2);
        assert(fn.insns[2].target_addr == 0x1014);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write_bytes(0x1017ULL, &tmp, 8)") != std::string::npos);
        assert(emitted.find("mem.read_bytes(0x1000ULL, &tmp, 4)") != std::string::npos);
    }

    // Meta 197: MOV word RIP relative uses a two-byte immediate.
    {
        const uint8_t code[] = {
            0x66, 0xC7, 0x05, 0x10, 0x00, 0x00, 0x00, 0x5B, 0x00,
            0x48, 0xC7, 0x05, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_mov_word_rip", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovMemImm && fn.insns[0].scale == 2);
        assert(fn.insns[0].length == 9 && fn.insns[0].target_addr == 0x1019 && fn.insns[0].imm == 0x5B);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::MovMemImm && fn.insns[1].is_64bit);
        assert(fn.insns[1].length == 11 && fn.insns[1].target_addr == 0x101C);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write_bytes(0x1019ULL, &val, 2)") != std::string::npos);
    }

    // 35. Teste da Meta 61: mov [base+disp], imm32 (0xC7 /0)
    {
        const uint8_t mimm_code[] = {
            0xC7, 0x47, 0x04, 0x34, 0x12, 0x00, 0x00,       // mov dword ptr [rdi + 4], 0x1234
            0x48, 0xC7, 0x44, 0x24, 0x10, 0xFF, 0xFF, 0xFF, 0xFF, // mov qword ptr [rsp + 0x10], -1
            0xC3                                            // ret
        };
        const auto mi_fn = ps4::lifter::X86Lifter::lift_function(
            "test_mov_mem_imm", mimm_code, sizeof(mimm_code), 0x00400000);
        assert(mi_fn.insns.size() == 3);
        assert(mi_fn.insns[0].kind == ps4::lifter::OpKind::MovMemImm && !mi_fn.insns[0].is_64bit &&
               mi_fn.insns[0].mem_disp == 4 && mi_fn.insns[0].imm == 0x1234);
        assert(mi_fn.insns[1].kind == ps4::lifter::OpKind::MovMemImm && mi_fn.insns[1].is_64bit &&
               mi_fn.insns[1].dst_reg == 4 && mi_fn.insns[1].mem_disp == 16 && mi_fn.insns[1].imm == -1);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(mi_fn, {});
        assert(emitted.find("const int64_t val = static_cast<int64_t>(4660LL); mem.write_bytes(ctx.regs[7] + static_cast<int64_t>(4LL), &val, 4);") != std::string::npos);
        assert(emitted.find("const int64_t val = static_cast<int64_t>(-1LL); mem.write_bytes(ctx.regs[4] + static_cast<int64_t>(16LL), &val, 8);") != std::string::npos);
    }

    // Meta 272: MOV byte immediate through SIB must preserve base + index.
    {
        const uint8_t sib_imm_code[] = {0xC6, 0x04, 0x08, 0x00, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_mov_byte_sib_imm", sib_imm_code, sizeof(sib_imm_code), 0x00400000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovMemImm);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].mem_index == 1);
        assert(fn.insns[0].mem_scale == 1 && fn.insns[0].mem_disp == 0);
        assert(fn.insns[0].scale == 1 && fn.insns[0].imm == 0 && fn.insns[0].length == 4);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] + ctx.regs[1] * 1ULL") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[0] + static_cast<int64_t>(0LL), &val, 1)") == std::string::npos);
    }

    // Meta 273: REX.B extends the base register for MOV r/m, imm32.
    {
        const uint8_t rex_b_mov_imm_code[] = {
            0x41, 0xC7, 0x47, 0x08, 0x00, 0x00, 0x00, 0x00, 0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_mov_r15_imm32", rex_b_mov_imm_code, sizeof(rex_b_mov_imm_code), 0x00400000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovMemImm);
        assert(fn.insns[0].dst_reg == 15 && fn.insns[0].mem_disp == 8);
        assert(fn.insns[0].imm == 0 && fn.insns[0].length == 8);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.write_bytes(ctx.regs[15] + static_cast<int64_t>(8LL), &val, 4)") != std::string::npos);
    }

    // Meta 275: IMUL reg, [base+disp], imm8 must lift memory operands.
    {
        const uint8_t imul_mem_imm_code[] = {0x6B, 0x4B, 0x10, 0x06, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_imul_reg_mem_imm8", imul_mem_imm_code, sizeof(imul_mem_imm_code), 0x00352D57);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::ImulRegMemImm);
        assert(fn.insns[0].dst_reg == 1 && fn.insns[0].src_reg == 3);
        assert(fn.insns[0].mem_disp == 16 && fn.insns[0].imm == 6);
        assert(fn.insns[0].length == 4);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[3] + static_cast<int64_t>(16LL), &raw, 4)") != std::string::npos);
    }

    // 36. Teste da Meta 62: push [base+disp] e pop [base+disp]
    {
        const uint8_t stackmem_code[] = {
            0xFF, 0x77, 0x08,       // push qword ptr [rdi + 8]
            0x8F, 0x44, 0x24, 0x10, // pop qword ptr [rsp + 0x10]
            0xC3                    // ret
        };
        const auto stm_fn = ps4::lifter::X86Lifter::lift_function(
            "test_push_pop_mem", stackmem_code, sizeof(stackmem_code), 0x00400000);
        assert(stm_fn.insns.size() == 3);
        assert(stm_fn.insns[0].kind == ps4::lifter::OpKind::PushMem && stm_fn.insns[0].dst_reg == 7 && stm_fn.insns[0].mem_disp == 8);
        assert(stm_fn.insns[1].kind == ps4::lifter::OpKind::PopMem && stm_fn.insns[1].dst_reg == 4 && stm_fn.insns[1].mem_disp == 16);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(stm_fn, {});
        assert(emitted.find("mem.push64(ctx, mem.read64(ctx.regs[7] + static_cast<int64_t>(8LL)));") != std::string::npos);
        assert(emitted.find("mem.write64(ctx.regs[4] + static_cast<int64_t>(16LL), mem.pop64(ctx));") != std::string::npos);
    }

    // 37. Teste da Meta 63: call [reg+disp] e jmp [reg+disp] (vtables C++)
    {
        const uint8_t vtbl_code[] = {
            0xFF, 0x50, 0x18, // call qword ptr [rax + 0x18]
            0xFF, 0x67, 0x20  // jmp qword ptr [rdi + 0x20]
        };
        const auto vt_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vtable_calls", vtbl_code, sizeof(vtbl_code), 0x00400000);
        assert(vt_fn.insns.size() == 2);
        assert(vt_fn.insns[0].kind == ps4::lifter::OpKind::CallMemDisp && vt_fn.insns[0].dst_reg == 0 && vt_fn.insns[0].mem_disp == 24);
        assert(vt_fn.insns[1].kind == ps4::lifter::OpKind::JmpMemDisp && vt_fn.insns[1].dst_reg == 7 && vt_fn.insns[1].mem_disp == 32);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(vt_fn, {});
        assert(emitted.find("const uint64_t indirect_target = mem.read64(ctx.regs[0] + static_cast<int64_t>(24LL));") != std::string::npos);
        assert(emitted.find("find_function(indirect_target)") != std::string::npos);
        assert(emitted.find("log_unresolved_target(\"Vtable\", indirect_target, 0x") != std::string::npos);
        assert(emitted.find("log_vtable_slots(mem, ctx.regs[0], 24LL, indirect_target)") != std::string::npos);
        assert(emitted.find("throw std::runtime_error(\"Unresolved CallMemDisp at 0x400000\")") != std::string::npos);
        assert(emitted.find("ctx.regs[7], ctx.regs[0]") != std::string::npos);
        assert(emitted.find("const uint64_t indirect_target = mem.read64(ctx.regs[7] + static_cast<int64_t>(32LL));") != std::string::npos);
        assert(emitted.find("throw std::runtime_error(\"Unresolved JmpMemDisp at 0x400003\")") != std::string::npos);
        assert(emitted.find("return;") != std::string::npos);
    }

    // 38. Teste da Meta 64: rotação de bits (rol, ror)
    {
        const uint8_t rot_code[] = {
            0x48, 0xC1, 0xC0, 0x05, // rol rax, 5
            0xC1, 0xC9, 0x03,       // ror ecx, 3
            0x48, 0xD1, 0xC2,       // rol rdx, 1
            0xC3                    // ret
        };
        const auto r_fn = ps4::lifter::X86Lifter::lift_function(
            "test_bit_rotate", rot_code, sizeof(rot_code), 0x00400000);
        assert(r_fn.insns.size() == 4);
        assert(r_fn.insns[0].kind == ps4::lifter::OpKind::RolRegImm && r_fn.insns[0].is_64bit && r_fn.insns[0].imm == 5);
        assert(r_fn.insns[1].kind == ps4::lifter::OpKind::RorRegImm && !r_fn.insns[1].is_64bit && r_fn.insns[1].imm == 3);
        assert(r_fn.insns[2].kind == ps4::lifter::OpKind::RolRegImm && r_fn.insns[2].is_64bit && r_fn.insns[2].imm == 1);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(r_fn, {});
        assert(emitted.find("std::rotl(static_cast<uint64_t>(ctx.regs[0]), 5);") != std::string::npos);
        assert(emitted.find("std::rotr(static_cast<uint32_t>(ctx.regs[1]), 3);") != std::string::npos);
        assert(emitted.find("std::rotl(static_cast<uint64_t>(ctx.regs[2]), 1);") != std::string::npos);
    }

    // 39. Teste da Meta 65: deslocamentos e rotações variáveis por CL (0xD3)
    {
        const uint8_t cl_code[] = {
            0x48, 0xD3, 0xE0, // shl rax, cl
            0xD3, 0xE9,       // shr ecx, cl
            0x48, 0xD3, 0xFA, // sar rdx, cl
            0x48, 0xD3, 0xC3, // rol rbx, cl
            0xD3, 0xC8,       // ror eax, cl
            0xC3              // ret
        };
        const auto cl_fn = ps4::lifter::X86Lifter::lift_function(
            "test_shift_cl", cl_code, sizeof(cl_code), 0x00400000);
        assert(cl_fn.insns.size() == 6);
        assert(cl_fn.insns[0].kind == ps4::lifter::OpKind::ShlRegCl && cl_fn.insns[0].is_64bit);
        assert(cl_fn.insns[1].kind == ps4::lifter::OpKind::ShrRegCl && !cl_fn.insns[1].is_64bit);
        assert(cl_fn.insns[2].kind == ps4::lifter::OpKind::SarRegCl && cl_fn.insns[2].is_64bit);
        assert(cl_fn.insns[3].kind == ps4::lifter::OpKind::RolRegCl && cl_fn.insns[3].is_64bit);
        assert(cl_fn.insns[4].kind == ps4::lifter::OpKind::RorRegCl && !cl_fn.insns[4].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(cl_fn, {});
        assert(emitted.find("ctx.rcx() & 63u") != std::string::npos);
        assert(emitted.find("ctx.rcx() & 31u") != std::string::npos);
        assert(emitted.find("std::rotl(static_cast<uint64_t>(ctx.regs[3]), sh);") != std::string::npos);
        assert(emitted.find("std::rotr(static_cast<uint32_t>(ctx.regs[0]), sh);") != std::string::npos);
    }

    // 40. Teste da Meta 66: mul/imul 128-bit (0xF7 /4 /5) e shld/shrd
    {
        const uint8_t m66_code[] = {
            0x48, 0xF7, 0xE1,       // mul rcx
            0xF7, 0xEB,             // imul ebx
            0x48, 0x0F, 0xA4, 0xC8, 0x08, // shld rax, rcx, 8
            0x0F, 0xA5, 0xCA,       // shld edx, ecx, cl
            0x48, 0x0F, 0xAC, 0xD0, 0x04, // shrd rax, rdx, 4
            0x0F, 0xAD, 0xD8,       // shrd eax, ebx, cl
            0xC3                    // ret
        };
        const auto m66_fn = ps4::lifter::X86Lifter::lift_function(
            "test_mul128_shld_shrd", m66_code, sizeof(m66_code), 0x00400000);
        assert(m66_fn.insns.size() == 7);
        assert(m66_fn.insns[0].kind == ps4::lifter::OpKind::MulReg && m66_fn.insns[0].is_64bit && m66_fn.insns[0].dst_reg == 1);
        assert(m66_fn.insns[1].kind == ps4::lifter::OpKind::Imul1Reg && !m66_fn.insns[1].is_64bit && m66_fn.insns[1].dst_reg == 3);
        assert(m66_fn.insns[2].kind == ps4::lifter::OpKind::ShldRegImm && m66_fn.insns[2].is_64bit && m66_fn.insns[2].imm == 8);
        assert(m66_fn.insns[3].kind == ps4::lifter::OpKind::ShldRegCl && !m66_fn.insns[3].is_64bit);
        assert(m66_fn.insns[4].kind == ps4::lifter::OpKind::ShrdRegImm && m66_fn.insns[4].is_64bit && m66_fn.insns[4].imm == 4);
        assert(m66_fn.insns[5].kind == ps4::lifter::OpKind::ShrdRegCl && !m66_fn.insns[5].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m66_fn, {});
        assert(emitted.find("unsigned __int128 prod = static_cast<unsigned __int128>") != std::string::npos);
        assert(emitted.find("ctx.rdx() = static_cast<uint64_t>(prod >> 64);") != std::string::npos);
        assert(emitted.find("int64_t prod = static_cast<int64_t>") != std::string::npos);
        assert(emitted.find("(dv << sh) | (sv >> (64 - sh))") != std::string::npos);
        assert(emitted.find("(dv >> sh) | (sv << (32 - sh))") != std::string::npos);
    }

    // 41. Teste da Meta 67: cbw/cwde/cdqe (0x98) e adc/sbb
    {
        const uint8_t m67_code[] = {
            0x66, 0x98,       // cbw
            0x98,             // cwde
            0x48, 0x98,       // cdqe
            0x48, 0x11, 0xC8, // adc rax, rcx
            0x19, 0xDA,       // sbb edx, ebx
            0x48, 0x83, 0xD0, 0x01, // adc rax, 1
            0x83, 0xD9, 0x02,       // sbb ecx, 2
            0xC3                    // ret
        };
        const auto m67_fn = ps4::lifter::X86Lifter::lift_function(
            "test_cbw_adc_sbb", m67_code, sizeof(m67_code), 0x00400000);
        assert(m67_fn.insns.size() == 8);
        assert(m67_fn.insns[0].kind == ps4::lifter::OpKind::CbwCwdeCdqe && m67_fn.insns[0].scale == 2);
        assert(m67_fn.insns[1].kind == ps4::lifter::OpKind::CbwCwdeCdqe && m67_fn.insns[1].scale == 4);
        assert(m67_fn.insns[2].kind == ps4::lifter::OpKind::CbwCwdeCdqe && m67_fn.insns[2].scale == 8);
        assert(m67_fn.insns[3].kind == ps4::lifter::OpKind::AdcRegReg && m67_fn.insns[3].is_64bit);
        assert(m67_fn.insns[4].kind == ps4::lifter::OpKind::SbbRegReg && !m67_fn.insns[4].is_64bit);
        assert(m67_fn.insns[5].kind == ps4::lifter::OpKind::AdcRegImm32 && m67_fn.insns[5].imm == 1);
        assert(m67_fn.insns[6].kind == ps4::lifter::OpKind::SbbRegImm32 && m67_fn.insns[6].imm == 2);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m67_fn, {});
        assert(emitted.find("static_cast<int16_t>(static_cast<int8_t>(ctx.rax()))") != std::string::npos);
        assert(emitted.find("static_cast<int32_t>(static_cast<int16_t>(ctx.rax()))") != std::string::npos);
        assert(emitted.find("static_cast<int64_t>(static_cast<int32_t>(ctx.rax()))") != std::string::npos);
        assert(emitted.find("const unsigned __int128 wide = static_cast<unsigned __int128>(lhs) + rhs + c;") != std::string::npos);
        assert(emitted.find("ctx.cf = (static_cast<uint64_t>(lhs) < sub);") != std::string::npos);
    }

    // 42. Teste da Meta 68: ALU/TEST em memória [base+disp], imm (0x81/0x83, 0xF7 /0)
    {
        const uint8_t m68_code[] = {
            0x83, 0x47, 0x04, 0x01,             // add dword ptr [rdi + 4], 1
            0x48, 0x83, 0x4E, 0x08, 0x02,       // or qword ptr [rsi + 8], 2
            0x81, 0x67, 0x0C, 0xFF, 0x00, 0x00, 0x00, // and dword ptr [rdi + 12], 0xFF
            0xF7, 0xC0, 0x00, 0x01, 0x00, 0x00, // test eax, 0x100
            0xF7, 0x43, 0x10, 0x04, 0x00, 0x00, 0x00, // test dword ptr [rbx + 16], 4
            0xC3                                // ret
        };
        const auto m68_fn = ps4::lifter::X86Lifter::lift_function(
            "test_alu_test_mem", m68_code, sizeof(m68_code), 0x00400000);
        assert(m68_fn.insns.size() == 6);
        assert(m68_fn.insns[0].kind == ps4::lifter::OpKind::AluMemImm && m68_fn.insns[0].scale == 0 && m68_fn.insns[0].mem_disp == 4);
        assert(m68_fn.insns[1].kind == ps4::lifter::OpKind::AluMemImm && m68_fn.insns[1].scale == 1 && m68_fn.insns[1].is_64bit);
        assert(m68_fn.insns[2].kind == ps4::lifter::OpKind::AluMemImm && m68_fn.insns[2].scale == 4 && m68_fn.insns[2].imm == 0xFF);
        assert(m68_fn.insns[3].kind == ps4::lifter::OpKind::TestRegImm && m68_fn.insns[3].imm == 0x100);
        assert(m68_fn.insns[4].kind == ps4::lifter::OpKind::TestMemImm && m68_fn.insns[4].mem_disp == 16 && m68_fn.insns[4].imm == 4);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m68_fn, {});
        assert(emitted.find("static_cast<uint32_t>(raw) + static_cast<uint32_t>") != std::string::npos);
        assert(emitted.find("static_cast<uint64_t>(raw) | static_cast<uint64_t>") != std::string::npos);
        assert(emitted.find("static_cast<uint32_t>(raw) & static_cast<uint32_t>") != std::string::npos);
        assert(emitted.find("const uint32_t res = lhs & rhs;") != std::string::npos);
    }

    // 43. Teste da Meta 69: operações 8-bit em registrador e memória (0xC6 /0, 0xF6 /0, 0x80)
    {
        const uint8_t m69_code[] = {
            0xC6, 0x47, 0x04, 0x01, // mov byte ptr [rdi + 4], 1
            0xF6, 0xC0, 0x08,       // test al, 8
            0xF6, 0x46, 0x02, 0x04, // test byte ptr [rsi + 2], 4
            0x80, 0x4F, 0x01, 0x02, // or byte ptr [rdi + 1], 2
            0x80, 0x7B, 0x08, 0x00, // cmp byte ptr [rbx + 8], 0
            0x80, 0xF9, 0x05,       // cmp cl, 5
            0xC3                    // ret
        };
        const auto m69_fn = ps4::lifter::X86Lifter::lift_function(
            "test_ops_8bit", m69_code, sizeof(m69_code), 0x00400000);
        assert(m69_fn.insns.size() == 7);
        assert(m69_fn.insns[0].kind == ps4::lifter::OpKind::MovMemImm && m69_fn.insns[0].scale == 1 && m69_fn.insns[0].imm == 1);
        assert(m69_fn.insns[1].kind == ps4::lifter::OpKind::TestRegImm8 && m69_fn.insns[1].imm == 8);
        assert(m69_fn.insns[2].kind == ps4::lifter::OpKind::TestMemImm8 && m69_fn.insns[2].mem_disp == 2 && m69_fn.insns[2].imm == 4);
        assert(m69_fn.insns[3].kind == ps4::lifter::OpKind::AluMemImm8 && m69_fn.insns[3].scale == 1 && m69_fn.insns[3].imm == 2);
        assert(m69_fn.insns[4].kind == ps4::lifter::OpKind::CmpMemImm8 && m69_fn.insns[4].mem_disp == 8);
        assert(m69_fn.insns[5].kind == ps4::lifter::OpKind::CmpRegImm8 && m69_fn.insns[5].dst_reg == 1 && m69_fn.insns[5].imm == 5);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m69_fn, {});
        assert(emitted.find(", &val, 1);") != std::string::npos);
        assert(emitted.find("const uint8_t res = lhs & rhs;") != std::string::npos);
        assert(emitted.find("static_cast<uint8_t>(raw) | static_cast<uint8_t>") != std::string::npos);
        assert(emitted.find("const uint8_t lhs = static_cast<uint8_t>(ctx.regs[1]);") != std::string::npos);
    }

    // 44. Teste da Meta 70: xadd (0x0F 0xC1) e movd 32-bit (0x66 0x0F 0x6E/0x7E)
    {
        const uint8_t m70_code[] = {
            0x0F, 0xC1, 0xC8,             // xadd eax, ecx
            0xF0, 0x48, 0x0F, 0xC1, 0x57, 0x08, // lock xadd qword ptr [rdi + 8], rdx
            0x66, 0x0F, 0x6E, 0xC0,       // movd xmm0, eax
            0x66, 0x0F, 0x7E, 0xC1,       // movd ecx, xmm0
            0xC3                          // ret
        };
        const auto m70_fn = ps4::lifter::X86Lifter::lift_function(
            "test_xadd_movd", m70_code, sizeof(m70_code), 0x00400000);
        assert(m70_fn.insns.size() == 5);
        assert(m70_fn.insns[0].kind == ps4::lifter::OpKind::XaddRegReg && !m70_fn.insns[0].is_64bit);
        assert(m70_fn.insns[1].kind == ps4::lifter::OpKind::XaddMemReg && m70_fn.insns[1].is_64bit && m70_fn.insns[1].mem_disp == 8);
        assert(m70_fn.insns[2].kind == ps4::lifter::OpKind::MovqXmmReg && !m70_fn.insns[2].is_64bit);
        assert(m70_fn.insns[3].kind == ps4::lifter::OpKind::MovqRegXmm && !m70_fn.insns[3].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m70_fn, {});
        assert(emitted.find("const uint32_t sum = old_val + add_val;") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[7] + static_cast<int64_t>(8LL), &sum, 8);") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].u64[0] = static_cast<uint32_t>(ctx.regs[0]);") != std::string::npos);
        assert(emitted.find("ctx.regs[1] = ctx.xmm[0].u32[0];") != std::string::npos);
    }

    // 45. Teste da Meta 71: cmpxchg e xchg em memória [base+disp]
    {
        const uint8_t m71_code[] = {
            0xF0, 0x48, 0x0F, 0xB1, 0x57, 0x08, // lock cmpxchg qword ptr [rdi + 8], rdx
            0x87, 0x46, 0x04,                   // xchg dword ptr [rsi + 4], eax
            0xC3                                // ret
        };
        const auto m71_fn = ps4::lifter::X86Lifter::lift_function(
            "test_atomic_mem", m71_code, sizeof(m71_code), 0x00400000);
        assert(m71_fn.insns.size() == 3);
        assert(m71_fn.insns[0].kind == ps4::lifter::OpKind::CmpxchgMemReg && m71_fn.insns[0].is_64bit && m71_fn.insns[0].mem_disp == 8);
        assert(m71_fn.insns[1].kind == ps4::lifter::OpKind::XchgMemReg && !m71_fn.insns[1].is_64bit && m71_fn.insns[1].mem_disp == 4);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m71_fn, {});
        assert(emitted.find("mem.atomic_compare_exchange(ctx.regs[7] + static_cast<int64_t>(8LL), acc, ctx.regs[2], 8)") != std::string::npos);
        assert(emitted.find("mem.write_bytes(ctx.regs[6] + static_cast<int64_t>(4LL), &new_val, 4);") != std::string::npos);
    }

    // Meta 253: CMPXCHG16B com endereço em registrador estendido.
    {
        const uint8_t code[] = {0xF0, 0x49, 0x0F, 0xC7, 0x08, 0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("cmpxchg16b", code, sizeof(code), 0x400000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::Cmpxchg16bMem);
        assert(fn.insns[0].dst_reg == 8 && fn.insns[0].locked && fn.insns[0].length == 5);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.atomic_compare_exchange128(ctx.regs[8]") != std::string::npos);
        assert(emitted.find("ctx.rax() = expected_low; ctx.rdx() = expected_high;") != std::string::npos);
    }

    // Meta 258: CMPXCHG16B com operando relativo a RIP.
    {
        const uint8_t code[] = {0xF0, 0x48, 0x0F, 0xC7, 0x0D, 0x73, 0xA5, 0xCF, 0x00};
        const auto insn = ps4::lifter::X86Lifter::decode_one(code, sizeof(code), 0x127B144);
        assert(insn.kind == ps4::lifter::OpKind::Cmpxchg16bRipRel);
        assert(insn.target_addr == 0x1F756C0 && insn.length == sizeof(code) && insn.locked);
        ps4::lifter::LiftedFunction fn;
        fn.name = "cmpxchg16b_rip";
        fn.insns.push_back(insn);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.atomic_compare_exchange128(0x1F756C0ULL") != std::string::npos);
    }

    // Meta 258: AND RAX, imm32 accumulator form must retain the following instruction boundary.
    {
        const uint8_t code[] = {
            0x48,0x25,0x00,0xC0,0xFF,0xFF,
            0x48,0x89,0x83,0x58,0x29,0x00,0x00,
            0x48,0x63,0x8B,0x04,0x01,0x00,0x00,0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("and_rax_imm32", code, sizeof(code), 0x7C4EE0);
        assert(fn.insns.size() >= 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AndRegImm32);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].is_64bit);
        assert(fn.insns[0].imm == -16384 && fn.insns[0].length == 6);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::MovMemDispReg && fn.insns[1].length == 7);
        assert(fn.insns[2].address == 0x7C4EED);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] & static_cast<uint64_t>(-16384LL)") != std::string::npos);
    }

    // Meta 259: conditional fallthrough must skip overlapping decoded instructions.
    {
        ps4::lifter::LiftedFunction fn;
        fn.name = "overlapping_jcc_fallthrough";
        ps4::lifter::DecodedInsn branch;
        branch.address = 0x1000;
        branch.length = 6;
        branch.kind = ps4::lifter::OpKind::JeRel;
        branch.target_addr = 0x1010;
        fn.insns.push_back(branch);
        ps4::lifter::DecodedInsn overlap;
        overlap.address = 0x1001;
        overlap.length = 1;
        overlap.kind = ps4::lifter::OpKind::Nop;
        overlap.raw_mnemonic = "nop";
        fn.insns.push_back(overlap);
        ps4::lifter::DecodedInsn fallthrough;
        fallthrough.address = 0x1006;
        fallthrough.length = 1;
        fallthrough.kind = ps4::lifter::OpKind::Ret;
        fallthrough.raw_mnemonic = "ret";
        fn.insns.push_back(fallthrough);
        ps4::lifter::DecodedInsn target;
        target.address = 0x1010;
        target.length = 1;
        target.kind = ps4::lifter::OpKind::Ret;
        target.raw_mnemonic = "ret";
        fn.insns.push_back(target);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("if (ctx.zf) goto loc_1010;") != std::string::npos);
        assert(emitted.find("goto loc_1006;") != std::string::npos);
        assert(emitted.find("loc_1006:\n") != std::string::npos);
    }

    // Meta 253: AVX das rotinas de inicialização do PRX preserva o fluxo de instruções e a pilha.
    {
        const uint8_t code[] = {
            0xC5,0xFA,0x7E,0x0D,0x68,0x65,0xA6,0x08,
            0xC5,0xF9,0x10,0x15,0x60,0x57,0xA6,0x08,
            0xC4,0xE1,0xF9,0x6E,0xC0, 0xC4,0xE1,0xF9,0x6E,0xE2,
            0x48,0x89,0x05,0xA7,0xEB,0x33,0x0A, 0x48,0x89,0x15,0xA8,0xEB,0x33,0x0A,
            0xC5,0xF9,0x62,0xC1, 0xC5,0xD9,0x62,0xC9,
            0xC5,0xF9,0x5C,0xC2, 0xC5,0xF1,0x5C,0xCA,
            0xC5,0xF9,0xC6,0xD8,0x01, 0xC5,0xF1,0xC6,0xD1,0x01,
            0xC5,0xE3,0x58,0xC0, 0xC5,0xEB,0x58,0xC9,
            0xC5,0xFB,0x5E,0xC1, 0xC5,0xFB,0x11,0x05,0x82,0xEB,0x33,0x0A,
            0x5D,0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("ps5_prx_avx_init", code, sizeof(code), 0x2C46060);
        assert(fn.insns.front().kind == ps4::lifter::OpKind::VexMovIntLoad && fn.insns.front().length == 8);
        assert(std::none_of(fn.insns.begin(), fn.insns.end(), [](const auto& insn) {
            return insn.kind == ps4::lifter::OpKind::Unknown;
        }));
        assert(std::any_of(fn.insns.begin(), fn.insns.end(), [](const auto& insn) {
            return insn.kind == ps4::lifter::OpKind::VexUnpackLowDword;
        }));
        assert(std::count_if(fn.insns.begin(), fn.insns.end(), [](const auto& insn) {
            return insn.kind == ps4::lifter::OpKind::VexPackedFloat3Op && insn.is_64bit;
        }) == 2);
    }
    // Meta 425: VPUNPCKHDQ alterna os dois dwords altos dos operandos XMM.
    {
        const uint8_t code[] = {0xC5,0xC1,0x6A,0xC6,0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vpunpckhdq_xmm", code, sizeof(code), 0x37A24C);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexUnpackHighDword);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].scale == 7 && fn.insns[0].src_reg == 6);
        assert(fn.insns[0].length == 4);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("o[0]=l[2]; o[1]=r[2]; o[2]=l[3]; o[3]=r[3];") != std::string::npos);
        assert(emitted.find("result[2]=0; result[3]=0;") != std::string::npos);

        const uint8_t memory_code[] = {0xC5,0xC1,0x6A,0x46,0x10,0xC3};
        const auto memory_fn = ps4::lifter::X86Lifter::lift_function(
            "vpunpckhdq_xmm_mem", memory_code, sizeof(memory_code), 0x37A24C);
        assert(memory_fn.insns[0].kind == ps4::lifter::OpKind::VexUnpackHighDword);
        assert(memory_fn.insns[0].index_reg == 6 && memory_fn.insns[0].mem_disp == 16);
        const auto memory_emitted = ps4::emitter::CppEmitter::emit_function_cpp(memory_fn, {});
        assert(memory_emitted.find("mem.read_bytes(ctx.regs[6] + static_cast<int64_t>(16LL), rhs_words, 16)") != std::string::npos);
    }
    {
        const uint8_t code[] = {0xC4,0xE2,0x7D,0x19,0x05,0xCF,0xDF,0xD6,0x00,0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vbroadcastsd_rip", code, sizeof(code), 0x11DF3B0);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBroadcastSdRipRel);
        assert(fn.insns[0].length == 9 && fn.insns[0].dst_reg == 0);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read64(0x1F4D388ULL)") != std::string::npos);
    }
    {
        const uint8_t code[] = {0x0F,0xAF,0x4D,0xB4,0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("imul_mem32", code, sizeof(code), 0x392E56);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::ImulRegMem);
        assert(fn.insns[0].dst_reg == 1 && fn.insns[0].src_reg == 5 && fn.insns[0].mem_disp == -0x4C);
        assert(!fn.insns[0].is_64bit && fn.insns[0].length == 4);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.read_bytes(ctx.regs[5] + static_cast<int64_t>(-76LL), &raw, 4)") != std::string::npos);
        assert(emitted.find("ctx.regs[1] = result; const bool overflow") != std::string::npos);
    }
    {
        const uint8_t code[] = {0x48,0x05,0x01,0xF0,0xFF,0xFF,0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("add_rax_imm32", code, sizeof(code), 0x16AFE8F);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AddRaxImm32);
        assert(fn.insns[0].imm == -4095);
        assert(fn.insns[0].length == 6);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("static_cast<int64_t>(-4095LL)") != std::string::npos);
        assert(emitted.find("ctx.cf = res < lhs") != std::string::npos);
    }
    {
        const uint8_t code[] = {0x44,0x28,0xF8,0xC3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("sub_al_r15b", code, sizeof(code), 0xAEC835);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::SubByteRegReg);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].src_reg == 15 && fn.insns[0].length == 3);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[0] = (ctx.regs[0] & ~0xFFULL)") != std::string::npos);
        assert(emitted.find("ctx.cf = lhs < rhs") != std::string::npos);
    }

    // 46. Teste da Meta 72: inc/dec (0xFF /0 /1) e not/neg (0xF7 /2 /3) em memória [base+disp]
    {
        const uint8_t m72_code[] = {
            0x48, 0xFF, 0x47, 0x08, // inc qword ptr [rdi + 8]
            0xFF, 0x4E, 0x04,       // dec dword ptr [rsi + 4]
            0xF7, 0x53, 0x10,       // not dword ptr [rbx + 16]
            0x48, 0xF7, 0x58, 0x18, // neg qword ptr [rax + 24]
            0xC3                    // ret
        };
        const auto m72_fn = ps4::lifter::X86Lifter::lift_function(
            "test_unary_mem", m72_code, sizeof(m72_code), 0x00400000);
        assert(m72_fn.insns.size() == 5);
        assert(m72_fn.insns[0].kind == ps4::lifter::OpKind::IncMem && m72_fn.insns[0].is_64bit && m72_fn.insns[0].mem_disp == 8);
        assert(m72_fn.insns[1].kind == ps4::lifter::OpKind::DecMem && !m72_fn.insns[1].is_64bit && m72_fn.insns[1].mem_disp == 4);
        assert(m72_fn.insns[2].kind == ps4::lifter::OpKind::NotMem && !m72_fn.insns[2].is_64bit && m72_fn.insns[2].mem_disp == 16);
        assert(m72_fn.insns[3].kind == ps4::lifter::OpKind::NegMem && m72_fn.insns[3].is_64bit && m72_fn.insns[3].mem_disp == 24);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m72_fn, {});
        assert(emitted.find("const uint64_t res = static_cast<uint64_t>(cur + 1);") != std::string::npos);
        assert(emitted.find("const uint32_t res = static_cast<uint32_t>(cur - 1);") != std::string::npos);
        assert(emitted.find("const uint32_t res = static_cast<uint32_t>(~cur);") != std::string::npos);
        assert(emitted.find("const uint64_t res = static_cast<uint64_t>(-static_cast<int64_t>(cur));") != std::string::npos);
    }

    // 47. Teste da Meta 73: deslocamentos e rotações em memória [base+disp] (0xC1, 0xD1, 0xD3)
    {
        const uint8_t m73_code[] = {
            0x48, 0xC1, 0x67, 0x08, 0x04, // shl qword ptr [rdi + 8], 4
            0xD1, 0x6E, 0x04,             // shr dword ptr [rsi + 4], 1
            0x48, 0xD3, 0x7B, 0x10,       // sar qword ptr [rbx + 16], cl
            0xC1, 0x40, 0x0C, 0x03,       // rol dword ptr [rax + 12], 3
            0xD3, 0x4A, 0x18,             // ror dword ptr [rdx + 24], cl
            0xC3                          // ret
        };
        const auto m73_fn = ps4::lifter::X86Lifter::lift_function(
            "test_shift_mem", m73_code, sizeof(m73_code), 0x00400000);
        assert(m73_fn.insns.size() == 6);
        assert(m73_fn.insns[0].kind == ps4::lifter::OpKind::ShiftMemImm && m73_fn.insns[0].scale == 4 && m73_fn.insns[0].imm == 4 && m73_fn.insns[0].is_64bit);
        assert(m73_fn.insns[1].kind == ps4::lifter::OpKind::ShiftMemImm && m73_fn.insns[1].scale == 5 && m73_fn.insns[1].imm == 1 && !m73_fn.insns[1].is_64bit);
        assert(m73_fn.insns[2].kind == ps4::lifter::OpKind::ShiftMemCl  && m73_fn.insns[2].scale == 7 && m73_fn.insns[2].is_64bit);
        assert(m73_fn.insns[3].kind == ps4::lifter::OpKind::ShiftMemImm && m73_fn.insns[3].scale == 0 && m73_fn.insns[3].imm == 3);
        assert(m73_fn.insns[4].kind == ps4::lifter::OpKind::ShiftMemCl  && m73_fn.insns[4].scale == 1);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m73_fn, {});
        assert(emitted.find("const uint64_t res = static_cast<uint64_t>(cur << sh);") != std::string::npos);
        assert(emitted.find("const uint32_t res = static_cast<uint32_t>(cur >> sh);") != std::string::npos);
        assert(emitted.find("const uint64_t res = static_cast<uint64_t>(static_cast<int64_t>(cur) >> sh);") != std::string::npos);
        assert(emitted.find("const uint32_t res = std::rotl(cur, sh);") != std::string::npos);
        assert(emitted.find("const uint32_t res = std::rotr(cur, sh);") != std::string::npos);
    }

    // 48. Teste da Meta 74: operações SSE2 escalares (ss/sd) com memória [base+disp]
    {
        const uint8_t m74_code[] = {
            0xF3, 0x0F, 0x58, 0x47, 0x04, // addss xmm0, dword ptr [rdi + 4]
            0xF3, 0x0F, 0x59, 0x4E, 0x08, // mulss xmm1, dword ptr [rsi + 8]
            0xF2, 0x0F, 0x5C, 0x53, 0x10, // subsd xmm2, qword ptr [rbx + 16]
            0xF2, 0x0F, 0x5E, 0x58, 0x18, // divsd xmm3, qword ptr [rax + 24]
            0xC3                          // ret
        };
        const auto m74_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_scalar_mem", m74_code, sizeof(m74_code), 0x00400000);
        assert(m74_fn.insns.size() == 5);
        assert(m74_fn.insns[0].kind == ps4::lifter::OpKind::ScalarFloatMem && !m74_fn.insns[0].is_64bit && m74_fn.insns[0].scale == 0x58 && m74_fn.insns[0].imm == 4);
        assert(m74_fn.insns[1].kind == ps4::lifter::OpKind::ScalarFloatMem && !m74_fn.insns[1].is_64bit && m74_fn.insns[1].scale == 0x59 && m74_fn.insns[1].imm == 8);
        assert(m74_fn.insns[2].kind == ps4::lifter::OpKind::ScalarFloatMem && m74_fn.insns[2].is_64bit && m74_fn.insns[2].scale == 0x5C && m74_fn.insns[2].imm == 16);
        assert(m74_fn.insns[3].kind == ps4::lifter::OpKind::ScalarFloatMem && m74_fn.insns[3].is_64bit && m74_fn.insns[3].scale == 0x5E && m74_fn.insns[3].imm == 24);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m74_fn, {});
        assert(emitted.find("ctx.xmm[0].f32[0] += rhs;") != std::string::npos);
        assert(emitted.find("ctx.xmm[1].f32[0] *= rhs;") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].f64[0] -= rhs;") != std::string::npos);
        assert(emitted.find("ctx.xmm[3].f64[0] /= rhs;") != std::string::npos);
    }

    // 49. Teste da Meta 75: ucomiss/ucomisd, cvtsi2ss/sd e sqrtss/sd com memória [base+disp]
    {
        const uint8_t m75_code[] = {
            0x0F, 0x2E, 0x47, 0x04,       // ucomiss xmm0, dword ptr [rdi + 4]
            0x66, 0x0F, 0x2E, 0x4E, 0x08, // ucomisd xmm1, qword ptr [rsi + 8]
            0xF3, 0x0F, 0x2A, 0x53, 0x10, // cvtsi2ss xmm2, dword ptr [rbx + 16]
            0xF2, 0x48, 0x0F, 0x2A, 0x58, 0x18, // cvtsi2sd xmm3, qword ptr [rax + 24]
            0xF3, 0x0F, 0x51, 0x47, 0x0C, // sqrtss xmm0, dword ptr [rdi + 12]
            0xF2, 0x0F, 0x51, 0x4E, 0x20, // sqrtsd xmm1, qword ptr [rsi + 32]
            0xC3                          // ret
        };
        const auto m75_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_misc_mem", m75_code, sizeof(m75_code), 0x00400000);
        assert(m75_fn.insns.size() == 7);
        assert(m75_fn.insns[0].kind == ps4::lifter::OpKind::UcomiMem && !m75_fn.insns[0].is_64bit && m75_fn.insns[0].imm == 4);
        assert(m75_fn.insns[1].kind == ps4::lifter::OpKind::UcomiMem && m75_fn.insns[1].is_64bit && m75_fn.insns[1].imm == 8);
        assert(m75_fn.insns[2].kind == ps4::lifter::OpKind::Cvtsi2fpMem && !m75_fn.insns[2].is_64bit && m75_fn.insns[2].scale == 4);
        assert(m75_fn.insns[3].kind == ps4::lifter::OpKind::Cvtsi2fpMem && m75_fn.insns[3].is_64bit && m75_fn.insns[3].scale == 8);
        assert(m75_fn.insns[4].kind == ps4::lifter::OpKind::SqrtScalarMem && !m75_fn.insns[4].is_64bit && m75_fn.insns[4].imm == 12);
        assert(m75_fn.insns[5].kind == ps4::lifter::OpKind::SqrtScalarMem && m75_fn.insns[5].is_64bit && m75_fn.insns[5].imm == 32);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m75_fn, {});
        assert(emitted.find("const float lhs = ctx.xmm[0].f32[0];") != std::string::npos);
        assert(emitted.find("const double lhs = ctx.xmm[1].f64[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[2].f32[0] = static_cast<float>(static_cast<int32_t>(raw));") != std::string::npos);
        assert(emitted.find("ctx.xmm[3].f64[0] = static_cast<double>(static_cast<int64_t>(raw));") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].f32[0] = std::sqrt(rhs);") != std::string::npos);
        assert(emitted.find("ctx.xmm[1].f64[0] = std::sqrt(rhs);") != std::string::npos);
    }

    // 50. Teste da Meta 76: operações SSE2 vetoriais 128-bit com memória [base+disp]
    {
        const uint8_t m76_code[] = {
            0x0F, 0x58, 0x47, 0x10,       // addps xmm0, xmmword ptr [rdi + 16]
            0x0F, 0x59, 0x4E, 0x20,       // mulps xmm1, xmmword ptr [rsi + 32]
            0x0F, 0x57, 0x53, 0x30,       // xorps xmm2, xmmword ptr [rbx + 48]
            0x66, 0x0F, 0xEF, 0x58, 0x40, // pxor  xmm3, xmmword ptr [rax + 64]
            0xC3                          // ret
        };
        const auto m76_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_vec128_mem", m76_code, sizeof(m76_code), 0x00400000);
        assert(m76_fn.insns.size() == 5);
        assert(m76_fn.insns[0].kind == ps4::lifter::OpKind::Vec128FloatMem && m76_fn.insns[0].scale == 0x58 && m76_fn.insns[0].imm == 16);
        assert(m76_fn.insns[1].kind == ps4::lifter::OpKind::Vec128FloatMem && m76_fn.insns[1].scale == 0x59 && m76_fn.insns[1].imm == 32);
        assert(m76_fn.insns[2].kind == ps4::lifter::OpKind::Vec128BitwiseMem && m76_fn.insns[2].scale == 0x57 && m76_fn.insns[2].imm == 48);
        assert(m76_fn.insns[3].kind == ps4::lifter::OpKind::Vec128BitwiseMem && m76_fn.insns[3].scale == 0xEF && m76_fn.insns[3].imm == 64);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m76_fn, {});
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[0].f32[i] += rhs[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[1].f32[i] *= rhs[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[2].u64[i] ^= rhs[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[3].u64[i] ^= rhs[i];") != std::string::npos);
    }

    // 51. Teste da Meta 77: operações SSE2 vetoriais de dupla precisão (pd) e movapd/movupd
    {
        const uint8_t m77_code[] = {
            0x66, 0x0F, 0x28, 0xC1,       // movapd xmm0, xmm1
            0x66, 0x0F, 0x58, 0xC2,       // addpd xmm0, xmm2
            0x66, 0x0F, 0x59, 0x4F, 0x10, // mulpd xmm1, xmmword ptr [rdi + 16]
            0x66, 0x0F, 0x57, 0xDA,       // xorpd xmm3, xmm2
            0x66, 0x0F, 0x10, 0x46, 0x20, // movupd xmm0, xmmword ptr [rsi + 32]
            0xC3                          // ret
        };
        const auto m77_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_double_vec", m77_code, sizeof(m77_code), 0x00400000);
        assert(m77_fn.insns.size() == 6);
        assert(m77_fn.insns[0].kind == ps4::lifter::OpKind::MovapsRegReg);
        assert(m77_fn.insns[1].kind == ps4::lifter::OpKind::Vec128DoubleReg && m77_fn.insns[1].scale == 0x58);
        assert(m77_fn.insns[2].kind == ps4::lifter::OpKind::Vec128FloatMem && m77_fn.insns[2].is_64bit && m77_fn.insns[2].scale == 0x59);
        assert(m77_fn.insns[3].kind == ps4::lifter::OpKind::XorpsRegReg);
        assert(m77_fn.insns[4].kind == ps4::lifter::OpKind::MovXmm128Mem && m77_fn.insns[4].imm == 32);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m77_fn, {});
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[0].f64[i] += ctx.xmm[2].f64[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[1].f64[i] *= rhs[i];") != std::string::npos);
    }

    // 52. Teste da Meta 78: operações SSE2 inteiras empacotadas (paddd/psubd/paddq/psubq/pand/por)
    {
        const uint8_t m78_code[] = {
            0x66, 0x0F, 0xFE, 0xC1,       // paddd xmm0, xmm1
            0x66, 0x0F, 0xFA, 0xD3,       // psubd xmm2, xmm3
            0x66, 0x0F, 0xD4, 0x47, 0x10, // paddq xmm0, xmmword ptr [rdi + 16]
            0x66, 0x0F, 0xDB, 0xCE,       // pand  xmm1, xmm6
            0x66, 0x0F, 0xEB, 0x56, 0x20, // por   xmm2, xmmword ptr [rsi + 32]
            0xC3                          // ret
        };
        const auto m78_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_int_vec", m78_code, sizeof(m78_code), 0x00400000);
        assert(m78_fn.insns.size() == 6);
        assert(m78_fn.insns[0].kind == ps4::lifter::OpKind::Vec128IntReg && m78_fn.insns[0].scale == 0xFE);
        assert(m78_fn.insns[1].kind == ps4::lifter::OpKind::Vec128IntReg && m78_fn.insns[1].scale == 0xFA);
        assert(m78_fn.insns[2].kind == ps4::lifter::OpKind::Vec128IntMem && m78_fn.insns[2].scale == 0xD4 && m78_fn.insns[2].imm == 16);
        assert(m78_fn.insns[3].kind == ps4::lifter::OpKind::Vec128IntReg && m78_fn.insns[3].scale == 0xDB);
        assert(m78_fn.insns[4].kind == ps4::lifter::OpKind::Vec128IntMem && m78_fn.insns[4].scale == 0xEB && m78_fn.insns[4].imm == 32);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m78_fn, {});
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[0].u32[i] += ctx.xmm[1].u32[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 4; ++i) ctx.xmm[2].u32[i] -= ctx.xmm[3].u32[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[0].u64[i] += rhs[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[1].u64[i] &= ctx.xmm[6].u64[i];") != std::string::npos);
        assert(emitted.find("for (int i = 0; i < 2; ++i) ctx.xmm[2].u64[i] |= rhs[i];") != std::string::npos);
    }

    // 53. Teste da Meta 79: deslocamentos e comparações SSE2 empacotadas (pslld/psrld/psrad/psllq/pcmpeqd/pcmpgtd)
    {
        const uint8_t m79_code[] = {
            0x66, 0x0F, 0x72, 0xF0, 0x04, // pslld xmm0, 4
            0x66, 0x0F, 0x72, 0xD1, 0x02, // psrld xmm1, 2
            0x66, 0x0F, 0x72, 0xE2, 0x01, // psrad xmm2, 1
            0x66, 0x0F, 0x73, 0xF3, 0x08, // psllq xmm3, 8
            0x66, 0x0F, 0x76, 0xC1,       // pcmpeqd xmm0, xmm1
            0x66, 0x0F, 0x66, 0xD3,       // pcmpgtd xmm2, xmm3
            0xC3                          // ret
        };
        const auto m79_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sse_shift_cmp", m79_code, sizeof(m79_code), 0x00400000);
        assert(m79_fn.insns.size() == 7);
        assert(m79_fn.insns[0].kind == ps4::lifter::OpKind::Vec128ShiftImm && !m79_fn.insns[0].is_64bit && m79_fn.insns[0].scale == 2 && m79_fn.insns[0].imm == 4);
        assert(m79_fn.insns[1].kind == ps4::lifter::OpKind::Vec128ShiftImm && !m79_fn.insns[1].is_64bit && m79_fn.insns[1].scale == 0 && m79_fn.insns[1].imm == 2);
        assert(m79_fn.insns[2].kind == ps4::lifter::OpKind::Vec128ShiftImm && !m79_fn.insns[2].is_64bit && m79_fn.insns[2].scale == 1 && m79_fn.insns[2].imm == 1);
        assert(m79_fn.insns[3].kind == ps4::lifter::OpKind::Vec128ShiftImm && m79_fn.insns[3].is_64bit && m79_fn.insns[3].scale == 2 && m79_fn.insns[3].imm == 8);
        assert(m79_fn.insns[4].kind == ps4::lifter::OpKind::Vec128CmpReg && m79_fn.insns[4].scale == 0x76);
        assert(m79_fn.insns[5].kind == ps4::lifter::OpKind::Vec128CmpReg && m79_fn.insns[5].scale == 0x66);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m79_fn, {});
        assert(emitted.find("ctx.xmm[0].u32[i] <<= 4;") != std::string::npos);
        assert(emitted.find("ctx.xmm[1].u32[i] >>= 2;") != std::string::npos);
        assert(emitted.find("ctx.xmm[3].u64[i] <<= 8;") != std::string::npos);
        assert(emitted.find("== static_cast<int32_t>(ctx.xmm[1].u32[i])) ? 0xFFFFFFFFu : 0u;") != std::string::npos);
        assert(emitted.find("> static_cast<int32_t>(ctx.xmm[3].u32[i])) ? 0xFFFFFFFFu : 0u;") != std::string::npos);
    }

    // 54. Teste da Meta 82: tabela de NIDs separada por SDK (OrbisPS4 vs ProsperoPS5)
    {
        ps4::loader::NidResolver resolver;
        assert(resolver.count_for_profile(ps4::loader::SdkProfile::OrbisPS4) >= 1);
        assert(resolver.count_for_profile(ps4::loader::SdkProfile::ProsperoPS5) >= 2);
        assert(resolver.resolve_symbol("sceKernelOpen", ps4::loader::SdkProfile::OrbisPS4).has_value());
        assert(resolver.resolve_symbol("sceKernelOpen", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        assert(resolver.resolve_symbol("sceGnmSubmitCommandBuffers", ps4::loader::SdkProfile::OrbisPS4).has_value());
        const auto submit_flip = resolver.resolve_nid("xbxNatawohc", ps4::loader::SdkProfile::OrbisPS4);
        assert(submit_flip.has_value() && submit_flip->symbol_name == "sceGnmSubmitAndFlipCommandBuffers" &&
               submit_flip->hle_stub_name == "ps4::runtime::orbis::sceGnmSubmitAndFlipCommandBuffers");
        assert(!resolver.resolve_nid("xbxNatawohc", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        const auto submit_done = resolver.resolve_nid("yvZ73uQUqrk", ps4::loader::SdkProfile::OrbisPS4);
        assert(submit_done.has_value() && submit_done->symbol_name == "sceGnmSubmitDone" &&
               submit_done->hle_stub_name == "ps4::runtime::orbis::sceGnmSubmitDone");
        assert(!resolver.resolve_nid("yvZ73uQUqrk", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        assert(!resolver.resolve_symbol("sceGnmSubmitCommandBuffers", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        const auto set_ps = resolver.resolve_nid("bQVd5YzCal0", ps4::loader::SdkProfile::OrbisPS4);
        assert(set_ps.has_value() && set_ps->symbol_name == "sceGnmSetPsShader");
        assert(!resolver.resolve_nid("bQVd5YzCal0", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        const auto set_cs = resolver.resolve_nid("KXltnCwEJHQ", ps4::loader::SdkProfile::OrbisPS4);
        assert(set_cs.has_value() && set_cs->module_name == "libSceGnmDriver" &&
               set_cs->symbol_name == "sceGnmSetCsShader" &&
               set_cs->hle_stub_name == "ps4::runtime::orbis::sceGnmSetCsShader");
        assert(!resolver.resolve_nid("KXltnCwEJHQ", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        const auto user_pa = resolver.resolve_nid("jg33rEKLfVs", ps4::loader::SdkProfile::OrbisPS4);
        assert(user_pa.has_value() && user_pa->symbol_name == "sceGnmIsUserPaEnabled" &&
               user_pa->hle_stub_name == "ps4::runtime::orbis::sceGnmIsUserPaEnabled");
        assert(!resolver.resolve_nid("jg33rEKLfVs", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        const auto default_gnm = resolver.resolve_nid("QhnyReteJ1M", ps4::loader::SdkProfile::OrbisPS4);
        assert(default_gnm.has_value() &&
               default_gnm->symbol_name == "sceGnmDrawInitDefaultHardwareState175");
        assert(resolver.resolve_symbol("sceAgcDriverSubmitCommandBuffers", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        assert(!resolver.resolve_symbol("sceAgcDriverSubmitCommandBuffers", ps4::loader::SdkProfile::OrbisPS4).has_value());
    }

    // 55. Teste da Meta 85: parsing de PT_DYNAMIC / DT_SCE_SYMTAB_SZ / DT_JMPREL sem section headers
    {
        std::vector<uint8_t> dyn_elf(0x3000, 0);
        ps4::loader::Elf64_Ehdr eh{};
        eh.e_ident[0] = 0x7F; eh.e_ident[1] = 'E'; eh.e_ident[2] = 'L'; eh.e_ident[3] = 'F';
        eh.e_ident[4] = ps4::loader::ELFCLASS64; eh.e_ident[5] = 1; eh.e_ident[6] = 1;
        eh.e_type = ps4::loader::ET_SCE_DYNEXEC;
        eh.e_machine = ps4::loader::EM_X86_64;
        eh.e_version = 1;
        eh.e_entry = 0x1000;
        eh.e_phoff = 0x40;
        eh.e_ehsize = sizeof(ps4::loader::Elf64_Ehdr);
        eh.e_phentsize = sizeof(ps4::loader::Elf64_Phdr);
        eh.e_phnum = 2;
        std::memcpy(dyn_elf.data(), &eh, sizeof(eh));

        ps4::loader::Elf64_Phdr ph_load{};
        ph_load.p_type = ps4::loader::PT_LOAD;
        ph_load.p_flags = ps4::loader::PF_R | ps4::loader::PF_X;
        ph_load.p_offset = 0x1000;
        ph_load.p_vaddr = 0x1000;
        ph_load.p_filesz = 0x1000;
        ph_load.p_memsz = 0x1000;
        std::memcpy(dyn_elf.data() + 0x40, &ph_load, sizeof(ph_load));

        ps4::loader::Elf64_Phdr ph_dyn{};
        ph_dyn.p_type = ps4::loader::PT_DYNAMIC;
        ph_dyn.p_offset = 0x2000;
        ph_dyn.p_vaddr = 0x2000;
        ph_dyn.p_filesz = 8 * sizeof(ps4::loader::Elf64_Dyn);
        ph_dyn.p_memsz = ph_dyn.p_filesz;
        std::memcpy(dyn_elf.data() + 0x40 + sizeof(ps4::loader::Elf64_Phdr), &ph_dyn, sizeof(ph_dyn));

        // Segmento LOAD em 0x1000: strtab em +0x00, symtab em +0x40, jmprel em +0x100
        const char str_data[] = "\0sceKernelOpen#libkernel#libkernel\0";
        std::memcpy(dyn_elf.data() + 0x1000, str_data, sizeof(str_data));

        ps4::loader::Elf64_Sym sym1{};
        sym1.st_name = 1;
        sym1.st_info = 0x12; // STB_GLOBAL | STT_FUNC
        std::memcpy(dyn_elf.data() + 0x1040 + sizeof(ps4::loader::Elf64_Sym), &sym1, sizeof(sym1));

        ps4::loader::Elf64_Rela rela{};
        rela.r_offset = 0x1800;
        rela.r_info = (1ULL << 32) | ps4::loader::R_X86_64_JUMP_SLOT;
        std::memcpy(dyn_elf.data() + 0x1100, &rela, sizeof(rela));

        rela.r_offset = 0x1810;
        rela.r_info = ps4::loader::R_X86_64_RELATIVE;
        rela.r_addend = 0x1234;
        std::memcpy(dyn_elf.data() + 0x1140, &rela, sizeof(rela));

        ps4::loader::Elf64_Dyn dyns[8] = {
            {ps4::loader::DT_SCE_RELA, 0x1140},
            {ps4::loader::DT_SCE_RELASZ, sizeof(ps4::loader::Elf64_Rela)},
            {ps4::loader::DT_STRTAB, 0x1000},
            {ps4::loader::DT_SYMTAB, 0x1040},
            {ps4::loader::DT_SCE_SYMTAB_SZ, 2 * sizeof(ps4::loader::Elf64_Sym)},
            {ps4::loader::DT_JMPREL, 0x1100},
            {ps4::loader::DT_PLTRELSZ, sizeof(ps4::loader::Elf64_Rela)},
            {ps4::loader::DT_NULL, 0}
        };
        std::memcpy(dyn_elf.data() + 0x2000, dyns, sizeof(dyns));

        const auto loaded = ps4::loader::BinaryLoader::load_from_bytes(dyn_elf, "test_dyn.bin");
        assert(loaded.symbols.size() == 1);
        assert(loaded.symbols[0].name == "sceKernelOpen#libkernel#libkernel");
        assert(loaded.relocations.size() == 2);
        assert(loaded.relocations[0].symbol_name == "sceKernelOpen#libkernel#libkernel");
        assert(loaded.relocations[0].type == ps4::loader::R_X86_64_JUMP_SLOT);
        assert(loaded.relocations[1].type == ps4::loader::R_X86_64_RELATIVE);
        assert(loaded.relocations[1].offset == 0x1810 && loaded.relocations[1].addend == 0x1234);
    }

    // Meta 237: SELF com PT_DYNAMIC dentro do segmento de metadados.
    {
        using namespace ps4::loader;
        std::vector<uint8_t> image(0x1000, 0);
        SelfHeader sh{}; sh.magic = PS4_SELF_MAGIC; sh.num_entries = 1;
        SelfEntry se{}; se.flags = (1ULL << 20) | 0x800; se.offset = 0x800;
        se.compressed_size = se.uncompressed_size = 0x200;
        std::memcpy(image.data(), &sh, sizeof(sh));
        std::memcpy(image.data() + sizeof(sh), &se, sizeof(se));
        const size_t elf = sizeof(sh) + sizeof(se);
        Elf64_Ehdr eh{};
        eh.e_ident[0] = 0x7f; eh.e_ident[1] = 'E'; eh.e_ident[2] = 'L'; eh.e_ident[3] = 'F';
        eh.e_ident[4] = ELFCLASS64; eh.e_ident[5] = 1; eh.e_ident[6] = 1;
        eh.e_machine = EM_X86_64; eh.e_type = ET_SCE_DYNAMIC;
        eh.e_phoff = sizeof(eh); eh.e_phnum = 2; eh.e_phentsize = sizeof(Elf64_Phdr);
        std::memcpy(image.data() + elf, &eh, sizeof(eh));
        Elf64_Phdr ph[2]{};
        ph[0].p_type = PT_DYNAMIC; ph[0].p_offset = 0x500; ph[0].p_filesz = 4 * sizeof(Elf64_Dyn);
        ph[1].p_type = PT_SCE_DYNLIBDATA; ph[1].p_offset = 0x400; ph[1].p_filesz = 0x200;
        std::memcpy(image.data() + elf + sizeof(eh), ph, sizeof(ph));
        const char names[] = "\0TestExport\0";
        std::memcpy(image.data() + 0x820, names, sizeof(names));
        Elf64_Sym sym{}; sym.st_name = 1; sym.st_info = 0x12; sym.st_shndx = 1; sym.st_value = 0x1000;
        std::memcpy(image.data() + 0x8a0 + sizeof(sym), &sym, sizeof(sym));
        Elf64_Dyn dyn[] = {{DT_SCE_STRTAB, 0x20}, {DT_SCE_SYMTAB, 0xa0},
                           {DT_SCE_SYMTAB_SZ, 2 * sizeof(sym)}, {DT_NULL, 0}};
        std::memcpy(image.data() + 0x900, dyn, sizeof(dyn));
        auto loaded = BinaryLoader::load_from_bytes(image, "self_metadata");
        assert(loaded.symbols.size() == 1 && loaded.symbols[0].name == "TestExport");
    }

    // Meta 236: contrato da pasta de dados e limite de memória direta.
    {
        ps4::runtime::MemorySpace mem(0x10000, 0x400000);
        ps4::runtime::CpuContext ctx{};
        ctx.rdi() = 0x400100;
        mem.write64(ctx.rdi() + 0x20, 15);
        const char folder[] = "/app0/Media";
        mem.write_bytes(ctx.rdi() + 8, folder, sizeof(folder));
        ps4::runtime::orbis::set_data_folder(ctx, mem);
        assert(ps4::runtime::VfsDevice::instance().data_folder() == folder);
        mem.write64(ctx.rdi() + 0x20, 32);
        mem.write64(ctx.rdi() + 8, 0x400200);
        const char long_folder[] = "/app0/Media/Data";
        mem.write_bytes(0x400200, long_folder, sizeof(long_folder));
        ps4::runtime::orbis::set_data_folder(ctx, mem);
        assert(ps4::runtime::VfsDevice::instance().data_folder() == long_folder);
        ps4::runtime::orbis::sceKernelGetDirectMemorySize(ctx, mem);
        assert(ctx.rax() == 0x40000000);
        ps4::runtime::VfsDevice::instance().set_data_folder("");
    }

    // Meta 235: consulta de regiões e prioridade de threads.
    {
        ps4::runtime::MemorySpace mem(0x1000000, 0x400000);
        mem.add_region({0x401000, 0x405000, 0, 5, 0, 0x10});
        ps4::runtime::CpuContext ctx{};
        ctx.rdi() = 0x402000; ctx.rsi() = 0; ctx.rdx() = 0x400100; ctx.rcx() = 0x48;
        ps4::runtime::orbis::sceKernelVirtualQuery(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400100) == 0x401000);
        assert(mem.read64(0x400108) == 0x405000 && mem.read32(0x400118) == 5);
        mem.configure_dynamic_range(0x800000, 0x900000);
        const auto mapped = mem.map_dynamic(0x4000, 0x4000, 3, 0x10000000);
        assert(mapped == 0x800000);
        ctx.rdi() = mapped; ctx.rdx() = 0x400100;
        ps4::runtime::orbis::sceKernelVirtualQuery(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(0x400110) == 0x10000000);
        ctx.rdi() = 0x700000;
        ps4::runtime::orbis::sceKernelVirtualQuery(ctx, mem);
        assert(ctx.rax() != 0);
        auto& sync = ps4::runtime::SyncManager::instance();
        ctx.rdi() = sync.current_thread_id(); ctx.rsi() = 500;
        ps4::runtime::orbis::scePthreadSetprio(ctx, mem);
        assert(ctx.rax() == 0);
        ctx.rsi() = 0x400100;
        ps4::runtime::orbis::scePthreadGetprio(ctx, mem);
        assert(ctx.rax() == 0 && mem.read32(0x400100) == 500);
        ctx.rsi() = 0;
        ps4::runtime::orbis::scePthreadSetprio(ctx, mem);
        assert(ctx.rax() == 0x80020016);
    }

    // Meta 234: afinidade virtual e estatísticas do heap.
    {
        auto& sync = ps4::runtime::SyncManager::instance();
        const auto self = sync.current_thread_id();
        uint64_t mask = 0;
        assert(sync.get_thread_affinity(self, mask) == 0);
        assert(sync.set_thread_affinity(self, 3) == 0);
        assert(sync.set_thread_affinity(self, 0) == 22);
        assert(sync.get_thread_affinity(0, mask) == 3);
        const auto child = sync.create_thread([&sync]() {
            uint64_t inherited = 0;
            assert(sync.get_thread_affinity(sync.current_thread_id(), inherited) == 0);
            return inherited;
        });
        uint64_t result = 0;
        assert(sync.join_thread(child, &result) == 0 && result == 3);
        assert(sync.get_thread_affinity(child, mask) == 3);

        ps4::runtime::MemorySpace mem(0x1000000, 0x400000);
        ps4::runtime::CpuContext ctx{};
        auto& heap = ps4::runtime::HeapAllocator::instance();
        heap.reset_for_tests();
        const auto block = heap.alloc(mem, 64);
        ctx.rdi() = 0x400100;
        mem.write32(ctx.rdi(), 0x00010028);
        ps4::runtime::orbis::scec_malloc_stats_fast(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(ctx.rdi() + 32) == 64);
        heap.free(block);
        ps4::runtime::orbis::scec_malloc_stats_fast(ctx, mem);
        assert(mem.read64(ctx.rdi() + 24) == 64 && mem.read64(ctx.rdi() + 32) == 0);
        mem.write32(ctx.rdi(), 0);
        ps4::runtime::orbis::scec_malloc_stats_fast(ctx, mem);
        assert(ctx.rax() == 0x80020016);
        heap.reset_for_tests();
    }

    // Meta 233: ciclo de vida dos mutexes da libc.
    {
        ps4::loader::NidResolver resolver;
        assert(resolver.resolve_nid("YaHc3GS7y7g")->hle_stub_name == "ps4::runtime::orbis::libc_mtx_init");
        ps4::runtime::MemorySpace mem(0x1000, 0x400000);
        ps4::runtime::CpuContext ctx{};
        ctx.rdi() = 0x400100;
        ps4::runtime::orbis::libc_mtx_init(ctx, mem);
        assert(ctx.rax() == 0 && mem.read64(ctx.rdi()) != 0);
        ps4::runtime::orbis::libc_mtx_lock(ctx, mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::libc_mtx_trylock(ctx, mem);
        assert(ctx.rax() == 3);
        ps4::runtime::orbis::libc_mtx_unlock(ctx, mem);
        assert(ctx.rax() == 0);
        ps4::runtime::orbis::libc_mtx_destroy(ctx, mem);
        assert(mem.read64(ctx.rdi()) == 0);
        ctx.rdi() = 0;
        ps4::runtime::orbis::libc_mtx_init(ctx, mem);
        assert(ctx.rax() == 4);
    }

    // 56. Teste da Meta 86: NIDs reais PS4/PS5 e descoberta de funções por símbolos/relocações
    {
        ps4::loader::NidResolver resolver;
        assert(resolver.resolve_nid("j4ViWNHEgww").has_value());
        assert(resolver.resolve_nid("j4ViWNHEgww")->symbol_name == "strlen");
        assert(resolver.resolve_nid("DfivPArhucg")->symbol_name == "memcmp");
        assert(resolver.resolve_nid("+BzXYkqYeLE")->symbol_name == "scePthreadSetspecific");
        assert(resolver.resolve_nid("tIhsqj0qsFE")->hle_stub_name == "ps4::runtime::orbis::scec_free");
        assert(resolver.resolve_nid("gQX+4GDQjpM")->hle_stub_name == "ps4::runtime::orbis::scec_malloc");
        assert(resolver.resolve_nid("3GPpjQdAMTw")->symbol_name == "__cxa_guard_acquire");
        assert(resolver.resolve_symbol("9rAeANT2tyE#j#j")->hle_stub_name == "ps4::runtime::orbis::scec_cxa_guard_release");
        assert(resolver.resolve_nid("hv1luiJrqQM")->symbol_name == "scePadInit");
        assert(resolver.resolve_nid("1G3lF1Gg1k8")->symbol_name == "sceKernelOpen");
        assert(resolver.resolve_nid("U46NwOiJpys")->symbol_name == "sceVideoOutSubmitFlip");
        assert(resolver.resolve_nid("6UgtwV+0zb4")->symbol_name == "scePthreadCreate");
        assert(resolver.resolve_nid("2Tb92quprl0", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "scePthreadCondInit");
        assert(resolver.resolve_nid("2Tb92quprl0", ps4::loader::SdkProfile::OrbisPS4)->module_name == "libkernel");
        assert(resolver.resolve_symbol("vNe1w4diLCs#A#B", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name == "ps4::runtime::orbis::tls_get_addr");
        assert(resolver.resolve_nid("f7KBOafysXo", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "sceKernelGetModuleInfoFromAddr");
        assert(resolver.resolve_symbol("f7KBOafysXo#A#B", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name == "ps4::runtime::orbis::sceKernelGetModuleInfoFromAddr");
        assert(resolver.resolve_nid("crb5j7mkk1c", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "_is_signal_return");
        assert(resolver.resolve_symbol("crb5j7mkk1c#A#B", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name == "ps4::runtime::orbis::is_signal_return");
        assert(resolver.resolve_nid("tZY4+SZNFhA", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "msync");
        assert(resolver.resolve_symbol("tZY4+SZNFhA#A#B", ps4::loader::SdkProfile::OrbisPS4)->hle_stub_name == "ps4::runtime::orbis::msync");
        assert(resolver.resolve_nid("zE-wXIZjLoM", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "sceKernelDebugRaiseExceptionOnReleaseMode");
        assert(resolver.resolve_nid("OMDRKKAZ8I4", ps4::loader::SdkProfile::OrbisPS4)->symbol_name == "sceKernelDebugRaiseException");
        assert(!resolver.resolve_nid("2Tb92quprl0", ps4::loader::SdkProfile::ProsperoPS5).has_value());
        assert(resolver.resolve_nid("Ujf3KzMvRmI")->symbol_name == "memalign");
        assert(resolver.resolve_nid("OGybVuPAhAY")->symbol_name == "reallocalign");
        assert(resolver.resolve_nid("EH-x713A99c")->hle_stub_name == "ps4::runtime::orbis::scec_atan2f");
        assert(resolver.resolve_nid("HUbZmOnT-Dg")->hle_stub_name == "ps4::runtime::orbis::scec_atan2");
        assert(resolver.resolve_nid("tcVi5SivF7Q")->symbol_name == "sprintf");
        assert(resolver.resolve_nid("eLdDw6l0-bU")->symbol_name == "snprintf");
        assert(resolver.resolve_nid("hcuQgD53UxM")->symbol_name == "printf");
        assert(resolver.resolve_nid("jbz9I9vkqkk")->hle_stub_name == "ps4::runtime::orbis::scec_vsprintf");
        assert(resolver.resolve_nid("kALvdgEv5ME")->hle_stub_name == "ps4::runtime::orbis::scec_locksyslock");
        assert(resolver.resolve_nid("9nf8joUTSaQ")->hle_stub_name == "ps4::runtime::orbis::scec_unlocksyslock");
        assert(resolver.resolve_nid("iPBqs+YUUFw")->symbol_name == "_Atomic_fetch_add_4");
        assert(resolver.resolve_nid("2HnmKiLmV6s")->symbol_name == "_Atomic_fetch_sub_4");
        assert(resolver.resolve_nid("6sJWiWSRuqk")->hle_stub_name == "ps4::runtime::orbis::scec_strncpy");
        assert(resolver.resolve_nid("5jNubw4vlAA")->hle_stub_name == "ps4::runtime::orbis::scec_strnlen");
        assert(resolver.resolve_nid("ob5xAW4ln-0")->hle_stub_name == "ps4::runtime::orbis::scec_strchr");
        assert(resolver.resolve_nid("9yDWMxEFdJU")->hle_stub_name == "ps4::runtime::orbis::scec_strrchr");
        assert(resolver.resolve_nid("8u8lPzUEq+U")->hle_stub_name == "ps4::runtime::orbis::scec_memchr");
        assert(resolver.resolve_nid("viiwFMaNamA")->hle_stub_name == "ps4::runtime::orbis::scec_strstr");
        assert(resolver.resolve_nid("5TjaJwkLWxE")->hle_stub_name == "ps4::runtime::orbis::scec_bcmp");
        assert(resolver.resolve_nid("mXlxhmLNMPg")->hle_stub_name == "ps4::runtime::orbis::scec_strtol");
        assert(resolver.resolve_nid("AEJdIVZTEmo")->hle_stub_name == "ps4::runtime::orbis::scec_qsort");
        assert(resolver.resolve_nid("GfxAp9Xyiqs")->hle_stub_name == "ps4::runtime::orbis::scec_isnan");
        assert(resolver.resolve_nid("lA94ZgT+vMM")->hle_stub_name == "ps4::runtime::orbis::scec_isnanf");
        assert(resolver.resolve_nid("V02oFv+-JzA")->hle_stub_name == "ps4::runtime::orbis::scec_isinf");
        assert(resolver.resolve_nid("rDMyAf1Jhug")->hle_stub_name == "ps4::runtime::orbis::scec_isinff");
        assert(resolver.resolve_nid("G7yOZJObV+4")->hle_stub_name == "ps4::runtime::orbis::scec_qsort_s");
        assert(resolver.resolve_nid("+P6FRGH4LfA")->hle_stub_name == "ps4::runtime::orbis::scec_memmove");
        assert(resolver.resolve_nid("AV6ipCNa4Rw")->hle_stub_name == "ps4::runtime::orbis::scec_strcasecmp");
        assert(resolver.resolve_nid("pXvbDfchu6k")->hle_stub_name == "ps4::runtime::orbis::scec_strncasecmp");
        assert(resolver.resolve_nid("h8GwqPFbu6I")->hle_stub_name == "ps4::runtime::orbis::scec_memset_s");
        assert(resolver.resolve_nid("MEmOxq+imm4")->hle_stub_name == "ps4::runtime::orbis::scec_memccpy");
        assert(resolver.resolve_nid("Q2V+iqvjgC0")->hle_stub_name == "ps4::runtime::orbis::scec_vsnprintf");
        assert(resolver.resolve_nid("cjZEuzHkgng")->hle_stub_name == "ps4::runtime::orbis::scec_atomic_load4");
        assert(resolver.resolve_nid("HMRMLOwOFIQ")->hle_stub_name == "ps4::runtime::orbis::scec_atomic_store4");
        assert(resolver.resolve_nid("-EgDt569OVo")->hle_stub_name == "ps4::runtime::orbis::scec_atomic_exchange4");
        assert(resolver.resolve_nid("g7zzzLDYGw0")->hle_stub_name == "ps4::runtime::orbis::scec_strdup");
        assert(resolver.resolve_nid("xeYO4u7uyJ0")->hle_stub_name == "ps4::runtime::orbis::scec_fopen");
        assert(resolver.resolve_nid("lbB+UlZqVG0")->hle_stub_name == "ps4::runtime::orbis::scec_fread");
        assert(resolver.resolve_nid("rQFVBXp-Cxg")->hle_stub_name == "ps4::runtime::orbis::scec_fseek");
        assert(resolver.resolve_nid("Qazy8LmXTvw")->hle_stub_name == "ps4::runtime::orbis::scec_ftell");
        assert(resolver.resolve_nid("uodLYyUip20")->hle_stub_name == "ps4::runtime::orbis::scec_fclose");
        assert(resolver.resolve_nid("MpxhMh8QFro")->hle_stub_name == "ps4::runtime::orbis::scec_fwrite");
        assert(resolver.resolve_nid("MUjC4lbHrK4")->hle_stub_name == "ps4::runtime::orbis::scec_fflush");
        assert(resolver.resolve_nid("1Pk0qZQGeWo")->hle_stub_name == "ps4::runtime::orbis::scec_sscanf");
        assert(resolver.resolve_nid("AEuF3F2f8TA")->hle_stub_name == "ps4::runtime::orbis::scec_fgetc");
        assert(resolver.resolve_nid("aZK8lNei-Qw")->hle_stub_name == "ps4::runtime::orbis::scec_fputc");
        assert(resolver.resolve_nid("pDBDcY6uLSA")->hle_stub_name == "ps4::runtime::orbis::scec_vfprintf");
        assert(resolver.resolve_nid("5ZkEP3Rq7As")->hle_stub_name == "ps4::runtime::orbis::scec_cbrt");
        assert(resolver.resolve_nid("GlelR9EEeck")->hle_stub_name == "ps4::runtime::orbis::scec_cbrtf");
        assert(resolver.resolve_nid("0WMHDb5Dt94")->hle_stub_name == "ps4::runtime::orbis::scec_modf");
        assert(resolver.resolve_nid("xEszJVGpybs")->hle_stub_name == "ps4::runtime::orbis::scec_sprintf_s");
        assert(resolver.resolve_nid("wLlFkwG9UcQ")->hle_stub_name == "ps4::runtime::orbis::scec_time");
        assert(resolver.resolve_nid("1mecP7RgI2A")->hle_stub_name == "ps4::runtime::orbis::scec_gmtime");
        assert(resolver.resolve_nid("bZx+FFSlkUM")->hle_stub_name == "ps4::runtime::orbis::scec_free");
        assert(resolver.resolve_nid("zr094EQ39Ww")->hle_stub_name == "ps4::runtime::orbis::scec_pure_virtual");
        assert(resolver.resolve_nid("qKQiNX91IGo")->hle_stub_name == "ps4::runtime::orbis::scec_rethrow_primary_exception");
        assert(resolver.resolve_nid("qYhnoevd9bI")->hle_stub_name == "ps4::runtime::orbis::scec_terminate");
        assert(resolver.resolve_nid("eT2UsmTewbU")->hle_stub_name == "ps4::runtime::orbis::scec_bad_alloc");
        assert(resolver.resolve_nid("tQIo+GIPklo")->hle_stub_name == "ps4::runtime::orbis::scec_length_error");
        assert(resolver.resolve_nid("PsrRUg671K0")->hle_stub_name == "ps4::runtime::orbis::scec_increment_exception_refcount");
        assert(resolver.resolve_nid("MQFPAqQPt1s")->hle_stub_name == "ps4::runtime::orbis::scec_decrement_exception_refcount");
        assert(resolver.resolve_nid("ozMAr28BwSY")->hle_stub_name == "ps4::runtime::orbis::scec_out_of_range");
        assert(resolver.resolve_nid("zlfEH8FmyUA")->hle_stub_name == "ps4::runtime::orbis::scec_stoul");
        assert(resolver.resolve_nid("L1SBTkC+Cvw")->hle_stub_name == "ps4::runtime::orbis::scec_abort");
        assert(resolver.resolve_nid("MELi-cKqWq0")->hle_stub_name == "ps4::runtime::orbis::scec_bad_function_call");
        assert(resolver.resolve_nid("DiGVep5yB5w")->hle_stub_name == "ps4::runtime::orbis::scec_execute_once");
        assert(resolver.resolve_nid("2vDqwBlpF-o")->hle_stub_name == "ps4::runtime::orbis::scec_strtod");
        assert(resolver.resolve_nid("WkkeywLJcgU")->hle_stub_name == "ps4::runtime::orbis::scec_wcslen");
        assert(resolver.resolve_nid("pNtJdE3x49E")->hle_stub_name == "ps4::runtime::orbis::scec_wcscmp");
        assert(resolver.resolve_nid("-kU6bB4M-+k")->hle_stub_name == "ps4::runtime::orbis::scec_strspn");
        assert(resolver.resolve_nid("oVkZ8W8-Q8A")->hle_stub_name == "ps4::runtime::orbis::scec_strtok");
        assert(resolver.resolve_nid("sUP1hBaouOw")->hle_stub_name == "ps4::runtime::orbis::scec_getpctype");
        assert(resolver.resolve_nid("1uJgoVq3bQU")->hle_stub_name == "ps4::runtime::orbis::scec_getptolower");
        assert(resolver.resolve_nid("rcQCUr0EaRU")->hle_stub_name == "ps4::runtime::orbis::scec_getptoupper");
        assert(resolver.resolve_nid("s+LfDF7LKxM")->hle_stub_name == "ps4::runtime::orbis::scec_atomic_compare_exchange4");
        assert(resolver.resolve_nid("0AgCOypbQ90")->hle_stub_name == "ps4::runtime::orbis::scec_atomic_compare_exchange4");
        assert(resolver.resolve_nid("lku-VgKK0RE")->hle_stub_name == "ps4::runtime::orbis::scec_atomic_compare_exchange4");
        assert(resolver.resolve_nid("Q1BL70XVV0o")->hle_stub_name == "ps4::runtime::orbis::scec_uncaught_exception");
        assert(resolver.resolve_nid("DuW5ZqZv-70")->hle_stub_name == "ps4::runtime::orbis::scec_exception_raise");
        assert(resolver.resolve_nid("388LcMWHRCA")->hle_stub_name == "ps4::runtime::orbis::scec_fabs");
        assert(resolver.resolve_nid("fmT2cjPoWBs")->hle_stub_name == "ps4::runtime::orbis::scec_fabsf");
        assert(resolver.resolve_nid("mpcTgMzhUY8")->hle_stub_name == "ps4::runtime::orbis::scec_floor");
        assert(resolver.resolve_nid("mKhVDmYciWA")->hle_stub_name == "ps4::runtime::orbis::scec_floorf");
        assert(resolver.resolve_nid("gacfOmO8hNs")->hle_stub_name == "ps4::runtime::orbis::scec_ceil");
        assert(resolver.resolve_nid("GAUuLKGhsCw")->hle_stub_name == "ps4::runtime::orbis::scec_ceilf");
        assert(resolver.resolve_nid("3+UPM-9E6xY")->hle_stub_name == "ps4::runtime::orbis::scec_modff");

        ps4::loader::LoadedSymbol imported;
        imported.name = "XKRegsFpEpk#j#j";
        imported.is_imported = true;
        imported.parse_import_context();
        assert(imported.has_import_context);
        assert(imported.import_library_index == 35 && imported.import_module_index == 35);
        ps4::loader::LoadedSymbol invalid_context;
        invalid_context.name = "ordinary_symbol";
        invalid_context.is_imported = true;
        invalid_context.parse_import_context();
        assert(!invalid_context.has_import_context);

        ps4::loader::Ps4Binary syn;
        syn.entry_point = 0x1000;
        ps4::loader::LoadedSegment seg;
        seg.vaddr = 0x1000;
        seg.memsz = 0x100;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.data.assign(0x100, 0xC3); // ret em cada endereço
        syn.segments.push_back(std::move(seg));

        ps4::loader::RelocationEntry rel;
        rel.offset = 0x2000;
        rel.type = ps4::loader::R_X86_64_RELATIVE;
        rel.addend = 0x1040;
        syn.relocations.push_back(rel);

        const auto fns = ps4::lifter::X86Lifter::lift_program(syn);
        assert(fns.size() == 2);

        auto explicit_seed = syn;
        explicit_seed.relocations.clear();
        explicit_seed.additional_entry_points.push_back(0x1040);
        const auto seeded_fns = ps4::lifter::X86Lifter::lift_program(explicit_seed);
        assert(std::any_of(seeded_fns.begin(), seeded_fns.end(), [](const auto& fn) {
            return fn.start_addr == 0x1040;
        }));
    }

    {
        ps4::loader::Ps4Binary consumer, module;
        ps4::loader::LoadedSymbol imp;
        imp.name = "abc#A#B";
        imp.is_imported = true;
        imp.parse_import_context();
        consumer.symbols.push_back(imp);
        ps4::loader::LoadedSymbol exp;
        exp.name = "abc#A#A";
        exp.address = 0x1234;
        module.symbols.push_back(exp);
        auto matches = ps4::loader::find_module_export_candidates(consumer, module);
        assert(matches.size() == 1 && matches[0].export_address == 0x1234 && !matches[0].ambiguous);
        exp.address = 0x5678;
        module.symbols.push_back(exp);
        matches = ps4::loader::find_module_export_candidates(consumer, module);
        assert(matches.size() == 1 && matches[0].ambiguous);
    }

    {
        using namespace ps4::loader;
        Ps4Binary app, module;
        LoadedSegment app_seg, mod_seg;
        app_seg.vaddr = 0x1000; app_seg.memsz = 0x1000; app_seg.flags = PF_R | PF_X;
        mod_seg.vaddr = 0; mod_seg.memsz = 0x1000; mod_seg.flags = PF_R | PF_X;
        app.segments.push_back(app_seg); module.segments.push_back(mod_seg);
        module.init_function = 0x200;
        app.dynamic_info.import_module_names[1] = "Example";
        LoadedSymbol imp, exp;
        imp.name = "abc#A#B"; imp.is_imported = true; imp.parse_import_context();
        app.symbols.push_back(imp);
        exp.name = "abc#A#A"; exp.address = 0x100; module.symbols.push_back(exp);
        module.source_path = "example.prx";
        RelocationEntry slot, relative;
        slot.offset = 0x1800; slot.type = R_X86_64_JUMP_SLOT; slot.symbol_name = imp.name;
        app.relocations.push_back(slot);
        relative.offset = 0x800; relative.type = R_X86_64_RELATIVE; relative.addend = 0x100;
        module.relocations.push_back(relative);
        assert(link_static_module(app, module) == 1);
        assert(app.segments[1].vaddr == 0x8000);
        assert(app.relocations[0].type == R_X86_64_RELATIVE && app.relocations[0].addend == 0x8100);
        assert(app.relocations[1].offset == 0x8800 && app.relocations[1].addend == 0x8100);
        assert(app.additional_entry_points.size() == 1 && app.additional_entry_points[0] == 0x8100);
        assert(app.startup_functions.size() == 2);
        assert(app.startup_functions[0] == 0x8200 && app.startup_functions[1] == 0x8000);
    }

    // Explicit module linking resolves a unique NID when a PS5 ELF omits library names.
    {
        using namespace ps4::loader;
        Ps4Binary app, module;
        LoadedSegment app_seg, mod_seg;
        app_seg.vaddr = 0x1000; app_seg.memsz = 0x1000; app_seg.flags = PF_R | PF_X;
        mod_seg.vaddr = 0; mod_seg.memsz = 0x1000; mod_seg.flags = PF_R | PF_X;
        app.segments.push_back(app_seg); module.segments.push_back(mod_seg);
        LoadedSymbol imp, exp;
        imp.name = "cJ2Y4E-t258#A#B"; imp.is_imported = true; imp.parse_import_context();
        app.symbols.push_back(imp);
        exp.name = "cJ2Y4E-t258#A#A"; exp.address = 0x200; module.symbols.push_back(exp);
        module.source_path = "Il2cppUserAssemblies.prx";
        RelocationEntry slot;
        slot.offset = 0x1800; slot.type = R_X86_64_JUMP_SLOT; slot.symbol_name = imp.name;
        app.relocations.push_back(slot);
        assert(link_static_module(app, module) == 1);
        assert(app.relocations[0].type == R_X86_64_RELATIVE);
        assert(app.relocations[0].addend == 0x8200);
    }

    // Static libc linking must preserve exports that have an explicit HLE implementation.
    {
        using namespace ps4::loader;
        Ps4Binary app, module;
        LoadedSegment app_seg, mod_seg;
        app_seg.vaddr = 0x1000; app_seg.memsz = 0x1000; app_seg.flags = PF_R | PF_X;
        mod_seg.vaddr = 0; mod_seg.memsz = 0x1000; mod_seg.flags = PF_R | PF_X;
        app.segments.push_back(app_seg); module.segments.push_back(mod_seg);
        app.dynamic_info.import_module_names[1] = "libc";
        LoadedSymbol imp, exp;
        imp.name = "gQX+4GDQjpM#C#A"; imp.is_imported = true;
        imp.has_import_context = true; imp.import_module_index = 1;
        app.symbols.push_back(imp);
        exp.name = imp.name; exp.address = 0x200; module.symbols.push_back(exp);
        module.source_path = "libc.prx";
        RelocationEntry slot;
        slot.offset = 0x1800; slot.type = R_X86_64_JUMP_SLOT; slot.symbol_name = imp.name;
        app.relocations.push_back(slot);
        const NidResolver resolver;
        const auto hle = resolver.resolve_symbol(imp.name, SdkProfile::OrbisPS4);
        assert(hle && hle->hle_stub_name == "ps4::runtime::orbis::scec_malloc");
        assert(link_static_module(app, module, &resolver) == 0);
        assert(app.relocations[0].type == R_X86_64_JUMP_SLOT);
        assert(app.hle_overrides.at(0x8200) == "ps4::runtime::orbis::scec_malloc");
    }

    // Direct calls to a statically linked HLE export use the same handler as the import slot.
    {
        using namespace ps4::loader;
        Ps4Binary app, module;
        app.entry_point = 0x1000;
        LoadedSegment app_seg, mod_seg;
        app_seg.vaddr = 0x1000; app_seg.memsz = 0x1000;
        app_seg.flags = PF_R | PF_X; app_seg.data.assign(0x1000, 0xC3);
        const int32_t call_disp = 0x8200 - 0x1005;
        app_seg.data[0] = 0xE8;
        std::memcpy(app_seg.data.data() + 1, &call_disp, sizeof(call_disp));
        mod_seg.vaddr = 0; mod_seg.memsz = 0x1000;
        mod_seg.flags = PF_R | PF_X; mod_seg.data.assign(0x1000, 0xC3);
        app.segments.push_back(std::move(app_seg)); module.segments.push_back(std::move(mod_seg));
        LoadedSymbol imp, exp;
        imp.name = "gQX+4GDQjpM#C#A"; imp.is_imported = true;
        imp.has_import_context = true; imp.import_module_index = 1;
        app.symbols.push_back(imp);
        exp.name = imp.name; exp.address = 0x200; module.symbols.push_back(exp);
        module.source_path = "libc.prx";
        RelocationEntry slot;
        slot.offset = 0x1800; slot.type = R_X86_64_JUMP_SLOT; slot.symbol_name = imp.name;
        app.relocations.push_back(slot);
        const NidResolver resolver;
        assert(link_static_module(app, module, &resolver) == 0);
        const auto functions = ps4::lifter::X86Lifter::lift_program(app);
        const auto out = (std::filesystem::current_path() / "ps4_static_libc_hle_test").string();
        ps4::emitter::CppEmitter::emit_project(app, functions, resolver, out);
        std::ifstream generated(std::filesystem::path(out) / "recompiled_main.cpp");
        std::ostringstream source;
        source << generated.rdbuf();
        generated.close();
        std::filesystem::remove_all(out);
        assert(source.str().find("ps4::runtime::orbis::scec_malloc(ctx, mem);") != std::string::npos);
    }

    // Meta 352: prioritize an observed indirect target before the generic seed cap.
    {
        constexpr size_t seed_count = 20480;
        constexpr uint64_t base = 0x00400000;
        ps4::loader::Ps4Binary many_functions;
        many_functions.entry_point = base;
        ps4::loader::LoadedSegment segment;
        segment.type = ps4::loader::PT_LOAD;
        segment.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        segment.vaddr = base;
        segment.memsz = seed_count + 1;
        segment.data.assign(seed_count + 1, 0xC3); // one-byte ret per seed
        many_functions.segments.push_back(std::move(segment));
        for (size_t i = 1; i <= seed_count; ++i) {
            ps4::loader::LoadedSymbol symbol;
            symbol.address = base + i;
            many_functions.symbols.push_back(std::move(symbol));
        }
        many_functions.additional_entry_points.push_back(base + seed_count);
        const auto lifted = ps4::lifter::X86Lifter::lift_program(many_functions);
        assert(lifted.size() == seed_count);
        assert(std::any_of(lifted.begin(), lifted.end(), [=](const auto& fn) {
            return fn.start_addr == base + seed_count;
        }));
    }

    {
        ps4::loader::Ps4Binary bin;
        bin.entry_point = 0x1000;
        ps4::loader::LoadedSegment seg;
        seg.vaddr = 0x1000; seg.memsz = 0x100;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.data.assign(0x100, 0xC3);
        // lea rsi,[rip+0x79]; nop; call 0x1020; ret
        const uint8_t code[] = {0x48,0x8D,0x35,0x79,0,0,0,0x90,0xE8,0x13,0,0,0,0xC3};
        std::memcpy(seg.data.data(), code, sizeof(code));
        const uint8_t thunk[] = {0xFF,0x25,0x62,0,0,0}; // slot at 0x1088
        std::memcpy(seg.data.data() + 0x20, thunk, sizeof(thunk));
        bin.segments.push_back(std::move(seg));
        ps4::loader::RelocationEntry once;
        once.offset = 0x1088; once.type = ps4::loader::R_X86_64_JUMP_SLOT;
        once.symbol_name = "DiGVep5yB5w#A#B";
        bin.relocations.push_back(once);
        const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
        bool callback_found = false;
        bool lifted_thunk_found = false;
        for (const auto& fn : functions) if (fn.start_addr == 0x1080) callback_found = true;
        for (const auto& fn : functions) if (fn.start_addr == 0x1020) lifted_thunk_found = true;
        assert(callback_found);
        assert(lifted_thunk_found);
        const auto lifted_plt_out =
            (std::filesystem::current_path() / "ps4_lifted_plt_hle_test").string();
        const ps4::loader::NidResolver resolver;
        ps4::emitter::CppEmitter::emit_project(bin, functions, resolver, lifted_plt_out);
        std::ifstream lifted_plt_file(std::filesystem::path(lifted_plt_out) / "recompiled_main.cpp");
        std::ostringstream lifted_plt_text;
        lifted_plt_text << lifted_plt_file.rdbuf();
        lifted_plt_file.close();
        std::filesystem::remove_all(lifted_plt_out);
        assert(lifted_plt_text.str().find("ps4::runtime::orbis::scec_execute_once(ctx, mem);") != std::string::npos);
    }

    {
        const uint8_t code[] = {
            0xC4,0xE2,0x7D,0x22,0x05,0,0,0,0, // vpmovsxbq ymm0, [rip]
            0xC4,0xE2,0x7D,0x59,0x35,0,0,0,0, // vpbroadcastq ymm6, [rip]
            0xC5,0xFD,0xFB,0xD1,             // vpsubq ymm2, ymm0, ymm1
            0xC5,0xFD,0xD4,0xDE,             // vpaddq ymm3, ymm0, ymm6
            0xC5,0xF5,0x76,0xC9,             // vpcmpeqd ymm1, ymm1, ymm1
            0x24,0xC0,0x34,0x01,0x3C,0x40,0xC3 // and/xor/cmp al, ret
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("avx2_init", code, sizeof(code), 0x400000);
        assert(fn.insns.size() == 9);
        for (size_t i = 0; i < 5; ++i) assert(fn.insns[i].kind == ps4::lifter::OpKind::VexInt256);
        assert(fn.insns[0].target_addr == 0x400009 && fn.insns[1].target_addr == 0x400012);
        assert(fn.insns[5].kind == ps4::lifter::OpKind::AndByteRegImm);
        assert(fn.insns[6].kind == ps4::lifter::OpKind::XorByteRegImm);
        assert(fn.insns[7].kind == ps4::lifter::OpKind::CmpRegImm8);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("static_cast<int8_t>(bytes[i])") != std::string::npos);
        assert(cpp.find("result[i]=lhs[i]-rhs[i]") != std::string::npos);
    }

    // Direct calls must be discovered before speculative relocation seeds fill the budget.
    {
        ps4::loader::Ps4Binary bin;
        bin.entry_point = 0x400000;
        ps4::loader::LoadedSegment seg;
        seg.vaddr = bin.entry_point;
        seg.memsz = 0x7000;
        seg.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        seg.data.assign(seg.memsz, 0xC3);
        seg.data[0] = 0xE8;
        const int32_t displacement = 0x6000 - 5;
        std::memcpy(seg.data.data() + 1, &displacement, sizeof(displacement));
        bin.segments.push_back(std::move(seg));
        for (int i = 0; i < 20480; ++i) {
            ps4::loader::RelocationEntry r;
            r.type = ps4::loader::R_X86_64_RELATIVE;
            r.addend = 0x400100 + i;
            bin.relocations.push_back(r);
        }
        const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
        bool found = false;
        for (const auto& fn : functions) if (fn.start_addr == 0x406000) found = true;
        assert(found);
    }

    // 57. Teste da Meta 87: prefixos VEX 2-byte/3-byte (AVX/AVX2 0xC4/0xC5)
    {
        const uint8_t m87_code[] = {
            0xC5, 0xF8, 0x57, 0xC0,       // vxorps xmm0, xmm0, xmm0
            0xC5, 0xF2, 0x58, 0xC2,       // vaddss xmm0, xmm1, xmm2
            0xC4, 0xE1, 0x73, 0x59, 0x4F, 0x08, // vmulsd xmm1, xmm1, qword ptr [rdi + 8]
            0xC5, 0xF8, 0x77,             // vzeroupper
            0xC3                          // ret
        };
        const auto m87_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vex_avx", m87_code, sizeof(m87_code), 0x00400000);
        assert(m87_fn.insns.size() == 5);
        assert(m87_fn.insns[0].kind == ps4::lifter::OpKind::XorpsRegReg);
        assert(m87_fn.insns[1].kind == ps4::lifter::OpKind::VexScalarFloat3Op && !m87_fn.insns[1].is_64bit &&
               m87_fn.insns[1].dst_reg == 0 && m87_fn.insns[1].index_reg == 1 && m87_fn.insns[1].src_reg == 2);
        assert(m87_fn.insns[2].kind == ps4::lifter::OpKind::VexScalarFloat3OpMem && m87_fn.insns[2].is_64bit &&
               m87_fn.insns[2].mem_disp == 8);
        assert(m87_fn.insns[3].kind == ps4::lifter::OpKind::VexZeroUpper);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m87_fn, {});
        assert(emitted.find("const float lhs = ctx.xmm[1].f32[0];") != std::string::npos);
        assert(emitted.find("const float rhs = ctx.xmm[2].f32[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[0].f32[0] = lhs + rhs;") != std::string::npos);
        assert(emitted.find("const double lhs = ctx.xmm[1].f64[0];") != std::string::npos);
        assert(emitted.find("ctx.xmm[1].f64[0] = lhs * rhs;") != std::string::npos);
        assert(emitted.find("// vzeroupper") != std::string::npos);
    }

    // Meta 448: VROUNDSS e seu imediato fazem parte de uma única instrução VEX.
    {
        const uint8_t reg_code[] = {0xC4, 0xE3, 0x79, 0x0A, 0xC9, 0x01, 0xC3};
        const auto reg_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vroundss_reg", reg_code, sizeof(reg_code), 0x223B1B);
        assert(reg_fn.insns.size() == 2);
        assert(reg_fn.insns[0].kind == ps4::lifter::OpKind::VexRoundScalarSsReg);
        assert(reg_fn.insns[0].length == 6 && reg_fn.insns[0].dst_reg == 1 &&
               reg_fn.insns[0].index_reg == 0 && reg_fn.insns[0].src_reg == 1 &&
               reg_fn.insns[0].imm == 1);
        const auto reg_emitted = ps4::emitter::CppEmitter::emit_function_cpp(reg_fn, {});
        assert(reg_emitted.find("case 1: rounded = std::floor(src2);") != std::string::npos);
        assert(reg_emitted.find("ctx.xmm[1] = src1; ctx.xmm[1].f32[0] = rounded") != std::string::npos);

        const uint8_t mem_code[] = {0xC4, 0xE3, 0x79, 0x0A, 0x4F, 0x08, 0x02, 0xC3};
        const auto mem_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vroundss_mem", mem_code, sizeof(mem_code), 0x3000);
        assert(mem_fn.insns.size() == 2);
        assert(mem_fn.insns[0].kind == ps4::lifter::OpKind::VexRoundScalarSsMem);
        assert(mem_fn.insns[0].length == 7 && mem_fn.insns[0].dst_reg == 1 &&
               mem_fn.insns[0].index_reg == 0 && mem_fn.insns[0].src_reg == 7 &&
               mem_fn.insns[0].mem_disp == 8 && mem_fn.insns[0].imm == 2);
        const auto mem_emitted = ps4::emitter::CppEmitter::emit_function_cpp(mem_fn, {});
        assert(mem_emitted.find("mem.read_bytes(ctx.regs[7] + static_cast<int64_t>(8LL), &src2, 4)") != std::string::npos);
        assert(mem_emitted.find("case 2: rounded = std::ceil(src2);") != std::string::npos);
    }

    // Meta 461: VROUNDSD consome o imediato e preserva o operando VEX vvvv.
    {
        const uint8_t reg_code[] = {0xC4, 0xE3, 0x79, 0x0B, 0xC0, 0x01, 0xC3};
        const auto reg_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vroundsd_reg", reg_code, sizeof(reg_code), 0x245FD0);
        assert(reg_fn.insns.size() == 2);
        assert(reg_fn.insns[0].kind == ps4::lifter::OpKind::VexRoundScalarSdReg);
        assert(reg_fn.insns[0].length == 6 && reg_fn.insns[0].dst_reg == 0 &&
               reg_fn.insns[0].index_reg == 0 && reg_fn.insns[0].src_reg == 0 &&
               reg_fn.insns[0].imm == 1 && reg_fn.insns[0].is_64bit);
        const auto reg_emitted = ps4::emitter::CppEmitter::emit_function_cpp(reg_fn, {});
        assert(reg_emitted.find("double src2 = 0.0") != std::string::npos);
        assert(reg_emitted.find("case 1: rounded = std::floor(src2);") != std::string::npos);
        assert(reg_emitted.find("ctx.xmm[0] = src1; ctx.xmm[0].f64[0] = rounded") != std::string::npos);

        const uint8_t mem_code[] = {0xC4, 0xE3, 0x79, 0x0B, 0x53, 0x08, 0x04, 0xC3};
        const auto mem_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vroundsd_mem", mem_code, sizeof(mem_code), 0x3000);
        assert(mem_fn.insns.size() == 2);
        assert(mem_fn.insns[0].kind == ps4::lifter::OpKind::VexRoundScalarSdMem);
        assert(mem_fn.insns[0].length == 7 && mem_fn.insns[0].dst_reg == 2 &&
               mem_fn.insns[0].index_reg == 0 && mem_fn.insns[0].src_reg == 3 &&
               mem_fn.insns[0].mem_disp == 8 && mem_fn.insns[0].imm == 4 &&
               mem_fn.insns[0].is_64bit);
        const auto mem_emitted = ps4::emitter::CppEmitter::emit_function_cpp(mem_fn, {});
        assert(mem_emitted.find("mem.read_bytes(ctx.regs[3] + static_cast<int64_t>(8LL), &src2, 8)") != std::string::npos);
        assert(mem_emitted.find("(4u != 0) ? ((ctx.mxcsr >> 13) & 3u)") != std::string::npos);
        assert(mem_emitted.find("ctx.xmm[2] = src1; ctx.xmm[2].f64[0] = rounded") != std::string::npos);
        assert(mem_emitted.find("ctx.ymm_hi[2] = {}") != std::string::npos);
    }

    // Meta 462: opcode 0x82 e o fallthrough para a próxima instrução.
    {
        const uint8_t code[] = {
            0x82, 0x01, 0x00,       // add byte ptr [rcx], 0
            0x00, 0x48, 0xB9,       // add byte ptr [rax - 0x47], cl
            0x82, 0xC0, 0xFF,       // add al, -1
            0xC3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_group1_82", code, sizeof(code), 0x21EA42);
        assert(fn.insns.size() == 4);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AluMemImm8);
        assert(fn.insns[0].length == 3 && fn.insns[0].scale == 0 &&
               fn.insns[0].dst_reg == 1 && fn.insns[0].imm == 0);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::AddByteMemReg);
        assert(fn.insns[1].address == 0x21EA45 && fn.insns[1].length == 3);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::AluByteRegImm);
        assert(fn.insns[2].length == 3 && fn.insns[2].scale == 0 &&
               fn.insns[2].dst_reg == 0 && fn.insns[2].imm == -1);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("ctx.regs[1] + static_cast<int64_t>(0LL)") != std::string::npos);
        assert(emitted.find("// 0x21EA45: add") != std::string::npos);
        assert(emitted.find("const uint8_t rhs = 255;") != std::string::npos);
    }

    // Meta 454: captura a tabela completa antes do dispatch virtual medido em Limbo.
    {
        const uint8_t code[] = {0xFF, 0xE1}; // jmp rcx
        const auto fn = ps4::lifter::X86Lifter::lift_function(
            "test_limbo_vtable_dispatch", code, sizeof(code), 0x37992);
        assert(fn.insns.size() == 1 && fn.insns[0].kind == ps4::lifter::OpKind::JmpReg);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("log_vtable_slots(mem, mem.read64(ctx.regs[7]), 192, ctx.regs[1])") != std::string::npos);
    }

    // 58. Teste da Meta 88: extensão VEX (vucomiss/vcvtsi2ss/vsqrtss e [rip+disp32])
    {
        const uint8_t m88_code[] = {
            0xC5, 0xF8, 0x2E, 0xC1,             // vucomiss xmm0, xmm1
            0xC5, 0xFA, 0x2A, 0xC7,             // vcvtsi2ss xmm0, xmm0, edi
            0xC5, 0xFB, 0x51, 0xC9,             // vsqrtsd xmm1, xmm0, xmm1
            0xC5, 0xFA, 0x10, 0x05, 0x10, 0x00, 0x00, 0x00, // vmovss xmm0, [rip + 0x10]
            0xC5, 0xF3, 0x59, 0x0D, 0x20, 0x00, 0x00, 0x00, // vmulsd xmm1, xmm1, [rip + 0x20]
            0xC3                                // ret
        };
        const auto m88_fn = ps4::lifter::X86Lifter::lift_function(
            "test_vex_ext", m88_code, sizeof(m88_code), 0x00400000);
        assert(m88_fn.insns.size() == 6);
        assert(m88_fn.insns[0].kind == ps4::lifter::OpKind::UcomissXmmXmm);
        assert(m88_fn.insns[1].kind == ps4::lifter::OpKind::Cvtsi2ssXmmReg);
        assert(m88_fn.insns[2].kind == ps4::lifter::OpKind::SqrtsdXmmXmm);
        assert(m88_fn.insns[3].kind == ps4::lifter::OpKind::VexRipRelLoad && m88_fn.insns[3].scale == 4);
        assert(m88_fn.insns[4].kind == ps4::lifter::OpKind::VexRipRelFloatOp && m88_fn.insns[4].is_64bit);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m88_fn, {});
        assert(emitted.find("mem.read_bytes(0x400024ULL, &ctx.xmm[0], 4);") != std::string::npos);
        assert(emitted.find("mem.read_bytes(0x40003cULL, &rhs, 8);") != std::string::npos);
    }

    // 59. Teste da Meta 89: endereçamento SIB completo [base + index*scale + disp] em ALU/CMP/VEX
    {
        const uint8_t m89_code[] = {
            0x48, 0x03, 0x44, 0xB7, 0x08,       // add rax, [rdi + rsi*4 + 8]
            0x83, 0x7C, 0xCB, 0x00, 0x00,       // cmp dword ptr [rbx + rcx*8 + 0], 0
            0xC5, 0xFA, 0x10, 0x44, 0x90, 0x10, // vmovss xmm0, dword ptr [rax + rdx*4 + 16]
            0xC3                                // ret
        };
        const auto m89_fn = ps4::lifter::X86Lifter::lift_function(
            "test_sib_full", m89_code, sizeof(m89_code), 0x00400000);
        assert(m89_fn.insns.size() == 4);
        assert(m89_fn.insns[0].kind == ps4::lifter::OpKind::AddRegMem &&
               m89_fn.insns[0].src_reg == 7 && m89_fn.insns[0].mem_index == 6 && m89_fn.insns[0].mem_scale == 4);
        assert(m89_fn.insns[1].kind == ps4::lifter::OpKind::CmpMemImm &&
               m89_fn.insns[1].dst_reg == 3 && m89_fn.insns[1].mem_index == 1 && m89_fn.insns[1].mem_scale == 8);
        assert(m89_fn.insns[2].kind == ps4::lifter::OpKind::MovssXmmMem &&
               m89_fn.insns[2].src_reg == 0 && m89_fn.insns[2].mem_index == 2 && m89_fn.insns[2].mem_scale == 4);

        const std::string emitted = ps4::emitter::CppEmitter::emit_function_cpp(m89_fn, {});
        assert(emitted.find("ctx.regs[7] + ctx.regs[6] * 4ULL + static_cast<int64_t>(8LL)") != std::string::npos);
        assert(emitted.find("ctx.regs[3] + ctx.regs[1] * 8ULL + static_cast<int64_t>(0LL)") != std::string::npos);
        assert(emitted.find("ctx.regs[0] + ctx.regs[2] * 4ULL + static_cast<int64_t>(16LL)") != std::string::npos);
    }

    {
        const uint8_t code[] = {
            0xf0, 0x48, 0x81, 0x05, 0x10, 0, 0, 0, 0x88, 0x19, 0, 0,
            0x83, 0x2d, 0xf0, 0xff, 0xff, 0xff, 0x01, 0xc3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("rip_alu", code, sizeof(code), 0x400000);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AluRipImm && fn.insns[0].locked);
        assert(fn.insns[0].length == 12 && fn.insns[0].target_addr == 0x40001c && fn.insns[0].imm == 0x1988);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::AluRipImm && fn.insns[1].scale == 5);
        assert(!fn.insns[1].locked && fn.insns[1].target_addr == 0x400003);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.atomic_alu(0x40001CULL") != std::string::npos);
    }
    {
        const uint8_t code[] = {0xf0, 0x0f, 0xb1, 0x15, 0x10, 0, 0, 0, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("rip_cmpxchg", code, sizeof(code), 0x400000);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::CmpxchgRipReg && fn.insns[0].locked);
        assert(fn.insns[0].target_addr == 0x400018 && fn.insns[0].src_reg == 2);
        const auto emitted = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(emitted.find("mem.atomic_compare_exchange(0x400018ULL") != std::string::npos);
    }

    {
        const uint8_t code[] = {0xa8, 0x01, 0x75, 0x00, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_al", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::TestRegImm8);
        assert(fn.insns[0].length == 2 && fn.insns[0].dst_reg == 0 && fn.insns[0].imm == 1);
    }
    {
        const uint8_t code[] = {0xa9, 0x00, 0x00, 0x02, 0x00, 0x75, 0x00, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_eax_imm32", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::TestRegImm);
        assert(fn.insns[0].length == 5 && fn.insns[0].dst_reg == 0);
        assert(!fn.insns[0].is_64bit && fn.insns[0].imm == 0x20000);
        assert(std::any_of(fn.insns.begin(), fn.insns.end(), [](const auto& insn) {
            return insn.kind == ps4::lifter::OpKind::JneRel && insn.address == 0x1005 && insn.length == 2;
        }));
    }
    {
        const uint8_t code[] = {0x66, 0xa9, 0xc0, 0x01, 0x0f, 0x85, 0x82, 0x01, 0x00, 0x00, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_ax_then_jne", code, sizeof(code), 0x21ea3c);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::TestRegImm);
        assert(fn.insns[0].address == 0x21ea3c && fn.insns[0].length == 4);
        assert(fn.insns[0].dst_reg == 0 && fn.insns[0].is_16bit && !fn.insns[0].is_64bit);
        assert(fn.insns[0].imm == 0x1c0);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::JccRel && fn.insns[1].imm == 5);
        assert(fn.insns[1].address == 0x21ea40 && fn.insns[1].length == 6);
        assert(fn.insns[1].target_addr == 0x21ebc8);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("const uint16_t lhs") != std::string::npos);
        assert(cpp.find("static_cast<int16_t>(res)") != std::string::npos);
    }
    {
        const uint8_t code[] = {0x49, 0x85, 0x8c, 0x34, 0xc8, 0x03, 0x00, 0x00, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_r12_rsi_disp32_rcx", code, sizeof(code), 0x21ca79);
        assert(fn.insns.size() == 2);
        const auto& test = fn.insns[0];
        assert(test.kind == ps4::lifter::OpKind::TestMemReg && test.length == 8 && test.is_64bit);
        assert(test.dst_reg == 12 && test.src_reg == 1 && test.mem_index == 6 &&
               test.mem_scale == 1 && test.mem_disp == 0x3c8);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("mem.read_bytes(ctx.regs[12] + ctx.regs[6] * 1ULL + static_cast<int64_t>(968LL)") != std::string::npos);
        assert(cpp.find("const uint64_t rhs = ctx.regs[1]; const uint64_t res = lhs & rhs;") != std::string::npos);
    }
    {
        const uint8_t code[] = {0x48, 0xa9, 0x00, 0x00, 0x00, 0x80, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("test_rax_imm32", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::TestRegImm);
        assert(fn.insns[0].length == 6 && fn.insns[0].is_64bit);
        assert(fn.insns[0].imm == static_cast<int32_t>(0x80000000U));
    }
    {
        const uint8_t code[] = {0xf0, 0x48, 0xff, 0x0d, 0x10, 0, 0, 0, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("locked_dec", code, sizeof(code), 0x1000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AluRipImm);
        assert(fn.insns[0].locked && fn.insns[0].target_addr == 0x1018 && fn.insns[0].scale == 5);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("mem.atomic_alu(0x1018ULL") != std::string::npos);
        assert(cpp.find("ctx.cf = lhs < rhs") == std::string::npos);
    }
    {
        const uint8_t code[] = {0xc5, 0xf9, 0x76, 0xc0, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vpcmpeqd_xmm", code, sizeof(code), 0x82e8a2);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexInt128 && fn.insns[0].length == 4);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::Ret);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("result[2]=0; result[3]=0") != std::string::npos);
    }
    {
        const uint8_t code[] = {0xc5, 0xf9, 0x00, 0xc0, 0xc3};
        const auto insn = ps4::lifter::X86Lifter::decode_one(code, sizeof(code), 0x1000);
        assert(insn.kind == ps4::lifter::OpKind::Unknown && insn.length > 0);
    }
    {
        const uint8_t code[] = {
            0xc4,0xe2,0x79,0x58,0x05,0x10,0,0,0,
            0xc5,0xf9,0x6c,0x05,0x20,0,0,0,
            0xc4,0xe2,0x79,0x00,0xc1, 0xc5,0xf9,0xfc,0xc1, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vex_integer_init", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 5);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexBroadcastSsRipRel);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexInt128 && fn.insns[1].imm == 9);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::VexInt128 && fn.insns[2].imm == 7);
        assert(fn.insns[3].kind == ps4::lifter::OpKind::VexInt128 && fn.insns[3].imm == 8);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("result[0]=lhs[0]; result[1]=rhs[0]") != std::string::npos);
        assert(cpp.find("r[i]&0x80") != std::string::npos);
    }
    {
        const uint8_t code[] = {
            0xc5,0xf8,0x16,0x0d,0x10,0,0,0,
            0xc5,0xf9,0x6e,0x15,0x20,0,0,0,
            0xc5,0xf9,0xde,0xcb, 0xc5,0xf9,0x74,0xc1,
            0xc5,0xf1,0x71,0xf1,0x07, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("vex_init_ops", code, sizeof(code), 0x1000);
        assert(fn.insns.size() == 6);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::VexHalfPsLoad);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::VexMovIntLoad);
        assert(fn.insns[2].kind == ps4::lifter::OpKind::VexInt128 && fn.insns[2].imm == 10);
        assert(fn.insns[3].kind == ps4::lifter::OpKind::VexInt128 && fn.insns[3].imm == 11);
        assert(fn.insns[4].kind == ps4::lifter::OpKind::VexShiftWordImm && fn.insns[4].scale == 6);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("auto shift=") != std::string::npos);
    }
    std::cout << "All Meta 03..89 PS4/PS5 recomp tests passed!\n";
    {
        const uint8_t code[] = {0x20, 0xc1, 0x80, 0xf9, 0x01, 0x80, 0xfc, 0x7f, 0x80, 0xe4, 0x0f, 0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("byte_logic", code, sizeof(code), 0x16b2089);
        assert(fn.insns.size() == 5);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AndByteRegReg);
        assert(fn.insns[0].dst_reg == 1 && fn.insns[0].src_reg == 0);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::CmpRegImm8 && fn.insns[1].length == 3);
        assert(fn.insns[2].dst_byte_high && fn.insns[2].dst_reg == 0);
        assert(fn.insns[3].kind == ps4::lifter::OpKind::AndByteRegImm && fn.insns[3].dst_byte_high);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("lhs & rhs") != std::string::npos);
        assert(cpp.find("ctx.regs[0] >> 8") != std::string::npos);
        assert(cpp.find("~0xff00ULL") != std::string::npos);
    }
    {
        ps4::loader::Ps4Binary bin;
        bin.entry_point = 0x1000;
        bin.init_function = 0x1000;
        ps4::loader::LoadedSegment code;
        code.vaddr = 0x1000; code.memsz = 0x100;
        code.flags = ps4::loader::PF_R | ps4::loader::PF_X;
        code.data.assign(0x100, 0xc3);
        const uint8_t entry[] = {0x48,0x8d,0x1d,0x79,0,0,0,0xff,0xd0,0xc3};
        std::memcpy(code.data.data(), entry, sizeof(entry));
        bin.segments.push_back(std::move(code));
        ps4::loader::LoadedSegment data;
        data.vaddr = 0x2000; data.memsz = 0x100;
        data.flags = ps4::loader::PF_R; data.data.assign(0x100, 0);
        // Point the LEA at the table using a RIP-relative displacement.
        bin.segments[0].data[3] = 0xf9;
        bin.segments[0].data[4] = 0x0f;
        bin.segments.push_back(std::move(data));
        for (int i = 0; i < 2; ++i) {
            ps4::loader::RelocationEntry rel;
            rel.offset = 0x2000 + i * 8;
            rel.type = ps4::loader::R_X86_64_RELATIVE;
            rel.addend = 0x1020 + i * 0x10;
            rel.sce_dynamic = true;
            bin.relocations.push_back(rel);
        }
        const auto fns = ps4::lifter::X86Lifter::lift_program(bin);
        for (uint64_t addr : {0x1020ULL, 0x1030ULL}) {
            assert(std::any_of(fns.begin(), fns.end(), [addr](const auto& fn) { return fn.start_addr == addr; }));
        }
    }
    {
        const uint8_t code[] = {
            0x46,0x8b,0x34,0x2f, // mov r14d,[rdi+r13]
            0x4f,0x8d,0x2c,0x7f, // lea r13,[r15+r15*2]
            0x41,0x21,0xdf,       // and r15d,ebx
            0x83,0xe3,0xfc,       // and ebx,-4
            0x6b,0xda,0x03,       // imul ebx,edx,3
            0xff,0xd0,0xc3
        };
        const auto fn = ps4::lifter::X86Lifter::lift_function("widths", code, sizeof(code), 0x400000);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::MovRegMemSib);
        assert(fn.insns[0].scale == 4 && fn.insns[0].mem_scale == 1);
        assert(fn.insns[1].is_64bit);
        assert(!fn.insns[2].is_64bit && !fn.insns[3].is_64bit && !fn.insns[4].is_64bit);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("ctx.regs[7] + ctx.regs[13] * 1ULL") != std::string::npos);
        assert(cpp.find("&value, 4") != std::string::npos);
        assert(cpp.find("static_cast<uint32_t>(value)") != std::string::npos);
        assert(cpp.find("const uint64_t saved[]") != std::string::npos);
    }
    {
        const uint8_t code[] = {0x41,0x80,0xc1,0xa9,0x41,0xc0,0xe0,0x04,0xc3};
        const auto fn = ps4::lifter::X86Lifter::lift_function("byte_shift", code, sizeof(code), 0xc10184);
        assert(fn.insns.size() == 3);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::AluByteRegImm && fn.insns[0].dst_reg == 9);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::ShiftByteRegImm && fn.insns[1].dst_reg == 8);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("static_cast<unsigned>(lhs) + rhs") != std::string::npos);
        assert(cpp.find("static_cast<uint32_t>(lhs) << 4") != std::string::npos);
    }
    {
        const uint8_t code[] = {0xD0, 0xE8, 0xC3}; // shr al, 1; ret
        const auto fn = ps4::lifter::X86Lifter::lift_function("shr_al_one", code, sizeof(code), 0x23D795);
        assert(fn.insns.size() == 2);
        assert(fn.insns[0].kind == ps4::lifter::OpKind::ShiftByteRegImm);
        assert(fn.insns[0].dst_reg == 0 && !fn.insns[0].dst_byte_high);
        assert(fn.insns[0].scale == 5 && fn.insns[0].imm == 1 && fn.insns[0].length == 2);
        assert(fn.insns[1].kind == ps4::lifter::OpKind::Ret);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {});
        assert(cpp.find("static_cast<uint32_t>(lhs) >> 1") != std::string::npos);
        assert(cpp.find("ctx.cf = ((lhs >> 0) & 1) != 0") != std::string::npos);
    }
    {
        ps4::lifter::LiftedFunction fn;
        fn.name = "call_with_overlapping_instructions";
        fn.start_addr = 0x216465;
        ps4::lifter::DecodedInsn call;
        call.address = 0x216465;
        call.length = 5;
        call.kind = ps4::lifter::OpKind::CallRel32;
        call.target_addr = 0x214d20;
        fn.insns.push_back(call);
        ps4::lifter::DecodedInsn overlap;
        overlap.address = 0x216466;
        overlap.length = 2;
        overlap.kind = ps4::lifter::OpKind::MovRegImm8;
        fn.insns.push_back(overlap);
        ps4::lifter::DecodedInsn continuation;
        continuation.address = 0x21646a;
        continuation.length = 1;
        continuation.kind = ps4::lifter::OpKind::Ret;
        fn.insns.push_back(continuation);
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, {{0x214d20, "sub_214d20"}});
        const auto call_pos = cpp.find("sub_214d20(ctx, mem);");
        const auto goto_pos = cpp.find("goto loc_21646a;", call_pos);
        const auto overlap_pos = cpp.find("mem.set_guest_pc(0x216466ULL);", call_pos);
        assert(call_pos != std::string::npos && goto_pos != std::string::npos);
        assert(overlap_pos != std::string::npos && goto_pos < overlap_pos);
        assert(cpp.find("loc_21646a:") != std::string::npos);
    }
    {
        ps4::lifter::LiftedFunction fn;
        fn.name = "ordered_startup";
        fn.start_addr = 0x28000;
        ps4::lifter::DecodedInsn destination;
        destination.address = 0x28a0b;
        destination.length = 5;
        destination.kind = ps4::lifter::OpKind::CallRel32;
        destination.target_addr = 0x46d60;
        fn.insns.push_back(destination);
        ps4::lifter::DecodedInsn original;
        original.address = 0x1b0e1;
        original.length = 5;
        original.kind = ps4::lifter::OpKind::CallRel32;
        original.target_addr = 0x2f970;
        fn.insns.push_back(original);
        std::unordered_map<uint64_t, std::string> targets = {
            {0x46d60, "sub_46d60"}, {0x2f970, "sub_2f970"}};
        const std::vector<ps4::loader::EarlyCallMove> moves = {{0x1b0e1, 0x2f970, 0x28a0b}};
        const auto cpp = ps4::emitter::CppEmitter::emit_function_cpp(fn, targets, {}, moves);
        const auto moved = cpp.find("sub_2f970(ctx, mem)");
        const auto reentrant = cpp.find("sub_46d60(ctx, mem)");
        assert(moved != std::string::npos && reentrant != std::string::npos && moved < reentrant);
        assert(cpp.find("call moved earlier") != std::string::npos);
        assert(cpp.find("const auto saved_context = ctx") != std::string::npos);
        assert(cpp.find("sub_2f970(ctx, mem)", moved + 1) == std::string::npos);
    }
    // Meta 349: o singleton precisa juntar threads guest restantes ao sair.
    ps4::runtime::SyncManager::instance().create_thread([] { return uint64_t{7}; });
    return 0;
}
