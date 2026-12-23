#pragma once

#include <cstdint>

namespace ps4::loader {

using Elf64_Addr   = uint64_t;
using Elf64_Off    = uint64_t;
using Elf64_Half   = uint16_t;
using Elf64_Word   = uint32_t;
using Elf64_Sword  = int32_t;
using Elf64_Xword  = uint64_t;
using Elf64_Sxword = int64_t;

constexpr uint32_t ELF_MAGIC      = 0x464C457F; // "\x7FELF"
constexpr uint32_t PS4_SELF_MAGIC = 0x1D3D154F; // PS4 Signed ELF magic

constexpr uint8_t  ELFCLASS64 = 2;
constexpr uint16_t EM_X86_64  = 62;

constexpr uint16_t ET_EXEC        = 2;
constexpr uint16_t ET_DYN         = 3;
constexpr uint16_t ET_SCE_EXEC    = 0xFE00;
constexpr uint16_t ET_SCE_REPLAY  = 0xFE01;
constexpr uint16_t ET_SCE_RELA    = 0xFE04;
constexpr uint16_t ET_SCE_DYNEXEC = 0xFE10;
constexpr uint16_t ET_SCE_DYNAMIC = 0xFE18;

constexpr uint32_t PT_LOAD             = 1;
constexpr uint32_t PT_DYNAMIC          = 2;
constexpr uint32_t PT_INTERP           = 3;
constexpr uint32_t PT_TLS              = 7;
constexpr uint32_t PT_SCE_RELA         = 0x60000000;
constexpr uint32_t PT_SCE_DYNLIBDATA   = 0x61000000;
constexpr uint32_t PT_SCE_PROCPARAM    = 0x61000001;
constexpr uint32_t PT_SCE_MODULE_PARAM = 0x61000002;
constexpr uint32_t PT_SCE_RELRO        = 0x61000010;
constexpr uint32_t PT_SCE_COMMENT      = 0x6FFFFF00;
constexpr uint32_t PT_SCE_VERSION      = 0x6FFFFF01;

constexpr uint32_t PF_X = 0x1;
constexpr uint32_t PF_W = 0x2;
constexpr uint32_t PF_R = 0x4;

constexpr uint32_t SHT_NULL     = 0;
constexpr uint32_t SHT_PROGBITS = 1;
constexpr uint32_t SHT_SYMTAB   = 2;
constexpr uint32_t SHT_STRTAB   = 3;
constexpr uint32_t SHT_RELA     = 4;
constexpr uint32_t SHT_DYNSYM   = 11;

// x86-64 Relocation types
constexpr uint32_t R_X86_64_NONE      = 0;
constexpr uint32_t R_X86_64_64        = 1;
constexpr uint32_t R_X86_64_GLOB_DAT  = 6;
constexpr uint32_t R_X86_64_JUMP_SLOT = 7;
constexpr uint32_t R_X86_64_RELATIVE  = 8;

// Dynamic section tags
constexpr int64_t DT_NULL     = 0;
constexpr int64_t DT_NEEDED   = 1;
constexpr int64_t DT_PLTRELSZ = 2;
constexpr int64_t DT_PLTGOT   = 3;
constexpr int64_t DT_STRTAB   = 5;
constexpr int64_t DT_SYMTAB   = 6;
constexpr int64_t DT_RELA     = 7;
constexpr int64_t DT_RELASZ   = 8;
constexpr int64_t DT_RELAENT  = 9;
constexpr int64_t DT_SONAME   = 14;
constexpr int64_t DT_JMPREL   = 23;

#pragma pack(push, 1)
struct Elf64_Ehdr {
    uint8_t  e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
};

struct Elf64_Phdr {
    uint32_t p_type;
    uint32_t p_flags;
    uint64_t p_offset;
    uint64_t p_vaddr;
    uint64_t p_paddr;
    uint64_t p_filesz;
    uint64_t p_memsz;
    uint64_t p_align;
};

struct Elf64_Shdr {
    uint32_t sh_name;
    uint32_t sh_type;
    uint64_t sh_flags;
    uint64_t sh_addr;
    uint64_t sh_offset;
    uint64_t sh_size;
    uint32_t sh_link;
    uint32_t sh_info;
    uint64_t sh_addralign;
    uint64_t sh_entsize;
};

struct Elf64_Sym {
    uint32_t st_name;
    uint8_t  st_info;
    uint8_t  st_other;
    uint16_t st_shndx;
    uint64_t st_value;
    uint64_t st_size;
};

struct Elf64_Rela {
    uint64_t r_offset;
    uint64_t r_info;
    int64_t  r_addend;
};

struct Elf64_Dyn {
    int64_t  d_tag;
    uint64_t d_val;
};

struct SelfHeader {
    uint32_t magic;
    uint8_t  version;
    uint8_t  mode;
    uint8_t  endian;
    uint8_t  attributes;
    uint32_t key_type;
    uint16_t header_size;
    uint16_t meta_size;
    uint64_t file_size;
    uint16_t num_entries;
    uint16_t flags;
};
#pragma pack(pop)

} // namespace ps4::loader
