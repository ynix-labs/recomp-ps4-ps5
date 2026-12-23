#pragma once

#include "loader/elf64.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::loader {

struct LoadedSegment {
    uint32_t type = 0;
    uint32_t flags = 0;
    uint64_t vaddr = 0;
    uint64_t memsz = 0;
    std::vector<uint8_t> data;

    bool is_executable() const { return (flags & PF_X) != 0; }
    bool is_writable() const { return (flags & PF_W) != 0; }
    bool is_readable() const { return (flags & PF_R) != 0; }
};

struct LoadedSymbol {
    std::string name;
    uint64_t address = 0;
    uint64_t size = 0;
    uint8_t  type = 0;
    bool     is_imported = false;
};

struct Ps4Binary {
    std::string source_path;
    bool is_self = false;
    uint16_t elf_type = 0;
    uint64_t entry_point = 0;
    std::vector<LoadedSegment> segments;
    std::vector<LoadedSymbol> symbols;

    const LoadedSegment* find_segment_for_vaddr(uint64_t vaddr) const;
    std::vector<uint8_t> read_vaddr(uint64_t vaddr, size_t size) const;
};

class BinaryLoader {
public:
    static Ps4Binary load_from_file(const std::string& path);
    static Ps4Binary load_from_bytes(const std::vector<uint8_t>& bytes, const std::string& name = "<memory>");
};

} // namespace ps4::loader
