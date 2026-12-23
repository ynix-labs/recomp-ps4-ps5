#pragma once

namespace ps4::vfs {

/// Codecs suportados pela camada plugável de descompressão de assets (PS4/PS5).
enum class CompressionCodec {
    None,
    Zlib,
    Lz4,
    OodleKraken
};

} // namespace ps4::vfs
