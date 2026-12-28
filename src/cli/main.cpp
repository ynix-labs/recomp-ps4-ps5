#include "emitter/cpp_emitter.hpp"
#include "report.hpp"
#include "lifter/x86_lifter.hpp"
#include "loader/binary_loader.hpp"
#include "loader/nid_resolver.hpp"
#include "loader/zlib_inflate.hpp"
#include "loader/module_exports.hpp"
#include "loader/module_linker.hpp"
#include "pkg/param_json_parser.hpp"
#include "pkg/pkg_archive.hpp"
#include "pkg/sfo_parser.hpp"
#include "vfs/pak_archive.hpp"
#include "vfs/pak_writer.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstring>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

const ps4::pkg::PfsFileEntry* find_named_file(const ps4::pkg::PfsImage& pfs, const std::string& name) {
    for (const auto& entry : pfs.entries()) {
        if (!entry.is_directory && fs::path(entry.path).filename().string() == name) {
            return &entry;
        }
    }
    return nullptr;
}

void print_usage() {
    std::cout << "ps4recomp v0.5.0 - PS4 & PS5 (PKG / Directory / ELF64) Static Recompiler\n"
              << "Usage:\n"
              << "  ps4recomp --pkg-info <file.pkg> [--passcode <32_chars> | --ekpfs <64_hex>]\n"
              << "  ps4recomp --pkg-extract <output_dir> <file.pkg> [--passcode <32_chars> | --ekpfs <64_hex>]\n"
              << "  ps4recomp --pfs-extract <pfs_file> <output_dir> [--content-id <id> --passcode <32_chars> | --ekpfs <64_hex>]\n"
              << "  ps4recomp --pkg-recomp <file.pkg> -o <output_dir> [--passcode <32_chars> | --ekpfs <64_hex>] [--name <App>] [--pack-assets <dir>] [--build-exe]\n"
              << "  ps4recomp --dir-info <game_dir>\n"
              << "  ps4recomp --dir-recomp <game_dir> -o <output_dir> [--name <App>] [--pack-assets <dir>] [--build-exe]\n"
              << "  ps4recomp --pak-pack <input_dir> <out.pak> --key <passphrase>\n"
              << "  ps4recomp --pak-unpack <in.pak> <output_dir> --key <passphrase>\n"
              << "  ps4recomp --inspect <input.elf|eboot.bin|game_dir>\n"
              << "  ps4recomp --module-report <input> <module.prx>\n"
              << "  ps4recomp --relocations-at <input.elf|eboot.bin> <hex-address>\n"
              << "  ps4recomp <input> --module <module.prx> -o <output_dir>\n"
              << "  ps4recomp --coverage <input.elf|eboot.bin|game_dir>\n"
              << "  ps4recomp --preflight <input.elf|eboot.bin> <hex-address>\n"
              << "  ps4recomp --report-json <input.elf|eboot.bin>\n"
              << "  ps4recomp <input.elf|eboot.bin|game_dir> -o <output_dir> [--name <App>] [--pack-assets <dir>] [--build-exe] [--seed <hex-address>]... [--publish-before-call <callsite> <target> <global> <register>]... [--move-call-before <original-callsite> <target> <before-callsite>]...\n";
}

uint64_t parse_guest_address(std::string address) {
    if (address.starts_with("0x") || address.starts_with("0X")) address.erase(0, 2);
    uint64_t value = 0;
    const auto parsed = std::from_chars(address.data(), address.data() + address.size(), value, 16);
    if (address.empty() || parsed.ec != std::errc{} || parsed.ptr != address.data() + address.size())
        throw std::runtime_error("Invalid hexadecimal guest entry point");
    return value;
}

void append_entry_points(ps4::loader::Ps4Binary& bin, const std::vector<uint64_t>& extra) {
    for (const uint64_t address : extra) {
        if (address == 0) throw std::runtime_error("Guest entry point cannot be zero");
        if (std::find(bin.additional_entry_points.begin(), bin.additional_entry_points.end(), address) ==
            bin.additional_entry_points.end()) bin.additional_entry_points.push_back(address);
    }
}

void append_early_global_publications(
    ps4::loader::Ps4Binary& bin,
    const std::vector<ps4::loader::EarlyGlobalPublication>& publications) {
    for (const auto& publication : publications) {
        const auto existing = std::find_if(bin.early_global_publications.begin(),
            bin.early_global_publications.end(), [&](const auto& current) {
                return current.call_site == publication.call_site;
            });
        if (existing == bin.early_global_publications.end())
            bin.early_global_publications.push_back(publication);
    }
}

