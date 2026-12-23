#pragma once

#include "runtime/cpu_context.hpp"
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace ps4::runtime {

/// Alocador dinâmico de heap virtual dentro da MemorySpace do runtime Orbis OS.
class HeapAllocator {
public:
    static HeapAllocator& instance();

    /// Aloca um bloco alinhado na MemorySpace e retorna seu endereço virtual (0 se falhar).
    uint64_t alloc(MemorySpace& mem, size_t size, size_t align = 16);

    /// Aloca um bloco zerado para `count * elem_size` bytes.
    uint64_t calloc(MemorySpace& mem, size_t count, size_t elem_size);

    /// Redimensiona uma alocação existente preservando os bytes originais.
    uint64_t realloc(MemorySpace& mem, uint64_t old_vaddr, size_t new_size);
    uint64_t realloc_aligned(MemorySpace& mem, uint64_t old_vaddr, size_t new_size, size_t align);

    /// Libera um bloco previamente alocado para reutilização futura.
    void free(uint64_t vaddr);
    bool owns(uint64_t vaddr) const;

    struct Stats {
        size_t system_bytes;
        size_t peak_inuse;
        size_t inuse;
    };
    Stats stats() const;
    void configure(uint64_t begin, uint64_t end);
    void reset_for_tests();

private:
    HeapAllocator() = default;

    struct Block {
        uint64_t vaddr = 0;
        size_t size = 0;
    };

    static constexpr uint64_t kHeapBase = 0x00800000ULL;

    mutable std::mutex mtx_;
    uint64_t heap_base_ = kHeapBase;
    uint64_t heap_end_ = UINT64_MAX;
    uint64_t bump_cursor_ = kHeapBase;
    size_t inuse_ = 0;
    size_t peak_inuse_ = 0;
    std::unordered_map<uint64_t, size_t> allocated_;
    std::vector<Block> free_list_;
};

} // namespace ps4::runtime
