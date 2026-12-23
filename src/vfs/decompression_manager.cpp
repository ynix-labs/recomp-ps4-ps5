#include "vfs/decompression_manager.hpp"

#include <stdexcept>

namespace ps4::vfs {

namespace {

class PassthroughDecompressor final : public ICodecDecompressor {
public:
    CompressionCodec codec() const override { return CompressionCodec::None; }

    std::vector<uint8_t> decompress(const uint8_t* data,
                                    size_t compressed_size,
                                    size_t /*expected_size*/) const override {
        if (!data || compressed_size == 0) {
            return {};
        }
        return std::vector<uint8_t>(data, data + compressed_size);
    }
};

} // namespace

DecompressionManager::DecompressionManager() {
    reset_for_tests();
}

DecompressionManager& DecompressionManager::instance() {
    static DecompressionManager mgr;
    return mgr;
}

void DecompressionManager::register_codec(std::shared_ptr<ICodecDecompressor> decompressor) {
    if (!decompressor) return;
    codecs_[decompressor->codec()] = std::move(decompressor);
}

bool DecompressionManager::has_codec(CompressionCodec codec) const {
    return codecs_.find(codec) != codecs_.end();
}

CompressionCodec DecompressionManager::detect_codec(const uint8_t* data, size_t size) {
    if (!data || size < 2) {
        return CompressionCodec::None;
    }
    // Oodle Kraken: cabeçalho comum 0x8C 0x06 ou 0xCC 0x06
    if ((data[0] == 0x8Cu || data[0] == 0xCCu) && data[1] == 0x06u) {
        return CompressionCodec::OodleKraken;
    }
    // Zlib: CMF=0x78 com FLG padrão (0x01, 0x5E, 0x9C, 0xDA)
    if (data[0] == 0x78u && (data[1] == 0x01u || data[1] == 0x5Eu || data[1] == 0x9Cu || data[1] == 0xDAu)) {
        return CompressionCodec::Zlib;
    }
    return CompressionCodec::None;
}

std::vector<uint8_t> DecompressionManager::decompress(CompressionCodec codec,
                                                      const uint8_t* data,
                                                      size_t compressed_size,
                                                      size_t expected_size) const {
    const auto it = codecs_.find(codec);
    if (it == codecs_.end() || !it->second) {
        throw std::runtime_error("Codec de descompressão não registrado no DecompressionManager");
    }
    return it->second->decompress(data, compressed_size, expected_size);
}

void DecompressionManager::reset_for_tests() {
    codecs_.clear();
    register_codec(std::make_shared<PassthroughDecompressor>());
}

} // namespace ps4::vfs