std::vector<uint8_t> read_file_bytes_raw(const fs::path& p) {
    std::ifstream ifs(p, std::ios::binary | std::ios::ate);
    if (!ifs) {
        throw std::runtime_error("Failed to open file: " + p.string());
    }
    const auto sz = static_cast<size_t>(ifs.tellg());
    std::vector<uint8_t> out(sz);
    ifs.seekg(0, std::ios::beg);
    if (sz > 0 && !ifs.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(sz))) {
        throw std::runtime_error("Failed to read file: " + p.string());
    }
    return out;
}

int handle_dir_info(const std::string& dir_path) {
    const fs::path root(dir_path);
    if (!fs::exists(root) || !fs::is_directory(root)) {
        throw std::runtime_error("Game directory not found: " + dir_path);
    }
    const fs::path param_json = root / "sce_sys" / "param.json";
    const fs::path param_sfo_sys = root / "sce_sys" / "param.sfo";
    const fs::path param_sfo_root = root / "param.sfo";
    const fs::path eboot = root / "eboot.bin";

    std::cout << "[DIR] Root        : " << root.string() << "\n";
    if (fs::exists(param_json)) {
        const auto doc = ps4::pkg::ParamJsonDocument::parse(read_file_bytes_raw(param_json));
        std::cout << "  Platform       : PS5 (Prospero OS)\n";
        if (auto t = doc.title_name())      std::cout << "  Title          : " << *t << "\n";
        if (auto tid = doc.title_id())      std::cout << "  Title ID       : " << *tid << "\n";
        if (auto cid = doc.content_id())    std::cout << "  Content ID     : " << *cid << "\n";
        if (auto ver = doc.content_version()) std::cout << "  Version        : " << *ver << "\n";
    } else if (fs::exists(param_sfo_sys) || fs::exists(param_sfo_root)) {
        const fs::path& sfo_path = fs::exists(param_sfo_sys) ? param_sfo_sys : param_sfo_root;
        const auto sfo = ps4::pkg::SfoDocument::parse(read_file_bytes_raw(sfo_path));
        std::cout << "  Platform       : PS4 (Orbis OS)\n";
        if (auto t = sfo.get_string("TITLE"))    std::cout << "  Title          : " << *t << "\n";
        if (auto tid = sfo.get_string("TITLE_ID")) std::cout << "  Title ID       : " << *tid << "\n";
        if (auto ver = sfo.get_string("APP_VER"))  std::cout << "  App Version    : " << *ver << "\n";
    } else {
        std::cout << "  Platform       : Unknown (no param.json or param.sfo found)\n";
    }
    std::cout << "  eboot.bin      : "
              << (fs::exists(eboot) ? (std::to_string(fs::file_size(eboot)) + " bytes") : "missing") << "\n";
    return 0;
}

ps4::vfs::Key256 build_exe_pak_key(const std::string& project_name) {
    static constexpr uint8_t kMask[32] = {
        0xA3,0x19,0x7E,0x44,0x91,0xC2,0x0F,0x58,0x3B,0xE6,0x27,0x8D,0x12,0x6A,0xF4,0x99,
        0x51,0x8C,0x3E,0xD5,0x70,0x2B,0xA8,0x61,0x9E,0x04,0x4D,0xB7,0xC9,0x32,0x85,0x1F
    };
    const auto derived = ps4::vfs::derive_key(project_name);
    ps4::vfs::Key256 key{};
    for (size_t i = 0; i < 32; ++i) {
        key[i] = derived[i] ^ kMask[i];
    }
    return key;
}

std::array<uint8_t, 32> parse_ekpfs_hex(const std::string& hex) {
    if (hex.size() != 64) {
        throw std::runtime_error("EKPFS must contain exactly 64 hexadecimal characters");
    }
    std::array<uint8_t, 32> key{};
    for (size_t i = 0; i < key.size(); ++i) {
        unsigned int value = 0;
        const char* begin = hex.data() + i * 2;
        const auto parsed = std::from_chars(begin, begin + 2, value, 16);
        if (parsed.ec != std::errc{} || parsed.ptr != begin + 2 || value > 0xFF) {
            throw std::runtime_error("EKPFS contains a non-hexadecimal byte");
        }
        key[i] = static_cast<uint8_t>(value);
    }
    return key;
}

