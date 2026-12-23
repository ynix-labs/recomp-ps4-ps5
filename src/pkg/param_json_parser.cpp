#include "pkg/param_json_parser.hpp"

#include <cctype>
#include <stdexcept>

namespace ps4::pkg {

namespace {

class JsonScanner {
public:
    explicit JsonScanner(const std::string& src) : src_(src) {}

    void parse_root(std::unordered_map<std::string, std::string>& out) {
        skip_ws();
        if (pos_ >= src_.size() || src_[pos_] != '{') {
            throw std::runtime_error("param.json inválido: objeto raiz '{' esperado");
        }
        parse_object("", out);
    }

private:
    const std::string& src_;
    size_t pos_ = 0;

    void skip_ws() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) {
            ++pos_;
        }
    }

    std::string parse_string_token() {
        if (pos_ >= src_.size() || src_[pos_] != '"') {
            throw std::runtime_error("param.json inválido: string esperada");
        }
        ++pos_;
        std::string out;
        while (pos_ < src_.size()) {
            const char ch = src_[pos_++];
            if (ch == '"') {
                return out;
            }
            if (ch == '\\') {
                if (pos_ >= src_.size()) break;
                const char esc = src_[pos_++];
                switch (esc) {
                    case '"':  out.push_back('"');  break;
                    case '\\': out.push_back('\\'); break;
                    case '/':  out.push_back('/');  break;
                    case 'b':  out.push_back('\b'); break;
                    case 'f':  out.push_back('\f'); break;
                    case 'n':  out.push_back('\n'); break;
                    case 'r':  out.push_back('\r'); break;
                    case 't':  out.push_back('\t'); break;
                    default:   out.push_back(esc);  break;
                }
            } else {
                out.push_back(ch);
            }
        }
        throw std::runtime_error("param.json inválido: string não terminada");
    }

    std::string parse_primitive_token() {
        const size_t start = pos_;
        while (pos_ < src_.size()) {
            const char ch = src_[pos_];
            if (ch == ',' || ch == '}' || ch == ']' || std::isspace(static_cast<unsigned char>(ch))) {
                break;
            }
            ++pos_;
        }
        return src_.substr(start, pos_ - start);
    }

    void skip_array() {
        ++pos_; // consome '['
        int depth = 1;
        while (pos_ < src_.size() && depth > 0) {
            const char ch = src_[pos_++];
            if (ch == '"') {
                --pos_;
                (void)parse_string_token();
            } else if (ch == '[') {
                ++depth;
            } else if (ch == ']') {
                --depth;
            }
        }
    }

    void parse_object(const std::string& prefix, std::unordered_map<std::string, std::string>& out) {
        ++pos_; // consome '{'
        skip_ws();
        if (pos_ < src_.size() && src_[pos_] == '}') {
            ++pos_;
            return;
        }
        while (pos_ < src_.size()) {
            skip_ws();
            const std::string key = parse_string_token();
            const std::string full_key = prefix.empty() ? key : (prefix + "." + key);
            skip_ws();
            if (pos_ >= src_.size() || src_[pos_] != ':') {
                throw std::runtime_error("param.json inválido: ':' esperado após chave");
            }
            ++pos_;
            skip_ws();
            if (pos_ >= src_.size()) break;

            const char next = src_[pos_];
            if (next == '{') {
                parse_object(full_key, out);
            } else if (next == '[') {
                skip_array();
            } else if (next == '"') {
                out[full_key] = parse_string_token();
            } else {
                out[full_key] = parse_primitive_token();
            }

            skip_ws();
            if (pos_ < src_.size() && src_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < src_.size() && src_[pos_] == '}') {
                ++pos_;
                return;
            }
            break;
        }
    }
};

} // namespace

ParamJsonDocument ParamJsonDocument::parse(const std::vector<uint8_t>& bytes) {
    const std::string text(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    return parse_string(text);
}

ParamJsonDocument ParamJsonDocument::parse_string(const std::string& json_text) {
    ParamJsonDocument doc;
    JsonScanner scanner(json_text);
    scanner.parse_root(doc.entries_);
    return doc;
}

std::optional<std::string> ParamJsonDocument::get_string(const std::string& key) const {
    const auto it = entries_.find(key);
    if (it == entries_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<std::string> ParamJsonDocument::title_name() const {
    if (const auto lang = get_string("localizedParameters.defaultLanguage")) {
        if (const auto t = get_string("localizedParameters." + *lang + ".titleName")) {
            return t;
        }
    }
    if (const auto t = get_string("localizedParameters.en-US.titleName")) {
        return t;
    }
    for (const auto& [k, v] : entries_) {
        constexpr const char* kSuffix = ".titleName";
        if (k.size() >= 10 && k.compare(k.size() - 10, 10, kSuffix) == 0 && !v.empty()) {
            return v;
        }
    }
    return std::nullopt;
}

std::optional<std::string> ParamJsonDocument::content_version() const {
    if (const auto v = get_string("contentVersion")) {
        return v;
    }
    return get_string("masterVersion");
}

} // namespace ps4::pkg
