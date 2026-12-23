#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::vfs {

using Key256  = std::array<uint8_t, 32>;
using Nonce96 = std::array<uint8_t, 12>;
using Tag128  = std::array<uint8_t, 16>;

/// Derives a 256-bit key from an arbitrary passphrase and salt.
Key256 derive_key(const std::string& passphrase, const std::string& salt = "ps4-recomp-pak-v1");

/// Generates a random 96-bit nonce.
Nonce96 random_nonce();

/// RFC 8439 ChaCha20-Poly1305 AEAD encryption.
std::vector<uint8_t> aead_encrypt(const Key256& key,
                                  const Nonce96& nonce,
                                  const std::vector<uint8_t>& plaintext,
                                  Tag128& out_tag);

/// RFC 8439 ChaCha20-Poly1305 AEAD decryption (throws on authentication failure).
std::vector<uint8_t> aead_decrypt(const Key256& key,
                                  const Nonce96& nonce,
                                  const std::vector<uint8_t>& ciphertext,
                                  const Tag128& expected_tag);

/// Lightweight lossless LZ-RLE block compression / decompression.
std::vector<uint8_t> compress_block(const std::vector<uint8_t>& raw);
std::vector<uint8_t> decompress_block(const std::vector<uint8_t>& compressed, size_t expected_size);

} // namespace ps4::vfs