int handle_pkg_info(const std::string& pkg_path,
                    const std::string& passcode,
                    const std::optional<std::array<uint8_t, 32>>& ekpfs) {
    const auto pkg = ps4::pkg::PkgArchive::open(pkg_path);
    const auto& h = pkg.header();
    std::cout << "[PKG] File       : " << pkg.path() << "\n"
              << "  Content ID     : " << h.content_id << "\n"
              << "  Content Type   : 0x" << std::hex << h.content_type << std::dec << "\n"
              << "  DRM Type       : 0x" << std::hex << h.drm_type << std::dec << "\n"
              << "  File Count     : " << h.file_count << "\n"
              << "  Entries        : " << pkg.entries().size() << "\n";

    if (const auto* sfo_entry = pkg.find_entry_by_id(0x1000)) {
        if (!sfo_entry->is_encrypted()) {
            const auto sfo = ps4::pkg::SfoDocument::parse(pkg.read_entry(*sfo_entry));
            if (auto title = sfo.get_string("TITLE"))       std::cout << "  Title          : " << *title << "\n";
            if (auto tid   = sfo.get_string("TITLE_ID"))    std::cout << "  Title ID       : " << *tid << "\n";
            if (auto ver   = sfo.get_string("APP_VER"))     std::cout << "  App Version    : " << *ver << "\n";
        }
    }

    for (const auto& e : pkg.entries()) {
        std::cout << "    [0x" << std::hex << e.id << std::dec << "] "
                  << e.resolved_name << " (" << e.size << " bytes"
                  << (e.is_encrypted() ? ", encrypted" : "") << ")\n";
    }
    if (pkg.find_pfs_offset().has_value()) {
        const auto pfs = pkg.open_pfs(passcode, ekpfs);
        std::cout << "  PFS Files      : " << pfs.entries().size() << "\n";
        if (pfs.is_encrypted() && !pfs.keys_valid()) {
            std::cout << "  PFS Status     : Encrypted (provide the correct --passcode or --ekpfs <64_hex>)\n";
            if (!pfs.key_diagnostic().empty()) {
                std::cout << "  PFS Diagnostic : " << pfs.key_diagnostic() << "\n";
            }
        }
        for (const auto& pe : pfs.entries()) {
            std::cout << "    [PFS] " << pe.path << (pe.is_directory ? " <DIR>" : "")
                      << " (" << pe.size << " bytes)\n";
        }
    }
    return 0;
}

int handle_pkg_extract(const std::string& out_dir,
                       const std::string& pkg_path,
                       const std::string& passcode,
                       const std::optional<std::array<uint8_t, 32>>& ekpfs) {
    const auto pkg = ps4::pkg::PkgArchive::open(pkg_path);
    const size_t extracted = pkg.extract_all(out_dir);
    std::cout << "[PKG] Extracted " << extracted << " entries to: " << out_dir << "\n";
    if (pkg.find_pfs_offset().has_value()) {
        const auto pfs = pkg.open_pfs(passcode, ekpfs);
        size_t pfs_count = 0;
        for (const auto& pe : pfs.entries()) {
            std::string rel = pe.path;
            while (!rel.empty() && rel.front() == '/') rel.erase(rel.begin());
            if (rel.empty()) continue;
            const fs::path dst = fs::path(out_dir) / rel;
            if (pe.is_directory) {
                fs::create_directories(dst);
                continue;
            }
            if (dst.has_parent_path()) fs::create_directories(dst.parent_path());
            const auto data = pfs.read_file(pe);
            std::ofstream ofs(dst, std::ios::binary);
            if (!ofs) throw std::runtime_error("Failed to write PFS file: " + dst.string());
            if (!data.empty()) {
                ofs.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
            }
            pfs_count++;
            if (fs::path(rel).filename() == "pfs_image.dat" && data.size() >= 4 &&
                std::memcmp(data.data(), "PFSC", 4) == 0) {
                const auto inner_bytes = ps4::loader::ZlibInflate::decompress_pfsc(
                    data.data(), data.size());
                const auto inner_pfs = ps4::pkg::PfsImage::open_from_bytes(inner_bytes, ekpfs);
                if (inner_pfs.is_encrypted() && !inner_pfs.keys_valid()) {
                    throw std::runtime_error("Inner PFS is encrypted: " + inner_pfs.key_diagnostic());
                }
                const size_t inner_count = inner_pfs.extract_all(dst.parent_path());
                std::cout << "[PFS] Extracted " << inner_count
                          << " nested game files to: " << dst.parent_path().string() << "\n";
            }
        }
        std::cout << "[PFS] Extracted " << pfs_count << " game files to: " << out_dir << "\n";
    }
    return 0;
}

