#include "loader/binary_loader.hpp"
#include "loader/zlib_inflate.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <unordered_map>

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
    std::vector<SelfEntry> self_entries;
    if (magic == PS4_SELF_MAGIC) {
        if (bytes.size() < sizeof(SelfHeader)) {
            throw std::runtime_error("Truncated PS4 SELF header");
        }
        SelfHeader self_hdr{};
        std::memcpy(&self_hdr, bytes.data(), sizeof(SelfHeader));
        bin.is_self = true;

        const size_t entries_off = sizeof(SelfHeader);
        for (uint16_t e = 0; e < self_hdr.num_entries; ++e) {
            const size_t off = entries_off + e * sizeof(SelfEntry);
            if (off + sizeof(SelfEntry) > bytes.size()) break;
            SelfEntry se{};
            std::memcpy(&se, bytes.data() + off, sizeof(SelfEntry));
            self_entries.push_back(se);
        }

        const size_t scan_start = entries_off + self_entries.size() * sizeof(SelfEntry);
        bool found_elf = false;
        for (size_t pos = scan_start; pos + sizeof(Elf64_Ehdr) <= bytes.size(); pos += 4) {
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

            // Se o SELF possuir entradas explícitas para este segmento, utiliza-as
            bool loaded_from_self = false;
            if (bin.is_self && !self_entries.empty()) {
                for (const auto& se : self_entries) {
                    if (se.has_blocks() && se.segment_index() == i && !se.is_encrypted()) {
                        const size_t se_off = static_cast<size_t>(se.offset);
                        const size_t se_sz = static_cast<size_t>(se.compressed_size);
                        if (!se.is_compressed()) {
                            const size_t uncomp_sz = static_cast<size_t>(se.uncompressed_size);
                            if (uncomp_sz > 0 && se_off + uncomp_sz <= bytes.size()) {
                                seg.data.assign(bytes.begin() + static_cast<std::ptrdiff_t>(se_off),
                                                bytes.begin() + static_cast<std::ptrdiff_t>(se_off + uncomp_sz));
                                loaded_from_self = true;
                            }
                        } else if (se_sz > 0 && se_off + se_sz <= bytes.size()) {
                            seg.data = ZlibInflate::decompress_zlib(bytes.data() + se_off, se_sz);
                            loaded_from_self = true;
                        }
                        break;
                    }
                }
            }

            if (!loaded_from_self) {
                const size_t file_off = elf_offset + static_cast<size_t>(phdr.p_offset);
                if (phdr.p_filesz > 0 && file_off + phdr.p_filesz <= bytes.size()) {
                    seg.data.assign(bytes.begin() + static_cast<std::ptrdiff_t>(file_off),
                                    bytes.begin() + static_cast<std::ptrdiff_t>(file_off + phdr.p_filesz));
                }
            }
            bin.segments.push_back(std::move(seg));
        }
    }

    // SELF program-header offsets describe the unwrapped ELF. Translate them
    // through SELF entries before reading dynamic metadata.
    std::unordered_map<uint32_t, std::vector<uint8_t>> decoded_metadata;
    auto read_file_range = [&](uint64_t logical, void* dst, size_t size) -> bool {
        if (!bin.is_self) {
            if (logical > bytes.size() - elf_offset || size > bytes.size() - elf_offset - logical) return false;
            std::memcpy(dst, bytes.data() + elf_offset + static_cast<size_t>(logical), size);
            return true;
        }
        for (uint16_t i = 0; i < ehdr.e_phnum; ++i) {
            const size_t off = elf_offset + static_cast<size_t>(ehdr.e_phoff) + i * sizeof(Elf64_Phdr);
            if (off > bytes.size() || sizeof(Elf64_Phdr) > bytes.size() - off) break;
            Elf64_Phdr ph{};
            std::memcpy(&ph, bytes.data() + off, sizeof(ph));
            if (logical < ph.p_offset || logical - ph.p_offset > ph.p_filesz ||
                size > ph.p_filesz - (logical - ph.p_offset)) continue;
            for (const auto& se : self_entries) {
                if (!se.has_blocks() || se.is_encrypted() || se.segment_index() != i) continue;
                if (se.offset > bytes.size() || se.compressed_size > bytes.size() - se.offset) return false;
                const uint64_t delta = logical - ph.p_offset;
                if (delta > se.uncompressed_size || size > se.uncompressed_size - delta) return false;
                if (!se.is_compressed()) {
                    if (delta > se.compressed_size || size > se.compressed_size - delta) return false;
                    std::memcpy(dst, bytes.data() + static_cast<size_t>(se.offset + delta), size);
                    return true;
                }
                auto it = decoded_metadata.find(i);
                if (it == decoded_metadata.end()) {
                    auto data = ZlibInflate::decompress_zlib(bytes.data() + static_cast<size_t>(se.offset),
                                                            static_cast<size_t>(se.compressed_size));
                    it = decoded_metadata.emplace(i, std::move(data)).first;
                }
                if (delta > it->second.size() || size > it->second.size() - delta) return false;
                std::memcpy(dst, it->second.data() + static_cast<size_t>(delta), size);
                return true;
            }
        }
        return false;
    };

    // Parse PT_DYNAMIC if present
    std::vector<uint8_t> sce_dynlibdata;
    bool has_sce_dynlibdata = false;
    for (uint16_t i = 0; i < ehdr.e_phnum; ++i) {
        const size_t ph_off = elf_offset + static_cast<size_t>(ehdr.e_phoff) + i * sizeof(Elf64_Phdr);
        if (ph_off + sizeof(Elf64_Phdr) > bytes.size()) break;
        Elf64_Phdr phdr{};
        std::memcpy(&phdr, bytes.data() + ph_off, sizeof(Elf64_Phdr));
        if (phdr.p_type == PT_SCE_DYNLIBDATA) {
            if (phdr.p_filesz <= bytes.size()) {
                sce_dynlibdata.resize(static_cast<size_t>(phdr.p_filesz));
                has_sce_dynlibdata = read_file_range(phdr.p_offset, sce_dynlibdata.data(), sce_dynlibdata.size());
                if (!has_sce_dynlibdata) sce_dynlibdata.clear();
            }
            break;
        }
    }

    for (uint16_t i = 0; i < ehdr.e_phnum; ++i) {
        const size_t ph_off = elf_offset + static_cast<size_t>(ehdr.e_phoff) + i * sizeof(Elf64_Phdr);
        if (ph_off + sizeof(Elf64_Phdr) > bytes.size()) break;
        Elf64_Phdr phdr{};
        std::memcpy(&phdr, bytes.data() + ph_off, sizeof(Elf64_Phdr));
        if (phdr.p_type != PT_DYNAMIC) continue;

        if (phdr.p_filesz > bytes.size()) continue;
        std::vector<uint8_t> dyn_data(static_cast<size_t>(phdr.p_filesz));
        if (!read_file_range(phdr.p_offset, dyn_data.data(), dyn_data.size())) continue;
        const size_t dyn_count = dyn_data.size() / sizeof(Elf64_Dyn);
        uint64_t strtab_vaddr = 0;
        uint64_t symtab_vaddr = 0;
        uint64_t symtab_sz = 0;
        uint64_t jmprel_vaddr = 0;
        uint64_t pltrelsz = 0;
        uint64_t rela_vaddr = 0;
        uint64_t relasz = 0;
        bool sce_rela = false;
        std::vector<uint64_t> needed_offsets;
        std::vector<uint64_t> import_lib_values;
        std::vector<uint64_t> needed_module_values;
        uint64_t soname_off = 0;
        bool has_soname = false;

        for (size_t d = 0; d < dyn_count; ++d) {
            const size_t off = d * sizeof(Elf64_Dyn);
            Elf64_Dyn dyn{};
            std::memcpy(&dyn, dyn_data.data() + off, sizeof(Elf64_Dyn));
            if (dyn.d_tag == DT_NULL) break;
            if (dyn.d_tag == 12) bin.init_function = dyn.d_val; // DT_INIT
            if (dyn.d_tag == DT_STRTAB || dyn.d_tag == DT_SCE_STRTAB) strtab_vaddr = dyn.d_val;
            if (dyn.d_tag == DT_SYMTAB || dyn.d_tag == DT_SCE_SYMTAB) symtab_vaddr = dyn.d_val;
            if (dyn.d_tag == DT_SCE_SYMTAB_SZ) symtab_sz = dyn.d_val;
            if (dyn.d_tag == DT_JMPREL || dyn.d_tag == DT_SCE_JMPREL) jmprel_vaddr = dyn.d_val;
            if (dyn.d_tag == DT_PLTRELSZ || dyn.d_tag == DT_SCE_PLTRELSZ) pltrelsz = dyn.d_val;
            if (dyn.d_tag == DT_RELA || dyn.d_tag == DT_SCE_RELA) {
                rela_vaddr = dyn.d_val;
                sce_rela = dyn.d_tag == DT_SCE_RELA;
            }
            if (dyn.d_tag == DT_RELASZ || dyn.d_tag == DT_SCE_RELASZ) relasz = dyn.d_val;
            if (dyn.d_tag == DT_NEEDED) needed_offsets.push_back(dyn.d_val);
            if (dyn.d_tag == DT_SCE_NEEDED_MODULE) needed_module_values.push_back(dyn.d_val);
            if (dyn.d_tag == DT_SCE_IMPORT_LIB || dyn.d_tag == DT_SCE_IMPORT_LIB_PS5) {
                import_lib_values.push_back(dyn.d_val);
            }
            if (dyn.d_tag == DT_SONAME) { soname_off = dyn.d_val; has_soname = true; }
        }

        auto read_dyn_bytes = [&](uint64_t vaddr, void* dst, size_t sz) -> bool {
            if (has_sce_dynlibdata) {
                if (vaddr <= sce_dynlibdata.size() && sz <= sce_dynlibdata.size() - static_cast<size_t>(vaddr)) {
                    std::memcpy(dst, sce_dynlibdata.data() + static_cast<size_t>(vaddr), sz);
                    return true;
                }
                return false;
            }
            if (const auto* seg = bin.find_segment_for_vaddr(vaddr)) {
                const size_t rel = static_cast<size_t>(vaddr - seg->vaddr);
                if (rel + sz <= seg->data.size()) {
                    std::memcpy(dst, seg->data.data() + rel, sz);
                    return true;
                }
            }
            return false;
        };

        if (strtab_vaddr != 0) {
            auto read_dyn_str = [&](uint64_t str_off) -> std::string {
                if (has_sce_dynlibdata) {
                    if (strtab_vaddr < sce_dynlibdata.size() && str_off < sce_dynlibdata.size() - strtab_vaddr) {
                        const size_t off = static_cast<size_t>(strtab_vaddr + str_off);
                        const char* p = reinterpret_cast<const char*>(sce_dynlibdata.data() + off);
                        return std::string(p, strnlen(p, sce_dynlibdata.size() - off));
                    }
                    return "";
                }
                if (const auto* seg = bin.find_segment_for_vaddr(strtab_vaddr + str_off)) {
                    const size_t rel = static_cast<size_t>((strtab_vaddr + str_off) - seg->vaddr);
                    if (rel < seg->data.size()) {
                        const char* p = reinterpret_cast<const char*>(seg->data.data() + rel);
                        return std::string(p, strnlen(p, seg->data.size() - rel));
                    }
                }
                return "";
            };
            if (has_soname) bin.dynamic_info.soname = read_dyn_str(soname_off);
            for (uint64_t noff : needed_offsets) {
                std::string mod = read_dyn_str(noff);
                if (!mod.empty()) bin.dynamic_info.needed_modules.push_back(std::move(mod));
            }
            for (uint64_t needed : needed_module_values) {
                const uint8_t index = static_cast<uint8_t>(needed >> 48);
                const auto name = read_dyn_str(static_cast<uint32_t>(needed));
                if (!name.empty()) bin.dynamic_info.import_module_names[index] = name;
            }
            for (uint64_t import_lib : import_lib_values) {
                const uint8_t module_index = static_cast<uint8_t>(import_lib >> 48);
                const uint32_t module_name_offset = static_cast<uint32_t>(import_lib & 0xFFFFFFFFu);
                const std::string module_name = read_dyn_str(module_name_offset);
                if (!module_name.empty()) {
                    bin.dynamic_info.import_library_names[module_index] = module_name;
                }
            }

            std::vector<std::string> dyn_sym_names;
            if (symtab_vaddr != 0) {
                size_t sym_count = 0;
                if (symtab_sz > 0) {
                    sym_count = static_cast<size_t>(symtab_sz / sizeof(Elf64_Sym));
                } else if (jmprel_vaddr > symtab_vaddr) {
                    sym_count = static_cast<size_t>((jmprel_vaddr - symtab_vaddr) / sizeof(Elf64_Sym));
                }
                dyn_sym_names.resize(sym_count);
                for (size_t s = 0; s < sym_count; ++s) {
                    Elf64_Sym sym{};
                    if (!read_dyn_bytes(symtab_vaddr + s * sizeof(Elf64_Sym), &sym, sizeof(Elf64_Sym))) break;
                    if (sym.st_name == 0) continue;
                    LoadedSymbol ls;
                    ls.name = read_dyn_str(sym.st_name);
                    ls.address = sym.st_value;
                    ls.size = sym.st_size;
                    ls.type = sym.st_info & 0x0F;
                    ls.is_imported = (sym.st_shndx == 0);
                    ls.parse_import_context();
                    dyn_sym_names[s] = ls.name;
                    bin.symbols.push_back(std::move(ls));
                }
            }

            auto append_dyn_rela = [&](uint64_t table_vaddr, uint64_t table_sz, bool sce_dynamic = false) {
                if (table_vaddr == 0 || table_sz == 0) return;
                const size_t count = static_cast<size_t>(table_sz / sizeof(Elf64_Rela));
                for (size_t r = 0; r < count; ++r) {
                    Elf64_Rela rela{};
                    if (!read_dyn_bytes(table_vaddr + r * sizeof(Elf64_Rela), &rela, sizeof(Elf64_Rela))) break;
                    RelocationEntry re;
                    re.sce_dynamic = sce_dynamic;
                    re.offset = rela.r_offset;
                    re.type = static_cast<uint32_t>(rela.r_info & 0xFFFFFFFFu);
                    re.sym_index = static_cast<uint32_t>(rela.r_info >> 32);
                    re.addend = rela.r_addend;
                    if (re.sym_index < dyn_sym_names.size()) {
                        re.symbol_name = dyn_sym_names[re.sym_index];
                    }
                    bin.relocations.push_back(std::move(re));
                }
            };
            append_dyn_rela(jmprel_vaddr, pltrelsz);
            append_dyn_rela(rela_vaddr, relasz, sce_rela);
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

    std::unordered_map<size_t, std::vector<std::string>> symtab_names;

    for (size_t sh_idx = 0; sh_idx < shdrs.size(); ++sh_idx) {
        const auto& shdr = shdrs[sh_idx];
        if ((shdr.sh_type != SHT_SYMTAB && shdr.sh_type != SHT_DYNSYM) ||
            shdr.sh_entsize < sizeof(Elf64_Sym) ||
            shdr.sh_link >= shdrs.size()) {
            continue;
        }

        const auto& str_shdr = shdrs[shdr.sh_link];
        const size_t str_base = elf_offset + static_cast<size_t>(str_shdr.sh_offset);
        const size_t sym_base = elf_offset + static_cast<size_t>(shdr.sh_offset);
        const size_t count = static_cast<size_t>(shdr.sh_size / shdr.sh_entsize);
        auto& names_vec = symtab_names[sh_idx];
        names_vec.resize(count);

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
            ls.parse_import_context();
            names_vec[i] = ls.name;
            bin.symbols.push_back(std::move(ls));
        }
    }

    for (const auto& shdr : shdrs) {
        if (shdr.sh_type != SHT_RELA || shdr.sh_entsize < sizeof(Elf64_Rela)) {
            continue;
        }
        const size_t rela_base = elf_offset + static_cast<size_t>(shdr.sh_offset);
        const size_t count = static_cast<size_t>(shdr.sh_size / shdr.sh_entsize);
        const auto sym_it = symtab_names.find(shdr.sh_link);

        for (size_t i = 0; i < count; ++i) {
            const size_t off = rela_base + i * static_cast<size_t>(shdr.sh_entsize);
            if (off + sizeof(Elf64_Rela) > bytes.size()) break;

            Elf64_Rela rela{};
            std::memcpy(&rela, bytes.data() + off, sizeof(Elf64_Rela));

            RelocationEntry re;
            re.offset = rela.r_offset;
            re.type = static_cast<uint32_t>(rela.r_info & 0xFFFFFFFFu);
            re.sym_index = static_cast<uint32_t>(rela.r_info >> 32);
            re.addend = rela.r_addend;
            if (sym_it != symtab_names.end() && re.sym_index < sym_it->second.size()) {
                re.symbol_name = sym_it->second[re.sym_index];
            }
            bin.relocations.push_back(std::move(re));
        }
    }

    return bin;
}

} // namespace ps4::loader
