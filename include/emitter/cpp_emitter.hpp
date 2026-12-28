#pragma once

#include "emitter/types/emit_options.hpp"
#include "lifter/x86_lifter.hpp"
#include "loader/binary_loader.hpp"
#include "loader/nid_resolver.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::emitter {

class CppEmitter {
public:
    static std::string emit_function_cpp(
        const lifter::LiftedFunction& fn,
        const std::unordered_map<uint64_t, std::string>& call_targets,
        const std::vector<loader::EarlyGlobalPublication>& early_global_publications = {},
        const std::vector<loader::EarlyCallMove>& early_call_moves = {});

    static void emit_project(
        const loader::Ps4Binary& bin,
        const std::vector<lifter::LiftedFunction>& functions,
        const loader::NidResolver& resolver,
        const std::string& output_dir,
        const EmitOptions& opts = {});
};

} // namespace ps4::emitter
