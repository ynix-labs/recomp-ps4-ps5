#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::pkg {

/// Parser leve e independente para arquivos `param.json` do PlayStation 5 (Prospero OS).
class ParamJsonDocument {
public:
    /// Analisa o conteúdo binário UTF-8 de um arquivo `param.json`.
    static ParamJsonDocument parse(const std::vector<uint8_t>& bytes);

    /// Analisa uma string JSON de `param.json`.
    static ParamJsonDocument parse_string(const std::string& json_text);

    /// Retorna o valor associado à chave (ex.: "titleId" ou "localizedParameters.en-US.titleName").
    std::optional<std::string> get_string(const std::string& key) const;

    /// Retorna o título do jogo considerando `localizedParameters.defaultLanguage` e fallbacks.
    std::optional<std::string> title_name() const;

    /// Retorna o identificador do título (ex.: "PPSA21703").
    std::optional<std::string> title_id() const { return get_string("titleId"); }

    /// Retorna o Content ID do pacote/título.
    std::optional<std::string> content_id() const { return get_string("contentId"); }

    /// Retorna a versão do conteúdo (`contentVersion` ou `masterVersion`).
    std::optional<std::string> content_version() const;

    /// Retorna o mapa completo de chaves achatadas encontradas no JSON.
    const std::unordered_map<std::string, std::string>& entries() const { return entries_; }

private:
    std::unordered_map<std::string, std::string> entries_;
};

} // namespace ps4::pkg