int recompile_binary(const ps4::loader::Ps4Binary& bin,
                     const std::string& output_dir,
                     const std::string& project_name,
                     const std::string& pack_assets_dir,
                     bool build_exe,
                     bool inspect_only,
                     bool coverage_only) {
    const ps4::loader::NidResolver resolver;

    std::cout << "[Loader] File       : " << bin.source_path << "\n"
              << "  Format     : " << (bin.is_self ? "PS4 SELF" : "ELF64") << "\n"
              << "  ELF Type   : 0x" << std::hex << bin.elf_type << std::dec << "\n"
              << "  Entry Point: 0x" << std::hex << bin.entry_point << std::dec << "\n"
              << "  DT_INIT    : 0x" << std::hex << bin.init_function << std::dec << "\n"
              << "  Segments   : " << bin.segments.size() << "\n"
              << "  Symbols    : " << bin.symbols.size() << "\n"
              << "  Relocations: " << bin.relocations.size() << "\n";

    for (const auto& dep : bin.dynamic_info.needed_modules) {
        std::cout << "    [PRX/Needed] " << dep << "\n";
    }

    for (size_t i = 0; i < bin.segments.size(); ++i) {
        const auto& seg = bin.segments[i];
        std::cout << "    Seg[" << i << "] vaddr=0x" << std::hex << seg.vaddr
                  << " memsz=0x" << seg.memsz << std::dec
                  << " flags=" << (seg.is_readable() ? "R" : "-")
                  << (seg.is_writable() ? "W" : "-")
                  << (seg.is_executable() ? "X" : "-") << "\n";
    }

    for (const auto& sym : bin.symbols) {
        if (auto resolved = resolver.resolve_symbol(sym.name)) {
            std::cout << "    [Orbis NID] " << sym.name << " -> "
                      << resolved->module_name << "::" << resolved->symbol_name << "\n";
        }
    }

    if (coverage_only) {
        const auto cov = ps4::lifter::X86Lifter::analyze_coverage(bin, resolver);
        std::cout << "[Coverage] Functions     : " << cov.function_count << "\n"
                  << "  Total Insns   : " << cov.total_insns << "\n"
                  << "  Decoded Insns : " << cov.decoded_insns
                  << " (" << cov.insn_coverage_percent() << "%)\n"
                  << "  Unknown Insns : " << cov.unknown_insns << "\n"
                  << "  Imported NIDs : " << cov.resolved_nids << "/" << cov.imported_symbols << " resolved\n";
        std::cout << "  Import Context: " << cov.imports_with_context << "/" << cov.imported_symbols << " IDs parsed\n";
        if (!cov.nid_contexts.empty()) {
            std::cout << "  Pending NIDs by context (module/library):\n";
            const size_t count = std::min<size_t>(8, cov.nid_contexts.size());
            for (size_t i = 0; i < count; ++i) {
                const auto& context = cov.nid_contexts[i];
                if (context.unresolved == 0) continue;
                std::cout << "    " << static_cast<unsigned>(context.module_index) << "/"
                          << static_cast<unsigned>(context.library_index);
                if (!context.module_name.empty() || !context.library_name.empty()) {
                    std::cout << " [" << (context.module_name.empty() ? "?" : context.module_name) << "/"
                              << (context.library_name.empty() ? "?" : context.library_name) << "]";
                }
                std::cout << " : " << context.unresolved
                          << " pending, " << context.resolved << "/" << context.imports << " resolved\n";
            }
        }
        if (!cov.unknown_opcode_counts.empty()) {
            std::cout << "  Unknown opcode bytes (top 16):\n";
            const size_t count = std::min<size_t>(16, cov.unknown_opcode_counts.size());
            for (size_t i = 0; i < count; ++i) {
                const auto [opcode, occurrences] = cov.unknown_opcode_counts[i];
                const double percent = cov.unknown_insns == 0 ? 0.0 :
                    100.0 * static_cast<double>(occurrences) / static_cast<double>(cov.unknown_insns);
                std::cout << "    0x" << std::hex << std::uppercase << static_cast<unsigned>(opcode)
                          << std::dec << std::nouppercase << " : " << occurrences << " ("
                          << percent << "% of unknown)\n";
            }
        }
        if (!cov.unknown_ff_extensions.empty()) {
            std::cout << "  Unknown 0xFF ModRM extensions:\n";
            for (const auto& [extension, occurrences] : cov.unknown_ff_extensions) {
                std::cout << "    /" << static_cast<unsigned>(extension) << " : " << occurrences << "\n";
            }
        }
        if (!cov.unknown_66_next_bytes.empty()) {
            std::cout << "  Unknown bytes following 0x66 (top 16):\n";
            const size_t count = std::min<size_t>(16, cov.unknown_66_next_bytes.size());
            for (size_t i = 0; i < count; ++i) {
                const auto [opcode, occurrences] = cov.unknown_66_next_bytes[i];
                std::cout << "    0x" << std::hex << std::uppercase << static_cast<unsigned>(opcode)
                          << std::dec << std::nouppercase << " : " << occurrences << "\n";
            }
        }
        if (!cov.unknown_0f_next_bytes.empty()) {
            std::cout << "  Unknown bytes following 0x0F (top 16):\n";
            const size_t count = std::min<size_t>(16, cov.unknown_0f_next_bytes.size());
            for (size_t i = 0; i < count; ++i) {
                const auto [opcode, occurrences] = cov.unknown_0f_next_bytes[i];
                std::cout << "    0x" << std::hex << std::uppercase << static_cast<unsigned>(opcode)
                          << std::dec << std::nouppercase << " : " << occurrences << "\n";
            }
        }
        if (!cov.unknown_0f38_next_bytes.empty()) {
            std::cout << "  Unknown bytes following 0x0F 0x38 (top 16):\n";
            const size_t count = std::min<size_t>(16, cov.unknown_0f38_next_bytes.size());
            for (size_t i = 0; i < count; ++i) {
                const auto [opcode, occurrences] = cov.unknown_0f38_next_bytes[i];
                std::cout << "    0x" << std::hex << std::uppercase << static_cast<unsigned>(opcode)
                          << std::dec << std::nouppercase << " : " << occurrences << "\n";
            }
        }
        if (!cov.unknown_48_next_bytes.empty()) {
            std::cout << "  Unknown bytes following 0x48 (top 16):\n";
            const size_t count = std::min<size_t>(16, cov.unknown_48_next_bytes.size());
            for (size_t i = 0; i < count; ++i) {
                const auto [opcode, occurrences] = cov.unknown_48_next_bytes[i];
                std::cout << "    0x" << std::hex << std::uppercase << static_cast<unsigned>(opcode)
                          << std::dec << std::nouppercase << " : " << occurrences << "\n";
            }
        }
        if (!cov.unknown_48_83_extensions.empty()) {
            std::cout << "  Unknown 0x48 0x83 ModRM extensions:\n";
            for (const auto& [extension, occurrences] : cov.unknown_48_83_extensions) {
                std::cout << "    /" << static_cast<unsigned>(extension) << " : " << occurrences << "\n";
            }
        }
        for (const auto& miss : cov.missing_nids) {
            std::cout << "    [Missing NID] " << miss << "\n";
        }
        return 0;
    }

    if (inspect_only) {
        return 0;
    }

    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
    if (functions.empty()) {
        throw std::runtime_error("No executable functions discovered at entry point");
    }

    std::cout << "[Lifter] Discovered " << functions.size() << " function(s)\n";

    ps4::emitter::EmitOptions opts;
    opts.project_name = project_name;
#ifdef PS4RECOMP_SOURCE_DIR
    opts.recomp_root = PS4RECOMP_SOURCE_DIR;
#endif
    ps4::emitter::CppEmitter::emit_project(bin, functions, resolver, output_dir, opts);
    std::cout << "[Emitter] Recompiled C++20 project written to: " << output_dir << "\n";

    if (!pack_assets_dir.empty()) {
        const auto pak_path = (fs::path(output_dir) / "data.pak").string();
        const auto key = build_exe_pak_key(opts.project_name);
        ps4::vfs::PakWriter::pack_directory(pack_assets_dir, pak_path, key);
        std::cout << "[PAK] Packed & encrypted assets into: " << pak_path << "\n";
    }

    if (build_exe) {
        const fs::path out_p(output_dir);
        const fs::path build_p = out_p / "build";
        const std::string cfg_cmd = "cmake -S \"" + out_p.string() + "\" -B \"" + build_p.string() +
                                    "\" -G \"MinGW Makefiles\" -DCMAKE_CXX_COMPILER=g++";
        if (std::system(cfg_cmd.c_str()) != 0) {
            throw std::runtime_error("CMake configure failed for emitted project");
        }
        const std::string bld_cmd = "cmake --build \"" + build_p.string() + "\"";
        if (std::system(bld_cmd.c_str()) != 0) {
            throw std::runtime_error("CMake build failed for emitted project");
        }
        const fs::path built_exe = build_p / (opts.project_name + ".exe");
        if (fs::exists(built_exe)) {
            std::cout << "[Build] Native executable ready: " << built_exe.string() << "\n";
        }
    }
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    try {
        const std::string first = argv[1];
        std::vector<uint64_t> extra_entry_points;
        std::vector<ps4::loader::EarlyGlobalPublication> early_global_publications;
        std::vector<ps4::loader::EarlyCallMove> early_call_moves;
        for (int i = 1; i < argc; ++i) {
            if (std::string(argv[i]) == "--seed") {
                if (i + 1 >= argc) throw std::runtime_error("--seed requires a hexadecimal guest address");
                extra_entry_points.push_back(parse_guest_address(argv[++i]));
            } else if (std::string(argv[i]) == "--publish-before-call") {
                if (i + 4 >= argc)
                    throw std::runtime_error("--publish-before-call requires callsite, target, global and register");
                const uint64_t call_site = parse_guest_address(argv[++i]);
                const uint64_t target_address = parse_guest_address(argv[++i]);
                const uint64_t global_address = parse_guest_address(argv[++i]);
                const uint64_t source_register = parse_guest_address(argv[++i]);
                if (source_register >= 16)
                    throw std::runtime_error("--publish-before-call register must be in [0, 15]");
                early_global_publications.push_back({call_site, target_address, global_address,
                    static_cast<uint8_t>(source_register)});
            } else if (std::string(argv[i]) == "--move-call-before") {
                if (i + 3 >= argc)
                    throw std::runtime_error("--move-call-before requires original callsite, target and destination callsite");
                early_call_moves.push_back({parse_guest_address(argv[++i]),
                    parse_guest_address(argv[++i]), parse_guest_address(argv[++i])});
            }
        }
        if (first == "-h" || first == "--help") {
            print_usage();
            return 0;
        }
        if (first == "--module-report") {
            if (argc != 4) { print_usage(); return 1; }
            const auto consumer = ps4::loader::BinaryLoader::load_from_file(argv[2]);
            const auto module = ps4::loader::BinaryLoader::load_from_file(argv[3]);
            const auto matches = ps4::loader::find_module_export_candidates(consumer, module);
            for (const auto& [index, name] : consumer.dynamic_info.import_module_names)
                std::cout << "[ImportModule] " << unsigned(index) << " " << name << "\n";
            size_t ambiguous = 0;
            for (const auto& match : matches) {
                if (match.ambiguous) ++ambiguous;
                std::cout << "[Candidate] " << match.import_name << " -> 0x"
                          << std::hex << match.export_address << std::dec
                          << (match.ambiguous ? " ambiguous" : "") << "\n";
                const auto symbol = std::find_if(consumer.symbols.begin(), consumer.symbols.end(),
                    [&](const auto& s) { return s.is_imported && s.name == match.import_name; });
                if (symbol != consumer.symbols.end()) {
                    std::cout << "[CandidateContext] " << match.import_name
                              << " has_context=" << symbol->has_import_context;
                    if (symbol->has_import_context) {
                        const auto mod = consumer.dynamic_info.import_module_names.find(symbol->import_module_index);
                        std::cout << " module=" << (mod == consumer.dynamic_info.import_module_names.end() ? "unknown" : mod->second);
                    }
                    bool relocated = false;
                    for (const auto& rel : consumer.relocations)
                        if (rel.symbol_name == match.import_name) { relocated = true; break; }
                    std::cout << " relocated=" << relocated << "\n";
                }
            }
            std::cout << "[Module] candidates=" << matches.size() << " ambiguous=" << ambiguous << "\n";
            return 0;
        }
        if (first == "--relocations-at") {
            if (argc != 4) { print_usage(); return 1; }
            const auto bin = ps4::loader::BinaryLoader::load_from_file(argv[2]);
            const uint64_t address = parse_guest_address(argv[3]);
            const auto bytes = bin.read_vaddr(address, 8);
            std::cout << "[Address] 0x" << std::hex << address << " [Bytes]";
            for (uint8_t byte : bytes) std::cout << " " << static_cast<unsigned>(byte);
            std::cout << std::dec << "\n";
            size_t found = 0;
            for (const auto& relocation : bin.relocations) {
                if (relocation.offset < address || relocation.offset >= address + 8) continue;
                ++found;
                std::cout << "[Relocation] offset=0x" << std::hex << relocation.offset
                          << " type=0x" << relocation.type << " addend=0x"
                          << static_cast<uint64_t>(relocation.addend) << std::dec
                          << " symbol=" << relocation.symbol_name
                          << " sce_dynamic=" << (relocation.sce_dynamic ? "true" : "false") << "\n";
            }
            if (!found) std::cout << "[Relocation] none in the 8-byte range\n";
            return 0;
        }
        if (first == "--locate") {
            if (argc != 4) { print_usage(); return 1; }
            std::string address = argv[3];
            if (address.starts_with("0x") || address.starts_with("0X")) address.erase(0, 2);
            uint64_t va = 0;
            const auto parsed = std::from_chars(address.data(), address.data() + address.size(), va, 16);
            if (address.empty() || parsed.ec != std::errc{} || parsed.ptr != address.data() + address.size())
                throw std::runtime_error("Invalid hexadecimal address");
            print_function_location(ps4::loader::BinaryLoader::load_from_file(argv[2]), va);
            return 0;
        }
        if (first == "--report-json") {
            if (argc != 3) { print_usage(); return 1; }
            const auto bin = ps4::loader::BinaryLoader::load_from_file(argv[2]);
            print_report_json(bin);
            return 0;
        }
        if (first == "--preflight") {
            if (argc != 4) { print_usage(); return 1; }
            std::string address = argv[3];
            if (address.starts_with("0x") || address.starts_with("0X")) address.erase(0, 2);
            uint64_t va = 0;
            const auto parsed = std::from_chars(address.data(), address.data() + address.size(), va, 16);
            if (address.empty() || parsed.ec != std::errc{} || parsed.ptr != address.data() + address.size())
                throw std::runtime_error("Invalid hexadecimal address");
            const auto bin = ps4::loader::BinaryLoader::load_from_file(argv[2]);
            const auto* seg = bin.find_segment_for_vaddr(va);
            if (!seg || !seg->is_executable() || va - seg->vaddr >= seg->data.size())
                throw std::runtime_error("Address is outside file-backed executable code");
            const size_t offset = static_cast<size_t>(va - seg->vaddr);
            const auto result = ps4::lifter::X86Lifter::preflight_function(
                seg->data.data() + offset, seg->data.size() - offset, va);
            using Status = ps4::lifter::PreflightStatus;
            std::cout << "[Preflight] " << (result.status == Status::Decoded ? "decoded" :
                result.status == Status::UnknownInstruction ? "unknown" : "incomplete")
                << " instructions=" << result.instruction_count << " address=0x"
                << std::hex << result.address << std::dec << "\n";
            if (result.status == Status::UnknownInstruction) {
                const size_t pos = static_cast<size_t>(result.address - seg->vaddr);
                std::cout << "[Bytes]";
                for (size_t i = pos; i < seg->data.size() && i - pos < 8; ++i)
                    std::cout << " " << std::hex << static_cast<unsigned>(seg->data[i]);
                std::cout << std::dec << "\n";
            }
            return result.status == Status::Decoded ? 0 : result.status == Status::UnknownInstruction ? 2 : 3;
        }
        std::string passcode(32, '0');
        std::optional<std::array<uint8_t, 32>> ekpfs;
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--passcode") {
                if (i + 1 >= argc) {
                    throw std::runtime_error("--passcode requires a 32-character value");
                }
                passcode = argv[i + 1];
                ++i;
            } else if (arg == "--ekpfs") {
                if (i + 1 >= argc) {
                    throw std::runtime_error("--ekpfs requires a 64-character hexadecimal value");
                }
                ekpfs = parse_ekpfs_hex(argv[i + 1]);
                ++i;
            }
        }
        const bool pkg_command = first == "--pkg-info" || first == "--pkg-extract" ||
            first == "--pfs-extract" ||
            std::find_if(argv + 1, argv + argc, [](const char* arg) {
                return std::string(arg) == "--pkg-recomp";
            }) != argv + argc;
        if (pkg_command && passcode.size() != 32) {
            throw std::runtime_error("--passcode must contain exactly 32 characters");
        }
        if (first == "--pkg-info" && argc >= 3) {
            return handle_pkg_info(argv[2], passcode, ekpfs);
        }
        if (first == "--dir-info" && argc >= 3) {
            return handle_dir_info(argv[2]);
        }
        if (first == "--pkg-extract" && argc >= 4) {
            return handle_pkg_extract(argv[2], argv[3], passcode, ekpfs);
        }
        if (first == "--pfs-extract" && argc >= 4) {
            std::string content_id;
            for (int i = 4; i < argc; ++i) {
                if (std::string(argv[i]) == "--content-id" && i + 1 < argc) {
                    content_id = argv[++i];
                }
            }
            if (!ekpfs && !content_id.empty()) {
                if (passcode.size() != 32) {
                    throw std::runtime_error("--passcode must contain exactly 32 characters");
                }
                ekpfs = ps4::pkg::PfsCrypto::derive_ekpfs(content_id, passcode);
            }
            const auto pfs = ps4::pkg::PfsImage::open_from_file(argv[2], 0, ekpfs);
            if (pfs.is_encrypted() && !pfs.keys_valid()) {
                throw std::runtime_error("PFS is encrypted: " + pfs.key_diagnostic());
            }
            const size_t count = pfs.extract_all(argv[3]);
            std::cout << "[PFS] Extracted " << count << " game files to: " << argv[3] << "\n";
            return 0;
        }
        if (first == "--pak-pack" && argc >= 6 && std::string(argv[4]) == "--key") {
            const auto key = ps4::vfs::derive_key(argv[5]);
            ps4::vfs::PakWriter::pack_directory(argv[2], argv[3], key);
            std::cout << "[PAK] Packed & encrypted directory into: " << argv[3] << "\n";
            return 0;
        }
        if (first == "--pak-unpack" && argc >= 6 && std::string(argv[4]) == "--key") {
            const auto key = ps4::vfs::derive_key(argv[5]);
            const auto pak = ps4::vfs::PakArchive::open(argv[2], key);
            const size_t n = pak.unpack_all(argv[3], key);
            std::cout << "[PAK] Decrypted & unpacked " << n << " files to: " << argv[3] << "\n";
            return 0;
        }

        bool pkg_recomp = false;
        bool dir_recomp = false;
        bool inspect_only = false;
        bool coverage_only = false;
        bool build_exe = false;
        std::string input_path;
        std::string output_dir = "recompiled_out";
        std::string project_name = "RecompiledPs4App";
        std::string pack_assets_dir;
        std::string module_path;

        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--pkg-recomp") {
                pkg_recomp = true;
            } else if (arg == "--dir-recomp") {
                dir_recomp = true;
            } else if (arg == "--inspect") {
                inspect_only = true;
            } else if (arg == "--coverage") {
                coverage_only = true;
            } else if (arg == "--module" && i + 1 < argc) {
                module_path = argv[++i];
            } else if (arg == "--build-exe") {
                build_exe = true;
            } else if (arg == "-o" && i + 1 < argc) {
                output_dir = argv[++i];
            } else if (arg == "--name" && i + 1 < argc) {
                project_name = argv[++i];
            } else if (arg == "--pack-assets" && i + 1 < argc) {
                pack_assets_dir = argv[++i];
            } else if (arg == "--seed" && i + 1 < argc) {
                ++i;
            } else if (arg == "--publish-before-call" && i + 4 < argc) {
                i += 4;
            } else if (arg == "--move-call-before" && i + 3 < argc) {
                i += 3;
            } else if ((arg == "--passcode" || arg == "--ekpfs") && i + 1 < argc) {
                ++i;
            } else if (input_path.empty()) {
                input_path = arg;
            }
        }

        if (input_path.empty()) {
            print_usage();
            return 1;
        }

        if (pkg_recomp) {
            const auto pkg = ps4::pkg::PkgArchive::open(input_path);
            std::vector<uint8_t> eboot_bytes;
            if (const auto* eboot = pkg.find_entry_by_name("eboot.bin")) {
                if (eboot->is_encrypted()) {
                    throw std::runtime_error("eboot.bin inside PKG is encrypted");
                }
                eboot_bytes = pkg.read_entry(*eboot);
            } else if (pkg.find_pfs_offset().has_value()) {
                const auto pfs = pkg.open_pfs(passcode, ekpfs);
                const auto* pe = find_named_file(pfs, "eboot.bin");
                if (pe) {
                    eboot_bytes = pfs.read_file(*pe);
                } else if (const auto* pfsc = find_named_file(pfs, "pfs_image.dat")) {
                    const auto packed = pfs.read_file(*pfsc);
                    const auto inner_bytes = ps4::loader::ZlibInflate::decompress_pfsc(
                        packed.data(), packed.size());
                    const auto inner_pfs = ps4::pkg::PfsImage::open_from_bytes(inner_bytes, ekpfs);
                    const auto* inner_eboot = find_named_file(inner_pfs, "eboot.bin");
                    if (!inner_eboot) {
                        throw std::runtime_error("eboot.bin not found in PFSC inner PFS");
                    }
                    eboot_bytes = inner_pfs.read_file(*inner_eboot);
                } else {
                    throw std::runtime_error("eboot.bin or pfs_image.dat not found inside PKG PFS image");
                }
            } else {
                throw std::runtime_error("eboot.bin not found inside PKG (CNT or unencrypted PFS)");
            }
            auto bin = ps4::loader::BinaryLoader::load_from_bytes(
                eboot_bytes, pkg.path() + "::eboot.bin");
            append_entry_points(bin, extra_entry_points);
            append_early_global_publications(bin, early_global_publications);
            bin.early_call_moves.insert(bin.early_call_moves.end(), early_call_moves.begin(), early_call_moves.end());
            return recompile_binary(bin, output_dir, project_name, pack_assets_dir, build_exe, inspect_only, coverage_only);
        }

        if (dir_recomp || fs::is_directory(input_path)) {
            const fs::path root(input_path);
            const fs::path eboot = root / "eboot.bin";
            if (!fs::exists(eboot)) {
                throw std::runtime_error("eboot.bin not found in game directory: " + input_path);
            }
            if (pack_assets_dir.empty()) {
                pack_assets_dir = root.string();
            }
            auto bin = ps4::loader::BinaryLoader::load_from_file(eboot.string());
            append_entry_points(bin, extra_entry_points);
            append_early_global_publications(bin, early_global_publications);
            bin.early_call_moves.insert(bin.early_call_moves.end(), early_call_moves.begin(), early_call_moves.end());
            return recompile_binary(bin, output_dir, project_name, pack_assets_dir, build_exe, inspect_only, coverage_only);
        }

        auto bin = ps4::loader::BinaryLoader::load_from_file(input_path);
        append_entry_points(bin, extra_entry_points);
        append_early_global_publications(bin, early_global_publications);
        bin.early_call_moves.insert(bin.early_call_moves.end(), early_call_moves.begin(), early_call_moves.end());
        if (!module_path.empty()) {
            auto module = ps4::loader::BinaryLoader::load_from_file(module_path);
            const ps4::loader::NidResolver resolver;
            std::cout << "[Module] Linked "
                      << ps4::loader::link_static_module(bin, std::move(module), &resolver)
                      << " imports; exports with HLE handlers stay HLE-bound\n";
        }
        return recompile_binary(bin, output_dir, project_name, pack_assets_dir, build_exe, inspect_only, coverage_only);
    } catch (const std::exception& ex) {
        std::cerr << "[Error] " << ex.what() << "\n";
        return 1;
    }
}
