#include "loader/zlib_inflate.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace ps4::loader {

namespace {

class BitReader {
public:
    BitReader(const uint8_t* data, size_t size) : data_(data), size_(size) {}

    uint32_t read_bits(int count) {
        while (bit_count_ < count) {
            if (byte_pos_ >= size_) {
                throw std::runtime_error("Fim inesperado no fluxo Deflate");
            }
            bit_buf_ |= static_cast<uint32_t>(data_[byte_pos_++]) << bit_count_;
            bit_count_ += 8;
        }
        const uint32_t val = bit_buf_ & ((1u << count) - 1u);
        bit_buf_ >>= count;
        bit_count_ -= count;
        return val;
    }

    void align_to_byte() {
        bit_buf_ = 0;
        bit_count_ = 0;
    }

    uint16_t read_u16_le() {
        align_to_byte();
        if (byte_pos_ + 2 > size_) {
            throw std::runtime_error("Fim inesperado ao ler uint16 Deflate");
        }
        const uint16_t v = static_cast<uint16_t>(data_[byte_pos_]) |
                           (static_cast<uint16_t>(data_[byte_pos_ + 1]) << 8);
        byte_pos_ += 2;
        return v;
    }

    void read_bytes(uint8_t* dst, size_t len) {
        align_to_byte();
        if (byte_pos_ + len > size_) {
            throw std::runtime_error("Fim inesperado ao ler bloco literal Deflate");
        }
        std::copy_n(data_ + byte_pos_, len, dst);
        byte_pos_ += len;
    }

private:
    const uint8_t* data_;
    size_t size_;
    size_t byte_pos_ = 0;
    uint32_t bit_buf_ = 0;
    int bit_count_ = 0;
};

struct HuffmanTree {
    static constexpr int kMaxBits = 15;
    std::array<int, kMaxBits + 1> count{};
    std::array<int, 320> symbols{};

    static HuffmanTree build(const std::vector<int>& lengths) {
        HuffmanTree tree;
        for (int len : lengths) {
            if (len > 0 && len <= kMaxBits) {
                tree.count[len]++;
            }
        }
        std::array<int, kMaxBits + 1> offs{};
        int left = 1;
        for (int len = 1; len <= kMaxBits; ++len) {
            left <<= 1;
            left -= tree.count[len];
            if (left < 0) {
                throw std::runtime_error("Tabela Huffman Deflate inválida");
            }
        }
        for (int len = 1; len < kMaxBits; ++len) {
            offs[len + 1] = offs[len] + tree.count[len];
        }
        for (size_t sym = 0; sym < lengths.size(); ++sym) {
            const int len = lengths[sym];
            if (len != 0) {
                tree.symbols[offs[len]++] = static_cast<int>(sym);
            }
        }
        return tree;
    }

    int decode(BitReader& br) const {
        int code = 0;
        int first = 0;
        int index = 0;
        for (int len = 1; len <= kMaxBits; ++len) {
            code |= static_cast<int>(br.read_bits(1));
            const int c = count[len];
            if (code - c < first) {
                return symbols[index + (code - first)];
            }
            index += c;
            first += c;
            first <<= 1;
            code <<= 1;
        }
        throw std::runtime_error("Símbolo Huffman inválido no fluxo Deflate");
    }
};

void decode_huffman_block(BitReader& br,
                          const HuffmanTree& lit_tree,
                          const HuffmanTree& dist_tree,
                          std::vector<uint8_t>& out) {
    static constexpr uint16_t kLenBase[29] = {
        3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
        35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258
    };
    static constexpr uint8_t kLenExtra[29] = {
        0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
        3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0
    };
    static constexpr uint16_t kDistBase[30] = {
        1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
        257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577
    };
    static constexpr uint8_t kDistExtra[30] = {
        0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
        7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13
    };

    while (true) {
        const int sym = lit_tree.decode(br);
        if (sym < 256) {
            out.push_back(static_cast<uint8_t>(sym));
        } else if (sym == 256) {
            break;
        } else {
            const int len_idx = sym - 257;
            if (len_idx < 0 || len_idx >= 29) {
                throw std::runtime_error("Código de comprimento Deflate inválido");
            }
            const size_t length = kLenBase[len_idx] + br.read_bits(kLenExtra[len_idx]);
            const int dist_sym = dist_tree.decode(br);
            if (dist_sym < 0 || dist_sym >= 30) {
                throw std::runtime_error("Código de distância Deflate inválido");
            }
            const size_t distance = kDistBase[dist_sym] + br.read_bits(kDistExtra[dist_sym]);
            if (distance == 0 || distance > out.size()) {
                throw std::runtime_error("Distância LZ77 fora dos limites");
            }
            for (size_t i = 0; i < length; ++i) {
                out.push_back(out[out.size() - distance]);
            }
        }
    }
}

} // namespace

