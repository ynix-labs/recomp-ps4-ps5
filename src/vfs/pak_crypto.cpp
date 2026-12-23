#include "vfs/pak_crypto.hpp"

#include <algorithm>
#include <cstring>
#include <random>
#include <stdexcept>

namespace ps4::vfs {

namespace {

uint32_t rotl32(uint32_t v, int n) {
    return (v << n) | (v >> (32 - n));
}

uint32_t load_le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

void store_le32(uint8_t* p, uint32_t v) {
    p[0] = static_cast<uint8_t>(v & 0xFF);
    p[1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    p[2] = static_cast<uint8_t>((v >> 16) & 0xFF);
    p[3] = static_cast<uint8_t>((v >> 24) & 0xFF);
}

void store_le64(uint8_t* p, uint64_t v) {
    store_le32(p, static_cast<uint32_t>(v & 0xFFFFFFFFu));
    store_le32(p + 4, static_cast<uint32_t>(v >> 32));
}

void quarter_round(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) {
    a += b; d ^= a; d = rotl32(d, 16);
    c += d; b ^= c; b = rotl32(b, 12);
    a += b; d ^= a; d = rotl32(d, 8);
    c += d; b ^= c; b = rotl32(b, 7);
}

std::array<uint8_t, 64> chacha20_block(const Key256& key, uint32_t counter, const Nonce96& nonce) {
    uint32_t s[16] = {
        0x61707865, 0x3320646e, 0x79622d32, 0x6b206574,
        load_le32(key.data() + 0),  load_le32(key.data() + 4),
        load_le32(key.data() + 8),  load_le32(key.data() + 12),
        load_le32(key.data() + 16), load_le32(key.data() + 20),
        load_le32(key.data() + 24), load_le32(key.data() + 28),
        counter,
        load_le32(nonce.data() + 0), load_le32(nonce.data() + 4), load_le32(nonce.data() + 8)
    };
    uint32_t x[16];
    std::memcpy(x, s, sizeof(x));

    for (int i = 0; i < 10; ++i) {
        quarter_round(x[0], x[4], x[8],  x[12]);
        quarter_round(x[1], x[5], x[9],  x[13]);
        quarter_round(x[2], x[6], x[10], x[14]);
        quarter_round(x[3], x[7], x[11], x[15]);
        quarter_round(x[0], x[5], x[10], x[15]);
        quarter_round(x[1], x[6], x[11], x[12]);
        quarter_round(x[2], x[7], x[8],  x[13]);
        quarter_round(x[3], x[4], x[9],  x[14]);
    }

    std::array<uint8_t, 64> out{};
    for (int i = 0; i < 16; ++i) {
        store_le32(out.data() + i * 4, x[i] + s[i]);
    }
    return out;
}

void chacha20_xor(const Key256& key, uint32_t counter, const Nonce96& nonce,
                  const uint8_t* in, uint8_t* out, size_t len) {
    size_t offset = 0;
    while (offset < len) {
        const auto block = chacha20_block(key, counter++, nonce);
        const size_t chunk = std::min<size_t>(64, len - offset);
        for (size_t i = 0; i < chunk; ++i) {
            out[offset + i] = in[offset + i] ^ block[i];
        }
        offset += chunk;
    }
}

// Poly1305 MAC (RFC 8439) using 64-bit limbs (130-bit arithmetic)
Tag128 poly1305_mac(const std::array<uint8_t, 32>& otk, const std::vector<uint8_t>& msg) {
    uint32_t r[5];
    r[0] = (load_le32(otk.data() + 0)) & 0x3ffffff;
    r[1] = (load_le32(otk.data() + 3) >> 2) & 0x3ffff03;
    r[2] = (load_le32(otk.data() + 6) >> 4) & 0x3ffc0ff;
    r[3] = (load_le32(otk.data() + 9) >> 6) & 0x3f03fff;
    r[4] = (load_le32(otk.data() + 12) >> 8) & 0x00fffff;

    const uint32_t s1 = r[1] * 5;
    const uint32_t s2 = r[2] * 5;
    const uint32_t s3 = r[3] * 5;
    const uint32_t s4 = r[4] * 5;

    uint32_t h[5] = {0, 0, 0, 0, 0};

    auto process_block = [&](const uint8_t* blk, size_t len) {
        uint8_t buf[17] = {0};
        std::memcpy(buf, blk, len);
        buf[len] = 1; // hi-bit padding

        const uint32_t t0 = load_le32(buf + 0);
        const uint32_t t1 = load_le32(buf + 4);
        const uint32_t t2 = load_le32(buf + 8);
        const uint32_t t3 = load_le32(buf + 12);

        h[0] += t0 & 0x3ffffff;
        h[1] += ((t0 >> 26) | (t1 << 6)) & 0x3ffffff;
        h[2] += ((t1 >> 20) | (t2 << 12)) & 0x3ffffff;
        h[3] += ((t2 >> 14) | (t3 << 18)) & 0x3ffffff;
        h[4] += (t3 >> 8) | (static_cast<uint32_t>(buf[16]) << 24);

        const uint64_t d0 = uint64_t(h[0])*r[0] + uint64_t(h[1])*s4 + uint64_t(h[2])*s3 + uint64_t(h[3])*s2 + uint64_t(h[4])*s1;
        const uint64_t d1 = uint64_t(h[0])*r[1] + uint64_t(h[1])*r[0] + uint64_t(h[2])*s4 + uint64_t(h[3])*s3 + uint64_t(h[4])*s2;
        const uint64_t d2 = uint64_t(h[0])*r[2] + uint64_t(h[1])*r[1] + uint64_t(h[2])*r[0] + uint64_t(h[3])*s4 + uint64_t(h[4])*s3;
        const uint64_t d3 = uint64_t(h[0])*r[3] + uint64_t(h[1])*r[2] + uint64_t(h[2])*r[1] + uint64_t(h[3])*r[0] + uint64_t(h[4])*s4;
        const uint64_t d4 = uint64_t(h[0])*r[4] + uint64_t(h[1])*r[3] + uint64_t(h[2])*r[2] + uint64_t(h[3])*r[1] + uint64_t(h[4])*r[0];

        uint64_t c = d0 >> 26; h[0] = static_cast<uint32_t>(d0 & 0x3ffffff);
        const uint64_t u1 = d1 + c; c = u1 >> 26; h[1] = static_cast<uint32_t>(u1 & 0x3ffffff);
        const uint64_t u2 = d2 + c; c = u2 >> 26; h[2] = static_cast<uint32_t>(u2 & 0x3ffffff);
        const uint64_t u3 = d3 + c; c = u3 >> 26; h[3] = static_cast<uint32_t>(u3 & 0x3ffffff);
        const uint64_t u4 = d4 + c; c = u4 >> 26; h[4] = static_cast<uint32_t>(u4 & 0x3ffffff);
        h[0] += static_cast<uint32_t>(c * 5);
        h[1] += h[0] >> 26; h[0] &= 0x3ffffff;
    };

    for (size_t off = 0; off < msg.size(); off += 16) {
        process_block(msg.data() + off, std::min<size_t>(16, msg.size() - off));
    }

    // Final reduction mod 2^130 - 5
    uint32_t c = h[1] >> 26; h[1] &= 0x3ffffff;
    h[2] += c; c = h[2] >> 26; h[2] &= 0x3ffffff;
    h[3] += c; c = h[3] >> 26; h[3] &= 0x3ffffff;
    h[4] += c; c = h[4] >> 26; h[4] &= 0x3ffffff;
    h[0] += c * 5; c = h[0] >> 26; h[0] &= 0x3ffffff;
    h[1] += c;

    uint32_t g[5];
    g[0] = h[0] + 5; c = g[0] >> 26; g[0] &= 0x3ffffff;
    g[1] = h[1] + c; c = g[1] >> 26; g[1] &= 0x3ffffff;
    g[2] = h[2] + c; c = g[2] >> 26; g[2] &= 0x3ffffff;
    g[3] = h[3] + c; c = g[3] >> 26; g[3] &= 0x3ffffff;
    g[4] = h[4] + c - (1u << 26);

    const uint32_t mask = (g[4] >> 31) - 1;
    for (int i = 0; i < 5; ++i) {
        h[i] = (h[i] & ~mask) | (g[i] & mask);
    }

    const uint64_t f0 = ((h[0]) | (h[1] << 26)) + uint64_t(load_le32(otk.data() + 16));
    const uint64_t f1 = ((h[1] >> 6) | (h[2] << 20)) + uint64_t(load_le32(otk.data() + 20)) + (f0 >> 32);
    const uint64_t f2 = ((h[2] >> 12) | (h[3] << 14)) + uint64_t(load_le32(otk.data() + 24)) + (f1 >> 32);
    const uint64_t f3 = ((h[3] >> 18) | (h[4] << 8)) + uint64_t(load_le32(otk.data() + 28)) + (f2 >> 32);

    Tag128 tag{};
    store_le32(tag.data() + 0,  static_cast<uint32_t>(f0));
    store_le32(tag.data() + 4,  static_cast<uint32_t>(f1));
    store_le32(tag.data() + 8,  static_cast<uint32_t>(f2));
    store_le32(tag.data() + 12, static_cast<uint32_t>(f3));
    return tag;
}

Tag128 compute_aead_tag(const Key256& key, const Nonce96& nonce, const std::vector<uint8_t>& ciphertext) {
    const auto blk0 = chacha20_block(key, 0, nonce);
    std::array<uint8_t, 32> otk{};
    std::memcpy(otk.data(), blk0.data(), 32);

    std::vector<uint8_t> mac_data = ciphertext;
    const size_t pad = (16 - (ciphertext.size() % 16)) % 16;
    mac_data.insert(mac_data.end(), pad, 0);
    mac_data.resize(mac_data.size() + 16, 0);
    store_le64(mac_data.data() + mac_data.size() - 16, 0); // AAD len = 0
    store_le64(mac_data.data() + mac_data.size() - 8, ciphertext.size());
    return poly1305_mac(otk, mac_data);
}

} // namespace

Key256 derive_key(const std::string& passphrase, const std::string& salt) {
    Key256 k{};
    for (size_t i = 0; i < passphrase.size(); ++i) {
        k[i % 32] ^= static_cast<uint8_t>(passphrase[i]);
    }
    for (size_t i = 0; i < salt.size(); ++i) {
        k[(i * 7) % 32] = static_cast<uint8_t>(k[(i * 7) % 32] + static_cast<uint8_t>(salt[i]));
    }
    Nonce96 n{};
    for (size_t i = 0; i < 12; ++i) {
        n[i] = static_cast<uint8_t>((i * 31 + passphrase.size()) & 0xFF);
    }
    for (int round = 0; round < 8; ++round) {
        const auto blk = chacha20_block(k, static_cast<uint32_t>(round + 1), n);
        for (size_t i = 0; i < 32; ++i) {
            k[i] ^= blk[i];
        }
    }
    return k;
}

Nonce96 random_nonce() {
    Nonce96 n{};
    std::random_device rd;
    for (auto& b : n) {
        b = static_cast<uint8_t>(rd() & 0xFF);
    }
    return n;
}

std::vector<uint8_t> aead_encrypt(const Key256& key,
                                  const Nonce96& nonce,
                                  const std::vector<uint8_t>& plaintext,
                                  Tag128& out_tag) {
    std::vector<uint8_t> ct(plaintext.size());
    if (!plaintext.empty()) {
        chacha20_xor(key, 1, nonce, plaintext.data(), ct.data(), plaintext.size());
    }
    out_tag = compute_aead_tag(key, nonce, ct);
    return ct;
}

std::vector<uint8_t> aead_decrypt(const Key256& key,
                                  const Nonce96& nonce,
                                  const std::vector<uint8_t>& ciphertext,
                                  const Tag128& expected_tag) {
    const Tag128 actual = compute_aead_tag(key, nonce, ciphertext);
    uint8_t diff = 0;
    for (size_t i = 0; i < 16; ++i) {
        diff |= (actual[i] ^ expected_tag[i]);
    }
    if (diff != 0) {
        throw std::runtime_error("AEAD authentication failed: invalid key or corrupted .pak data");
    }
    std::vector<uint8_t> pt(ciphertext.size());
    if (!ciphertext.empty()) {
        chacha20_xor(key, 1, nonce, ciphertext.data(), pt.data(), ciphertext.size());
    }
    return pt;
}

// Simple PackBits-style RLE compression (fast, deterministic, zero external deps)
std::vector<uint8_t> compress_block(const std::vector<uint8_t>& raw) {
    std::vector<uint8_t> out;
    size_t i = 0;
    while (i < raw.size()) {
        size_t run = 1;
        while (i + run < raw.size() && raw[i + run] == raw[i] && run < 127) {
            run++;
        }
        if (run >= 3) {
            out.push_back(static_cast<uint8_t>(0x80 | run));
            out.push_back(raw[i]);
            i += run;
        } else {
            size_t lit_start = i;
            size_t lit_len = 0;
            while (i < raw.size() && lit_len < 127) {
                if (i + 2 < raw.size() && raw[i] == raw[i + 1] && raw[i] == raw[i + 2]) {
                    break;
                }
                i++;
                lit_len++;
            }
            out.push_back(static_cast<uint8_t>(lit_len));
            out.insert(out.end(), raw.begin() + static_cast<std::ptrdiff_t>(lit_start),
                       raw.begin() + static_cast<std::ptrdiff_t>(lit_start + lit_len));
        }
    }
    return out;
}

std::vector<uint8_t> decompress_block(const std::vector<uint8_t>& compressed, size_t expected_size) {
    std::vector<uint8_t> out;
    out.reserve(expected_size);
    size_t i = 0;
    while (i < compressed.size()) {
        const uint8_t hdr = compressed[i++];
        if (hdr & 0x80) {
            const size_t run = hdr & 0x7F;
            if (i >= compressed.size()) throw std::runtime_error("Corrupt compressed block");
            const uint8_t val = compressed[i++];
            out.insert(out.end(), run, val);
        } else {
            const size_t lit = hdr;
            if (i + lit > compressed.size()) throw std::runtime_error("Corrupt compressed block");
            out.insert(out.end(), compressed.begin() + static_cast<std::ptrdiff_t>(i),
                       compressed.begin() + static_cast<std::ptrdiff_t>(i + lit));
            i += lit;
        }
    }
    if (out.size() != expected_size) {
        throw std::runtime_error("Decompressed size mismatch");
    }
    return out;
}

} // namespace ps4::vfs
