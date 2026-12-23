#include "pkg/pfs_crypto.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace ps4::pkg {

namespace {

constexpr uint32_t kSha256K[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

inline uint32_t rotr32(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32 - n));
}

// Tabelas AES-128 (FIPS 197)
constexpr uint8_t kSbox[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};

constexpr uint8_t kInvSbox[256] = {
    0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb,
    0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb,
    0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e,
    0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25,
    0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92,
    0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84,
    0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06,
    0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b,
    0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73,
    0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e,
    0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b,
    0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4,
    0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f,
    0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef,
    0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61,
    0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d
};

constexpr uint8_t kRcon[11] = {0x00,0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x1b,0x36};

inline uint8_t gf_mul(uint8_t a, uint8_t b) {
    uint8_t p = 0;
    for (int i = 0; i < 8; ++i) {
        if (b & 1) p ^= a;
        const bool hi = (a & 0x80) != 0;
        a <<= 1;
        if (hi) a ^= 0x1b;
        b >>= 1;
    }
    return p;
}

void aes128_expand_key(const uint8_t key[16], uint8_t rk[176]) {
    std::memcpy(rk, key, 16);
    for (int i = 4; i < 44; ++i) {
        uint8_t temp[4];
        std::memcpy(temp, rk + (i - 1) * 4, 4);
        if (i % 4 == 0) {
            const uint8_t t = temp[0];
            temp[0] = kSbox[temp[1]] ^ kRcon[i / 4];
            temp[1] = kSbox[temp[2]];
            temp[2] = kSbox[temp[3]];
            temp[3] = kSbox[t];
        }
        for (int j = 0; j < 4; ++j) {
            rk[i * 4 + j] = rk[(i - 4) * 4 + j] ^ temp[j];
        }
    }
}

void aes128_encrypt_block(const uint8_t rk[176], uint8_t state[16]) {
    auto add_rk = [&](int r) {
        for (int i = 0; i < 16; ++i) state[i] ^= rk[r * 16 + i];
    };
    add_rk(0);
    for (int r = 1; r <= 10; ++r) {
        for (int i = 0; i < 16; ++i) state[i] = kSbox[state[i]];
        // ShiftRows
        uint8_t tmp[16];
        std::memcpy(tmp, state, 16);
        state[1]  = tmp[5];  state[5]  = tmp[9];  state[9]  = tmp[13]; state[13] = tmp[1];
        state[2]  = tmp[10]; state[6]  = tmp[14]; state[10] = tmp[2];  state[14] = tmp[6];
        state[3]  = tmp[15]; state[7]  = tmp[3];  state[11] = tmp[7];  state[15] = tmp[11];
        if (r < 10) {
            for (int c = 0; c < 4; ++c) {
                const uint8_t a0 = state[c*4+0], a1 = state[c*4+1], a2 = state[c*4+2], a3 = state[c*4+3];
                state[c*4+0] = gf_mul(a0, 2) ^ gf_mul(a1, 3) ^ a2 ^ a3;
                state[c*4+1] = a0 ^ gf_mul(a1, 2) ^ gf_mul(a2, 3) ^ a3;
                state[c*4+2] = a0 ^ a1 ^ gf_mul(a2, 2) ^ gf_mul(a3, 3);
                state[c*4+3] = gf_mul(a0, 3) ^ a1 ^ a2 ^ gf_mul(a3, 2);
            }
        }
        add_rk(r);
    }
}

void aes128_decrypt_block(const uint8_t rk[176], uint8_t state[16]) {
    auto add_rk = [&](int r) {
        for (int i = 0; i < 16; ++i) state[i] ^= rk[r * 16 + i];
    };
    add_rk(10);
    for (int r = 9; r >= 0; --r) {
        // InvShiftRows
        uint8_t tmp[16];
        std::memcpy(tmp, state, 16);
        state[1]  = tmp[13]; state[5]  = tmp[1];  state[9]  = tmp[5];  state[13] = tmp[9];
        state[2]  = tmp[10]; state[6]  = tmp[14]; state[10] = tmp[2];  state[14] = tmp[6];
        state[3]  = tmp[7];  state[7]  = tmp[11]; state[11] = tmp[15]; state[15] = tmp[3];
        for (int i = 0; i < 16; ++i) state[i] = kInvSbox[state[i]];
        add_rk(r);
        if (r > 0) {
            for (int c = 0; c < 4; ++c) {
                const uint8_t a0 = state[c*4+0], a1 = state[c*4+1], a2 = state[c*4+2], a3 = state[c*4+3];
                state[c*4+0] = gf_mul(a0, 14) ^ gf_mul(a1, 11) ^ gf_mul(a2, 13) ^ gf_mul(a3, 9);
                state[c*4+1] = gf_mul(a0, 9)  ^ gf_mul(a1, 14) ^ gf_mul(a2, 11) ^ gf_mul(a3, 13);
                state[c*4+2] = gf_mul(a0, 13) ^ gf_mul(a1, 9)  ^ gf_mul(a2, 14) ^ gf_mul(a3, 11);
                state[c*4+3] = gf_mul(a0, 11) ^ gf_mul(a1, 13) ^ gf_mul(a2, 9)  ^ gf_mul(a3, 14);
            }
        }
    }
}

