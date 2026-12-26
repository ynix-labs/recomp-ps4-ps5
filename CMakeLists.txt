cmake_minimum_required(VERSION 3.20)
project(YnixRecompPS4 VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 1. Native PS4 PKG Archive Module
add_library(pkg_archive STATIC
    src/pkg/pkg_archive.cpp
    src/pkg/pfs_image.cpp
    src/pkg/pfs_crypto.cpp
    src/pkg/sfo_parser.cpp
    src/pkg/param_json_parser.cpp
)
target_include_directories(pkg_archive PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 2. Encrypted PAK & VFS Crypto Module
add_library(vfs_pak STATIC
    src/vfs/pak_crypto.cpp
    src/vfs/pak_archive.cpp
    src/vfs/pak_writer.cpp
    src/vfs/decompression_manager.cpp
    src/vfs/hashed_package.cpp
)
target_include_directories(vfs_pak PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 3. Orbis OS HLE Runtime Module
find_package(Vulkan QUIET)

add_library(orbis_runtime STATIC
    src/runtime/cpu_context.cpp
    src/runtime/gcn_shader.cpp
    src/runtime/spirv_emitter.cpp
    src/runtime/pm4_parser.cpp
    src/runtime/graphics_command_bridge.cpp
    src/runtime/gpu_backend.cpp
    src/runtime/audio_backend.cpp
    src/runtime/pad_backend.cpp
    src/runtime/heap_allocator.cpp
    src/runtime/logger.cpp
    src/runtime/sync_manager.cpp
    src/runtime/vfs_device.cpp
    src/runtime/module_manager.cpp
    src/runtime/orbis_hle.cpp
)
target_include_directories(orbis_runtime PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(orbis_runtime PUBLIC vfs_pak)
if(Vulkan_FOUND)
    target_compile_definitions(orbis_runtime PUBLIC PS4_HAS_VULKAN=1)
    target_link_libraries(orbis_runtime PUBLIC Vulkan::Vulkan)
endif()

# 3. Core Static Recompiler Module (Loader + Lifter + Emitter)
add_library(recomp_core STATIC
    src/loader/binary_loader.cpp
    src/loader/nid_resolver.cpp
    src/loader/zlib_inflate.cpp
    src/lifter/x86_lifter.cpp
    src/emitter/cpp_emitter.cpp
)
target_include_directories(recomp_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(recomp_core PUBLIC pkg_archive vfs_pak)

# 4. CLI Executable
add_executable(ps4recomp
    src/cli/main.cpp
    src/cli/report.cpp
)
target_compile_definitions(ps4recomp PRIVATE
    PS4RECOMP_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
target_link_libraries(ps4recomp PRIVATE recomp_core)

# 5. Automated Tests
enable_testing()

add_executable(test_pkg tests/test_pkg.cpp)
target_link_libraries(test_pkg PRIVATE pkg_archive)
add_test(NAME pkg_tests COMMAND test_pkg)

add_executable(test_recomp tests/test_recomp.cpp)
target_link_libraries(test_recomp PRIVATE recomp_core orbis_runtime)
add_test(NAME recomp_tests COMMAND test_recomp)

add_executable(test_runtime_av tests/test_runtime_av.cpp)
target_link_libraries(test_runtime_av PRIVATE orbis_runtime)
add_test(NAME runtime_av_tests COMMAND test_runtime_av)

add_executable(test_vfs_pak tests/test_vfs_pak.cpp)
target_link_libraries(test_vfs_pak PRIVATE orbis_runtime vfs_pak)
add_test(NAME vfs_pak_tests COMMAND test_vfs_pak)

add_executable(test_e2e_pipeline tests/test_e2e_pipeline.cpp)
target_compile_definitions(test_e2e_pipeline PRIVATE
    PS4RECOMP_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
target_link_libraries(test_e2e_pipeline PRIVATE recomp_core orbis_runtime)
add_test(NAME e2e_pipeline_tests COMMAND test_e2e_pipeline)

find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(NAME tools_tests
        COMMAND "${Python3_EXECUTABLE}" -m unittest discover -s "${CMAKE_CURRENT_SOURCE_DIR}/tools/tests" -v)
endif()
