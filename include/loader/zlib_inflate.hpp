#pragma once

#include <cstdint>
#include <vector>

namespace ps4::loader {

/// Descompactador nativo de fluxos Zlib (RFC 1950) e Deflate (RFC 1951).
class ZlibInflate {
public:
    /// Descompacta um fluxo Deflate bruto (sem cabeçalho Zlib).
    static std::vector<uint8_t> decompress_raw(const uint8_t* data, size_t size);

    /// Descompacta um fluxo Zlib completo (cabeçalho CMF/FLG + Deflate).
    static std::vector<uint8_t> decompress_zlib(const uint8_t* data, size_t size);

    /// Descompacta uma imagem PFS em contêiner PFSC.
    static std::vector<uint8_t> decompress_pfsc(const uint8_t* data, size_t size);
};

} // namespace ps4::loader
