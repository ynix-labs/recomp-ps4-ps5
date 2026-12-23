#include "loader/binary_loader.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <stdexcept>

namespace ps4::loader {

const LoadedSegment* Ps4Binary::find_segment_for_vaddr(uint64_t vaddr) const {
    for (const auto& seg : segments) {
        if (vaddr >= seg.vaddr && vaddr < seg.vaddr + seg.memsz) {
            return &seg;
        }
    }
    return nullptr;
}

std::vector<uint8_t> Ps4Binary::read_vaddr(uint64_t vaddr, size_t size) const {
    const LoadedSegment* seg = find_segment_for_vaddr(vaddr);
    if (!seg) {
        throw std::runtime_error("Virtual address not mapped in any segment");
    }
    const size_t offset = static_cast<size_t>(vaddr - seg->vaddr);
    if (offset >= seg->data.size()) {
        return std::vector<uint8_t>(size, 0);
    }
    const size_t available = std::min(size, seg->data.size() - offset);
    std::vector<uint8_t> out(size, 0);
    std::memcpy(out.data(), seg->data.data() + offset, available);
    return out;
}

Ps4Binary BinaryLoader::load_from_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Failed to open binary file: " + path);
    }
    const auto size = static_cast<size_t>(file.tellg());
    file.seekg(0, std::ios::beg);
    std::vector<uint8_t> bytes(size);
    if (size > 0 && !file.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(size))) {
        throw std::runtime_error("Failed to read binary file: " + path);
    }
    return load_from_bytes(bytes, path);
}

Ps4Binary BinaryLoader::load_from_bytes(const std::vector<uint8_t>& bytes, const std::string& name) {
    if (bytes.size() < 4) {
        throw std::runtime_error("Binary too small to be ELF64 or PS4 SELF");
    }

    uint32_t magic = 0;
    std::memcpy(&magic, bytes.data(), sizeof(magic));

    Ps4Binary bin;
    bin.source_path = name;

    size_t elf_offset = 0;
    if (magic == PS4_SELF_MAGIC) {
        if (bytes.size() < sizeof(SelfHeader)) {
            throw std::runtime_error("Truncated PS4 SELF header");
        }
        bin.is_self = true;

        bool found_elf = false;
        for (size_t pos = sizeof(SelfHeader); pos + sizeof(Elf64_Ehdr) <= bytes.size(); pos += 4) {
            uint32_t candidate = 0;
            std::memcpy(&candidate, bytes.data() + pos, sizeof(candidate));
            if (candidate == ELF_MAGIC) {
                elf_offset = pos;
                found_elf = true;
                break;
            }
        }
        if (!found_elf) {
            throw std::runtime_error(
                "Encrypted PS4 SELF detected (embedded ELF64 not found). "
                "Decrypt/dump the SELF on your PS4 first.");
        }
    } else if (magic != ELF_MAGIC) {
        throw std::runtime_error("Invalid magic: expected ELF64 (0x7FELF) or PS4 SELF (0x1D3D154F)");
    }

    if (elf_offset + sizeof(Elf64_Ehdr) > bytes.size()) {
        throw std::runtime_error("Truncated ELF64 header");
    }

    Elf64_Ehdr ehdr{};
    std::memcpy(&ehdr, bytes.data() + elf_offset, sizeof(Elf64_Ehdr));

    if (ehdr.e_ident[4] != ELFCLASS64 || ehdr.e_machine != EM_X86_64) {
        throw std::runtime_error("Unsupported ELF architecture: expected 64-bit x86-64");
    }

    bin.elf_type = ehdr.e_type;
    bin.entry_point = ehdr.e_entry;

    for (uint16_t i = 0; i < ehdr.e_phnum; ++i) {
        const size_t ph_off = elf_offset + static_cast<size_t>(ehdr.e_phoff) + i * sizeof(Elf64_Phdr);
        if (ph_off + sizeof(Elf64_Phdr) > bytes.size()) {
            break;
        }
        Elf64_Phdr phdr{};
        std::memcpy(&phdr, bytes.data() + ph_off, sizeof(Elf64_Phdr));

        if (phdr.p_type == PT_LOAD || phdr.p_type == PT_SCE_RELRO) {
            LoadedSegment seg;
            seg.type = phdr.p_type;
            seg.flags = phdr.p_flags;
            seg.vaddr = phdr.p_vaddr;
            seg.memsz = phdr.p_memsz;

            const size_t file_off = elf_offset + static_cast<size_t>(phdr.p_offset);
            if (phdr.p_filesz > 0 && file_off + phdr.p_filesz <= bytes.size()) {
                seg.data.assign(bytes.begin() + static_cast<std::ptrdiff_t>(file_off),
                                bytes.begin() + static_cast<std::ptrdiff_t>(file_off + phdr.p_filesz));
            }
            bin.segments.push_back(std::move(seg));
        }
    }

    std::vector<Elf64_Shdr> shdrs;
    for (uint16_t i = 0; i < ehdr.e_shnum; ++i) {
        const size_t sh_off = elf_offset + static_cast<size_t>(ehdr.e_shoff) + i * sizeof(Elf64_Shdr);
        if (sh_off + sizeof(Elf64_Shdr) > bytes.size()) {
            break;
        }
        Elf64_Shdr shdr{};
        std::memcpy(&shdr, bytes.data() + sh_off, sizeof(Elf64_Shdr));
        shdrs.push_back(shdr);
    }

    for (const auto& shdr : shdrs) {
        if ((shdr.sh_type != SHT_SYMTAB && shdr.sh_type != SHT_DYNSYM) ||
            shdr.sh_entsize < sizeof(Elf64_Sym) ||
            shdr.sh_link >= shdrs.size()) {
            continue;
        }

        const auto& str_shdr = shdrs[shdr.sh_link];
        const size_t str_base = elf_offset + static_cast<size_t>(str_shdr.sh_offset);
        const size_t sym_base = elf_offset + static_cast<size_t>(shdr.sh_offset);
        const size_t count = static_cast<size_t>(shdr.sh_size / shdr.sh_entsize);

        for (size_t i = 0; i < count; ++i) {
            const size_t off = sym_base + i * static_cast<size_t>(shdr.sh_entsize);
            if (off + sizeof(Elf64_Sym) > bytes.size()) {
                break;
            }
            Elf64_Sym sym{};
            std::memcpy(&sym, bytes.data() + off, sizeof(Elf64_Sym));
            if (sym.st_name == 0 || str_base + sym.st_name >= bytes.size()) {
                continue;
            }
            const char* raw_name = reinterpret_cast<const char*>(bytes.data() + str_base + sym.st_name);
            const size_t max_str = bytes.size() - (str_base + sym.st_name);
            const size_t len = strnlen(raw_name, max_str);

            LoadedSymbol ls;
            ls.name.assign(raw_name, len);
            ls.address = sym.st_value;
            ls.size = sym.st_size;
            ls.type = sym.st_info & 0x0F;
            ls.is_imported = (sym.st_shndx == 0);
            bin.symbols.push_back(std::move(ls));
        }
    }

    return bin;
}

} // namespace ps4::loader
