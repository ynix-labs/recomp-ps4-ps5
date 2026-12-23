#pragma once

#include "vfs/types/pak_entry_meta.hpp"
#include "vfs/pak_crypto.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::vfs {

constexpr uint32_t PAK_MAGIC   = 0x4B415034; // "4PAK"
constexpr uint32_t PAK_VERSION = 1;

/// Leitor e extrator de containers .pak criptografados (ChaCha20-Poly1305 AEAD).
class PakArchive {
public:
    static PakArchive open(const std::string& path, const Key256& key);

    const std::string& path() const { return path_; }
    const std::vector<PakEntryMeta>& entries() const { return entries_; }

    const PakEntryMeta* find_entry(const std::string& virtual_path) const;

    /// Descriptografa e descomprime uma entrada exclusivamente em RAM (nunca grava no disco).
    std::vector<uint8_t> read_entry_ram(const PakEntryMeta& entry, const Key256& key) const;

    /// Extrai todas as entradas para o disco (uso autorizado via CLI com chave válida).
    size_t unpack_all(const std::string& output_dir, const Key256& key) const;

private:
    std::string path_;
    std::vector<PakEntryMeta> entries_;
};

} // namespace ps4::vfs
