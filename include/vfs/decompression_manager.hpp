#pragma once

#include "vfs/enums/compression_codec.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace ps4::vfs {

/// Interface para decodificadores plugáveis de fluxo comprimido (Zlib, LZ4, Oodle/Kraken, etc.).
class ICodecDecompressor {
public:
    virtual ~ICodecDecompressor() = default;

    /// Retorna o codec atendido por esta implementação.
    virtual CompressionCodec codec() const = 0;

    /// Descomprime o buffer de entrada para o buffer de saída.
    virtual std::vector<uint8_t> decompress(const uint8_t* data,
                                            size_t compressed_size,
                                            size_t expected_size) const = 0;
};

/// Gerenciador plugável de codecs de descompressão para streaming e VFS.
class DecompressionManager {
public:
    static DecompressionManager& instance();

    /// Registra ou substitui um decodificador para o codec informado.
    void register_codec(std::shared_ptr<ICodecDecompressor> decompressor);

    /// Verifica se há um decodificador registrado para o codec.
    bool has_codec(CompressionCodec codec) const;

    /// Detecta heuristicamente o codec pelo cabeçalho mágico dos dados.
    static CompressionCodec detect_codec(const uint8_t* data, size_t size);

    /// Executa a descompressão usando o decodificador registrado para o codec.
    std::vector<uint8_t> decompress(CompressionCodec codec,
                                    const uint8_t* data,
                                    size_t compressed_size,
                                    size_t expected_size = 0) const;

    /// Restaura apenas o decodificador padrão (`None`) para testes.
    void reset_for_tests();

private:
    DecompressionManager();

    struct CodecHash {
        size_t operator()(CompressionCodec c) const noexcept {
            return static_cast<size_t>(c);
        }
    };

    std::unordered_map<CompressionCodec, std::shared_ptr<ICodecDecompressor>, CodecHash> codecs_;
};

} // namespace ps4::vfs