std::vector<uint8_t> ZlibInflate::decompress_raw(const uint8_t* data, size_t size) {
    BitReader br(data, size);
    std::vector<uint8_t> out;

    bool bfinal = false;
    while (!bfinal) {
        bfinal = br.read_bits(1) != 0;
        const uint32_t btype = br.read_bits(2);

        if (btype == 0) {
            const uint16_t len = br.read_u16_le();
            const uint16_t nlen = br.read_u16_le();
            if (static_cast<uint16_t>(~len) != nlen) {
                throw std::runtime_error("Comprimento de bloco não comprimido Deflate inválido");
            }
            const size_t old_sz = out.size();
            out.resize(old_sz + len);
            br.read_bytes(out.data() + old_sz, len);
        } else if (btype == 1) {
            std::vector<int> lit_lens(288);
            for (int i = 0; i <= 143; ++i) lit_lens[i] = 8;
            for (int i = 144; i <= 255; ++i) lit_lens[i] = 9;
            for (int i = 256; i <= 279; ++i) lit_lens[i] = 7;
            for (int i = 280; i <= 287; ++i) lit_lens[i] = 8;
            std::vector<int> dist_lens(32, 5);

            decode_huffman_block(br, HuffmanTree::build(lit_lens), HuffmanTree::build(dist_lens), out);
        } else if (btype == 2) {
            static constexpr uint8_t kCodeOrder[19] = {
                16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15
            };
            const size_t hlit = br.read_bits(5) + 257;
            const size_t hdist = br.read_bits(5) + 1;
            const size_t hclen = br.read_bits(4) + 4;

            std::vector<int> cl_lens(19, 0);
            for (size_t i = 0; i < hclen; ++i) {
                cl_lens[kCodeOrder[i]] = static_cast<int>(br.read_bits(3));
            }
            const HuffmanTree cl_tree = HuffmanTree::build(cl_lens);

            std::vector<int> all_lens;
            all_lens.reserve(hlit + hdist);
            while (all_lens.size() < hlit + hdist) {
                const int sym = cl_tree.decode(br);
                if (sym < 16) {
                    all_lens.push_back(sym);
                } else if (sym == 16) {
                    if (all_lens.empty()) throw std::runtime_error("Repetição Huffman dinâmica inválida");
                    const int prev = all_lens.back();
                    const size_t rep = 3 + br.read_bits(2);
                    all_lens.insert(all_lens.end(), rep, prev);
                } else if (sym == 17) {
                    const size_t rep = 3 + br.read_bits(3);
                    all_lens.insert(all_lens.end(), rep, 0);
                } else if (sym == 18) {
                    const size_t rep = 11 + br.read_bits(7);
                    all_lens.insert(all_lens.end(), rep, 0);
                }
            }

            std::vector<int> lit_lens(all_lens.begin(), all_lens.begin() + static_cast<std::ptrdiff_t>(hlit));
            std::vector<int> dist_lens(all_lens.begin() + static_cast<std::ptrdiff_t>(hlit), all_lens.end());
            decode_huffman_block(br, HuffmanTree::build(lit_lens), HuffmanTree::build(dist_lens), out);
        } else {
            throw std::runtime_error("Tipo de bloco Deflate reservado/inválido");
        }
    }

    return out;
}

