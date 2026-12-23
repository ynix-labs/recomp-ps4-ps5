#include "emitter/cpp_emitter.hpp"
#include "lifter/x86_lifter.hpp"
#include "loader/binary_loader.hpp"
#include "loader/nid_resolver.hpp"
#include "pkg/pkg_archive.hpp"
#include "pkg/sfo_parser.hpp"
#include "vfs/pak_archive.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

void print_usage() {
    std::cout << "ps4recomp v0.3.0 - PS4 PKG, Encrypted PAK & ELF64 Static Recompiler\n"
              << "Usage:\n"
              << "  ps4recomp --pkg-info <file.pkg>\n"
              << "  ps4recomp --pkg-extract <output_dir> <file.pkg>\n"
              << "  ps4recomp --pkg-recomp <file.pkg> -o <output_dir>\n"
              << "  ps4recomp --pak-pack <input_dir> <out.pak> --key <passphrase>\n"
              << "  ps4recomp --pak-unpack <in.pak> <output_dir> --key <passphrase>\n"
              << "  ps4recomp --inspect <input.elf|eboot.bin>\n"
              << "  ps4recomp <input.elf|eboot.bin> -o <output_dir>\n";
}

int handle_pkg_info(const std::string& pkg_path) {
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
        const auto pfs = pkg.open_pfs();
        std::cout << "  PFS Files      : " << pfs.entries().size() << "\n";
        for (const auto& pe : pfs.entries()) {
            std::cout << "    [PFS] " << pe.path << (pe.is_directory ? " <DIR>" : "")
                      << " (" << pe.size << " bytes)\n";
        }
    }
    return 0;
}

int handle_pkg_extract(const std::string& out_dir, const std::string& pkg_path) {
    const auto pkg = ps4::pkg::PkgArchive::open(pkg_path);
    const size_t extracted = pkg.extract_all(out_dir);
    std::cout << "[PKG] Extracted " << extracted << " entries to: " << out_dir << "\n";
    return 0;
}

int recompile_binary(const ps4::loader::Ps4Binary& bin,
                     const std::string& output_dir,
                     bool inspect_only) {
    const ps4::loader::NidResolver resolver;

    std::cout << "[Loader] File       : " << bin.source_path << "\n"
              << "  Format     : " << (bin.is_self ? "PS4 SELF" : "ELF64") << "\n"
              << "  ELF Type   : 0x" << std::hex << bin.elf_type << std::dec << "\n"
              << "  Entry Point: 0x" << std::hex << bin.entry_point << std::dec << "\n"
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

    if (inspect_only) {
        return 0;
    }

    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
    if (functions.empty()) {
        throw std::runtime_error("No executable functions discovered at entry point");
    }

    std::cout << "[Lifter] Discovered " << functions.size() << " function(s)\n";
    ps4::emitter::CppEmitter::emit_project(bin, functions, resolver, output_dir);
    std::cout << "[Emitter] Recompiled C++20 project written to: " << output_dir << "\n";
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
        if (first == "-h" || first == "--help") {
            print_usage();
            return 0;
        }
        if (first == "--pkg-info" && argc >= 3) {
            return handle_pkg_info(argv[2]);
        }
        if (first == "--pkg-extract" && argc >= 4) {
            return handle_pkg_extract(argv[2], argv[3]);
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
        bool inspect_only = false;
        std::string input_path;
        std::string output_dir = "recompiled_out";

        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--pkg-recomp") {
                pkg_recomp = true;
            } else if (arg == "--inspect") {
                inspect_only = true;
            } else if (arg == "-o" && i + 1 < argc) {
                output_dir = argv[++i];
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
                const auto pfs = pkg.open_pfs();
                const auto* pe = pfs.find_file("/eboot.bin");
                if (!pe) {
                    throw std::runtime_error("eboot.bin not found inside PKG PFS image");
                }
                eboot_bytes = pfs.read_file(*pe);
            } else {
                throw std::runtime_error("eboot.bin not found inside PKG (CNT or unencrypted PFS)");
            }
            const auto bin = ps4::loader::BinaryLoader::load_from_bytes(
                eboot_bytes, pkg.path() + "::eboot.bin");
            return recompile_binary(bin, output_dir, inspect_only);
        }

        const auto bin = ps4::loader::BinaryLoader::load_from_file(input_path);
        return recompile_binary(bin, output_dir, inspect_only);
    } catch (const std::exception& ex) {
        std::cerr << "[Error] " << ex.what() << "\n";
        return 1;
    }
}
