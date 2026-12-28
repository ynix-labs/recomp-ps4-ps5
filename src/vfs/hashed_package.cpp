#include "vfs/hashed_package.hpp"

#include <algorithm>
#include <stdexcept>

namespace ps4::vfs {

namespace {

uint32_t read_u32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

} // namespace

HashedPackage HashedPackage::open(std::vector<uint8_t> data) {
    if (data.size() < 16) throw std::runtime_error("Cabeçalho pkgps4 truncado");
    const uint32_t count = read_u32(data.data());
    const uint32_t magic = read_u32(data.data() + 4);
    const bool runtime_layout = magic == RUNTIME_MAGIC;
    if (magic != MAGIC && !runtime_layout) throw std::runtime_error("Magic pkgps4 inválido");
    if (runtime_layout && count == 0) throw std::runtime_error("Contagem pkgps4 runtime inválida");
    const uint32_t data_offset = read_u32(data.data() + 12);
    if (count > (data.size() - 16) / 12) throw std::runtime_error("Tabela pkgps4 truncada");
    const size_t table_end = 16 + static_cast<size_t>(count) * 12;
    const size_t data_base = 4 + static_cast<size_t>(count) * 12;
    if (data_base > data.size() || data_offset > data.size() - data_base ||
        data_base + data_offset < table_end) {
        throw std::runtime_error("Offset de dados pkgps4 inválido");
    }

    HashedPackage package;
    package.data_ = std::move(data);
    package.data_base_ = data_base;
    const uint32_t entry_count = runtime_layout ? count - 1 : count;
    package.entries_.reserve(entry_count);
    for (uint32_t i = 0; i < entry_count; ++i) {
        const size_t pos = 16 + static_cast<size_t>(i) * 12;
        HashedPackageEntry entry{read_u32(package.data_.data() + pos + 4),
                                 read_u32(package.data_.data() + pos + 8),
                                 read_u32(package.data_.data() + pos)};
        const bool invalid_offset = entry.offset < data_offset ||
            entry.offset > package.data_.size() - data_base;
        const size_t physical_offset = invalid_offset ? 0 : data_base + entry.offset;
        if (invalid_offset || physical_offset > package.data_.size() ||
            entry.size > package.data_.size() - physical_offset) {
            // Limbo's table ends with a non-file sentinel (hash 0x100).
            if (i + 1 == count && entry.path_hash == 0x100u) break;
            throw std::runtime_error("Entrada pkgps4 fora dos limites");
        }
        package.entries_.push_back(entry);
    }
    return package;
}

uint32_t HashedPackage::hash_path(const char* path) {
    if (!path) return 0;
    uint32_t crc = 0xFFFFFFFFu;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(path); *p; ++p) {
        unsigned char ch = *p == '\\' ? '/' : *p;
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<unsigned char>(ch + ('a' - 'A'));
        crc ^= ch;
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc >> 1) ^ ((crc & 1u) ? 0xEDB88320u : 0u);
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

const HashedPackageEntry* HashedPackage::find_entry(const std::string& virtual_path) const {
    std::string path = virtual_path;
    std::replace(path.begin(), path.end(), '\\', '/');
    if (path.rfind("/app0/", 0) == 0) path.erase(0, 6);
    else if (path.rfind("app0/", 0) == 0) path.erase(0, 5);
    if (path.find("..") != std::string::npos) return nullptr;
    const uint32_t hash = hash_path(path.c_str());
    const auto it = std::find_if(entries_.begin(), entries_.end(),
                                 [hash](const HashedPackageEntry& e) { return e.path_hash == hash; });
    return it == entries_.end() ? nullptr : &*it;
}

std::vector<uint8_t> HashedPackage::read_entry(const HashedPackageEntry& entry) const {
    if (entry.offset > data_.size() - data_base_) {
        throw std::out_of_range("Entrada pkgps4 fora dos limites");
    }
    const size_t physical_offset = data_base_ + entry.offset;
    if (entry.size > data_.size() - physical_offset) {
        throw std::out_of_range("Entrada pkgps4 fora dos limites");
    }
    const auto begin = data_.begin() + static_cast<std::ptrdiff_t>(physical_offset);
    return {begin, begin + static_cast<std::ptrdiff_t>(entry.size)};
}

} // namespace ps4::vfs