std::vector<uint8_t> ZlibInflate::decompress_zlib(const uint8_t* data, size_t size) {
    if (size < 6) {
        throw std::runtime_error("Fluxo Zlib muito pequeno");
    }
    const uint8_t cmf = data[0];
    const uint8_t flg = data[1];
    if ((cmf & 0x0F) != 8 || (((static_cast<uint16_t>(cmf) << 8) | flg) % 31) != 0) {
        throw std::runtime_error("Cabeçalho Zlib inválido");
    }
    size_t offset = 2;
    if (flg & 0x20) {
        offset += 4; // FDICT presente
    }
    if (offset >= size) {
        throw std::runtime_error("Fluxo Zlib truncado");
    }
    return decompress_raw(data + offset, size - offset);
}

std::vector<uint8_t> ZlibInflate::decompress_pfsc(const uint8_t* data, size_t size) {
    const auto read_le32 = [](const uint8_t* p) {
        return static_cast<uint32_t>(p[0]) |
               (static_cast<uint32_t>(p[1]) << 8) |
               (static_cast<uint32_t>(p[2]) << 16) |
               (static_cast<uint32_t>(p[3]) << 24);
    };
    const auto read_le64 = [&](const uint8_t* p) {
        return static_cast<uint64_t>(read_le32(p)) |
               (static_cast<uint64_t>(read_le32(p + 4)) << 32);
    };
    if (data == nullptr || size < 0x30 || std::memcmp(data, "PFSC", 4) != 0) {
        throw std::runtime_error("Cabeçalho PFSC inválido");
    }
    const uint32_t block_size = read_le32(data + 0x0C);
    const uint64_t logical_block_size = read_le64(data + 0x10);
    const uint64_t offsets_pos = read_le64(data + 0x18);
    const uint64_t data_length = read_le64(data + 0x28);
    if (block_size == 0 || logical_block_size != block_size || data_length == 0 ||
        data_length > std::numeric_limits<size_t>::max()) {
        throw std::runtime_error("Dimensões PFSC inválidas");
    }
    const uint64_t block_count = (data_length + logical_block_size - 1) / logical_block_size;
    if (block_count > (std::numeric_limits<size_t>::max() / sizeof(uint64_t)) - 1 ||
        offsets_pos > size || (block_count + 1) * sizeof(uint64_t) > size - offsets_pos) {
        throw std::runtime_error("Tabela de offsets PFSC fora dos limites");
    }

    std::vector<uint8_t> output(static_cast<size_t>(data_length), 0);
    for (uint64_t i = 0; i < block_count; ++i) {
        const uint64_t start = read_le64(data + offsets_pos + i * 8);
        const uint64_t end = read_le64(data + offsets_pos + (i + 1) * 8);
        if (end < start || end > size) {
            throw std::runtime_error("Bloco PFSC fora dos limites");
        }
        const uint64_t stored_size = end - start;
        const size_t output_offset = static_cast<size_t>(i * logical_block_size);
        const size_t output_size = static_cast<size_t>(std::min<uint64_t>(
            logical_block_size, data_length - output_offset));
        if (stored_size == logical_block_size) {
            std::memcpy(output.data() + output_offset, data + start, output_size);
        } else if (stored_size > logical_block_size) {
            std::fill_n(output.data() + output_offset, output_size, 0);
        } else {
            if (stored_size <= 2) {
                throw std::runtime_error("Bloco PFSC comprimido truncado");
            }
            const auto unpacked = decompress_raw(data + start + 2, static_cast<size_t>(stored_size - 2));
            if (unpacked.size() < output_size || unpacked.size() > logical_block_size) {
                throw std::runtime_error("Tamanho descompactado do bloco PFSC inválido");
            }
            std::memcpy(output.data() + output_offset, unpacked.data(), output_size);
        }
    }
    return output;
}

} // namespace ps4::loader
