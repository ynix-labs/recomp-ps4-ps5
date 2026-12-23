#pragma once

#include "pkg/types/pfs_xts_keys.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace ps4::pkg {

/// Primitivas criptográficas para descriptografia PFS do PS4 (SHA-256, HMAC-SHA256 e AES-128-XTS).
class PfsCrypto {
public:
    static std::array<uint8_t, 32> sha256(const uint8_t* data, size_t len);
    static std::array<uint8_t, 32> hmac_sha256(const uint8_t* key, size_t key_len,
                                               const uint8_t* data, size_t data_len);

    /// Deriva a chave mestra EKPFS (dk1) a partir do Content ID (36 bytes) e passcode (32 bytes).
    static std::array<uint8_t, 32> derive_ekpfs(const std::string& content_id,
                                                const std::string& passcode = std::string(32, '0'));

    /// Deriva as chaves AES-128-XTS (tweak e data) a partir da EKPFS e do crypt_seed (16 bytes).
    static PfsXtsKeys derive_pfs_xts_keys(const std::array<uint8_t, 32>& ekpfs,
                                          const std::array<uint8_t, 16>& crypt_seed,
                                          bool new_crypt = false);

    /// Descriptografa setores contíguos de 4096 bytes (0x1000) usando AES-128-XTS.
    static void xts_decrypt_sectors(const PfsXtsKeys& keys,
                                    uint64_t start_sector,
                                    uint8_t* data,
                                    size_t num_bytes);

    /// Criptografa setores contíguos de 4096 bytes (0x1000) usando AES-128-XTS.
    static void xts_encrypt_sectors(const PfsXtsKeys& keys,
                                    uint64_t start_sector,
                                    uint8_t* data,
                                    size_t num_bytes);
};

} // namespace ps4::pkg
