#pragma once

#include "vfs/models/crypto_types.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::vfs {

Key256 derive_key(const std::string& passphrase, const std::string& salt = "ps4-recomp-pak-v1");
Nonce96 random_nonce();

std::vector<uint8_t> aead_encrypt(const Key256& key,
                                  const Nonce96& nonce,
                                  const std::vector<uint8_t>& plaintext,
                                  Tag128& out_tag);

std::vector<uint8_t> aead_decrypt(const Key256& key,
                                  const Nonce96& nonce,
                                  const std::vector<uint8_t>& ciphertext,
                                  const Tag128& expected_tag);

std::vector<uint8_t> compress_block(const std::vector<uint8_t>& raw);
std::vector<uint8_t> decompress_block(const std::vector<uint8_t>& compressed, size_t expected_size);

} // namespace ps4::vfs
