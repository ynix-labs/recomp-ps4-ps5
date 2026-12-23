#pragma once

#include "vfs/pak_crypto.hpp"
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace ps4::vfs {

/// Empacotador e criptografador de containers .pak (ChaCha20-Poly1305 AEAD).
class PakWriter {
public:
    /// Empacota todos os arquivos de um diretório em um container .pak criptografado.
    static void pack_directory(const std::string& input_dir,
                               const std::string& output_pak,
                               const Key256& key,
                               const std::string& virtual_prefix = "/app0");

    /// Empacota uma lista de entradas virtuais em um container .pak criptografado.
    static void pack_entries(const std::vector<std::pair<std::string, std::vector<uint8_t>>>& files,
                             const std::string& output_pak,
                             const Key256& key);
};

} // namespace ps4::vfs