void gf128_mul_x(uint8_t tweak[16]) {
    uint8_t carry = 0;
    for (int i = 0; i < 16; ++i) {
        const uint8_t next_carry = (tweak[i] & 0x80) ? 1 : 0;
        tweak[i] = static_cast<uint8_t>((tweak[i] << 1) | carry);
        carry = next_carry;
    }
    if (carry) {
        tweak[0] ^= 0x87;
    }
}

} // namespace

std::array<uint8_t, 32> PfsCrypto::sha256(const uint8_t* data, size_t len) {
    uint32_t h[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
    };
    const uint64_t bit_len = static_cast<uint64_t>(len) * 8ULL;
    const size_t rem = (len + 9) % 64;
    const size_t total = (rem == 0) ? (len + 9) : (len + 9 + (64 - rem));

    std::vector<uint8_t> buf(total, 0);
    if (len > 0) std::memcpy(buf.data(), data, len);
    buf[len] = 0x80;
    for (int i = 0; i < 8; ++i) {
        buf[total - 8 + i] = static_cast<uint8_t>((bit_len >> ((7 - i) * 8)) & 0xFF);
    }

    for (size_t off = 0; off < total; off += 64) {
        uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(buf[off + i*4 + 0]) << 24) |
                   (static_cast<uint32_t>(buf[off + i*4 + 1]) << 16) |
                   (static_cast<uint32_t>(buf[off + i*4 + 2]) << 8)  |
                   static_cast<uint32_t>(buf[off + i*4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a=h[0], b=h[1], c=h[2], d=h[3], e=h[4], f=h[5], g=h[6], hh=h[7];
        for (int i = 0; i < 64; ++i) {
            const uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
            const uint32_t ch = (e & f) ^ ((~e) & g);
            const uint32_t temp1 = hh + S1 + ch + kSha256K[i] + w[i];
            const uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
            const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t temp2 = S0 + maj;
            hh=g; g=f; f=e; e=d+temp1; d=c; c=b; b=a; a=temp1+temp2;
        }
        h[0]+=a; h[1]+=b; h[2]+=c; h[3]+=d; h[4]+=e; h[5]+=f; h[6]+=g; h[7]+=hh;
    }

    std::array<uint8_t, 32> out{};
    for (int i = 0; i < 8; ++i) {
        out[i*4 + 0] = static_cast<uint8_t>((h[i] >> 24) & 0xFF);
        out[i*4 + 1] = static_cast<uint8_t>((h[i] >> 16) & 0xFF);
        out[i*4 + 2] = static_cast<uint8_t>((h[i] >> 8) & 0xFF);
        out[i*4 + 3] = static_cast<uint8_t>(h[i] & 0xFF);
    }
    return out;
}

std::array<uint8_t, 32> PfsCrypto::hmac_sha256(const uint8_t* key, size_t key_len,
                                               const uint8_t* data, size_t data_len) {
    std::array<uint8_t, 64> k_pad{};
    if (key_len > 64) {
        const auto hk = sha256(key, key_len);
        std::memcpy(k_pad.data(), hk.data(), 32);
    } else if (key_len > 0) {
        std::memcpy(k_pad.data(), key, key_len);
    }

    std::vector<uint8_t> inner(64 + data_len);
    for (size_t i = 0; i < 64; ++i) inner[i] = k_pad[i] ^ 0x36;
    if (data_len > 0) std::memcpy(inner.data() + 64, data, data_len);
    const auto inner_hash = sha256(inner.data(), inner.size());

    std::array<uint8_t, 96> outer{};
    for (size_t i = 0; i < 64; ++i) outer[i] = k_pad[i] ^ 0x5c;
    std::memcpy(outer.data() + 64, inner_hash.data(), 32);
    return sha256(outer.data(), outer.size());
}

std::array<uint8_t, 32> PfsCrypto::derive_ekpfs(const std::string& content_id,
                                                const std::string& passcode) {
    if (content_id.size() < 36 || passcode.size() != 32) {
        throw std::runtime_error("Invalid content_id or passcode length for EKPFS derivation");
    }
    std::array<uint8_t, 4> idx_be = {0, 0, 0, 1}; // Index = 1 (EKPFS)
    const auto h_idx = sha256(idx_be.data(), idx_be.size());

    std::array<uint8_t, 48> cid_padded{};
    std::memcpy(cid_padded.data(), content_id.data(), 36);
    const auto h_cid = sha256(cid_padded.data(), cid_padded.size());

    std::array<uint8_t, 96> buf{};
    std::memcpy(buf.data(), h_idx.data(), 32);
    std::memcpy(buf.data() + 32, h_cid.data(), 32);
    std::memcpy(buf.data() + 64, passcode.data(), 32);
    return sha256(buf.data(), buf.size());
}

PfsXtsKeys PfsCrypto::derive_pfs_xts_keys(const std::array<uint8_t, 32>& ekpfs,
                                          const std::array<uint8_t, 16>& crypt_seed,
                                          bool new_crypt) {
    std::array<uint8_t, 32> base_key = ekpfs;
    if (new_crypt) {
        base_key = hmac_sha256(ekpfs.data(), ekpfs.size(), crypt_seed.data(), crypt_seed.size());
    }
    std::array<uint8_t, 20> msg{};
    msg[0] = 1; // Index = 1 (little-endian uint32)
    std::memcpy(msg.data() + 4, crypt_seed.data(), 16);
    const auto enc_key = hmac_sha256(base_key.data(), base_key.size(), msg.data(), msg.size());

    PfsXtsKeys keys;
    std::memcpy(keys.tweak_key.data(), enc_key.data(), 16);
    std::memcpy(keys.data_key.data(), enc_key.data() + 16, 16);
    return keys;
}

void xts_crypt_sectors_impl(const PfsXtsKeys& keys,
                            uint64_t start_sector,
                            uint8_t* data,
                            size_t num_bytes,
                            bool decrypt) {
    constexpr size_t kSectorSize = 0x1000;
    uint8_t tweak_rk[176];
    uint8_t data_rk[176];
    aes128_expand_key(keys.tweak_key.data(), tweak_rk);
    aes128_expand_key(keys.data_key.data(), data_rk);

    const size_t num_sectors = num_bytes / kSectorSize;
    for (size_t s = 0; s < num_sectors; ++s) {
        const uint64_t sec_idx = start_sector + s;
        uint8_t tweak[16] = {0};
        for (int i = 0; i < 8; ++i) {
            tweak[i] = static_cast<uint8_t>((sec_idx >> (i * 8)) & 0xFF);
        }
        aes128_encrypt_block(tweak_rk, tweak);

        uint8_t* sec_ptr = data + s * kSectorSize;
        for (size_t off = 0; off < kSectorSize; off += 16) {
            uint8_t block[16];
            for (int i = 0; i < 16; ++i) block[i] = sec_ptr[off + i] ^ tweak[i];
            if (decrypt) aes128_decrypt_block(data_rk, block);
            else         aes128_encrypt_block(data_rk, block);
            for (int i = 0; i < 16; ++i) sec_ptr[off + i] = block[i] ^ tweak[i];
            gf128_mul_x(tweak);
        }
    }
}

void PfsCrypto::xts_decrypt_sectors(const PfsXtsKeys& keys,
                                    uint64_t start_sector,
                                    uint8_t* data,
                                    size_t num_bytes) {
    xts_crypt_sectors_impl(keys, start_sector, data, num_bytes, true);
}

void PfsCrypto::xts_encrypt_sectors(const PfsXtsKeys& keys,
                                    uint64_t start_sector,
                                    uint8_t* data,
                                    size_t num_bytes) {
    xts_crypt_sectors_impl(keys, start_sector, data, num_bytes, false);
}

} // namespace ps4::pkg
