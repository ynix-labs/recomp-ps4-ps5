#include "runtime/heap_allocator.hpp"

#include <algorithm>

namespace ps4::runtime {

HeapAllocator& HeapAllocator::instance() {
    static HeapAllocator heap;
    return heap;
}

uint64_t HeapAllocator::alloc(MemorySpace& mem, size_t size, size_t align) {
    if (size == 0) size = 1;
    if (align == 0) align = 16;
    if ((align & (align - 1)) != 0) return 0;

    std::lock_guard<std::mutex> lk(mtx_);

    // Reutiliza bloco livre com tamanho suficiente (first-fit)
    for (size_t i = 0; i < free_list_.size(); ++i) {
        if (free_list_[i].size >= size && (free_list_[i].vaddr % align) == 0) {
            const uint64_t addr = free_list_[i].vaddr;
            const size_t blk_sz = free_list_[i].size;
            free_list_.erase(free_list_.begin() + static_cast<std::ptrdiff_t>(i));
            allocated_[addr] = blk_sz;
            inuse_ += blk_sz;
            peak_inuse_ = std::max(peak_inuse_, inuse_);
            return addr;
        }
    }

    const uint64_t aligned = (bump_cursor_ + align - 1) & ~(static_cast<uint64_t>(align) - 1);
    const uint64_t heap_limit = mem.base() + mem.size() - 0x00100000ULL; // Reserva 1 MiB para pilha
    if (aligned > std::min(heap_limit, heap_end_) || size > std::min(heap_limit, heap_end_) - aligned) {
        return 0;
    }

    bump_cursor_ = aligned + size;
    allocated_[aligned] = size;
    inuse_ += size;
    peak_inuse_ = std::max(peak_inuse_, inuse_);
    return aligned;
}

uint64_t HeapAllocator::calloc(MemorySpace& mem, size_t count, size_t elem_size) {
    const size_t total = count * elem_size;
    const uint64_t addr = alloc(mem, total, 16);
    if (addr != 0 && total > 0) {
        std::vector<uint8_t> zeros(total, 0);
        mem.write_bytes(addr, zeros.data(), total);
    }
    return addr;
}

uint64_t HeapAllocator::realloc(MemorySpace& mem, uint64_t old_vaddr, size_t new_size) {
    if (old_vaddr == 0) {
        return alloc(mem, new_size, 16);
    }
    if (new_size == 0) {
        free(old_vaddr);
        return 0;
    }

    size_t old_size = 0;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        auto it = allocated_.find(old_vaddr);
        if (it == allocated_.end()) {
            return 0;
        }
        old_size = it->second;
    }

    if (new_size <= old_size) {
        return old_vaddr;
    }

    const uint64_t next = alloc(mem, new_size, 16);
    if (next == 0) return 0;

    std::vector<uint8_t> tmp(old_size);
    mem.read_bytes(old_vaddr, tmp.data(), old_size);
    mem.write_bytes(next, tmp.data(), old_size);
    free(old_vaddr);
    return next;
}

uint64_t HeapAllocator::realloc_aligned(MemorySpace& mem, uint64_t old_vaddr, size_t new_size, size_t align) {
    if (align == 0 || (align & (align - 1)) != 0) return 0;
    if (old_vaddr == 0) return alloc(mem, new_size, align);
    if (new_size == 0) { free(old_vaddr); return 0; }

    size_t old_size = 0;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        const auto it = allocated_.find(old_vaddr);
        if (it == allocated_.end()) return 0;
        old_size = it->second;
    }
    if (new_size <= old_size && (old_vaddr % align) == 0) return old_vaddr;

    const uint64_t next = alloc(mem, new_size, align);
    if (next == 0) return 0;
    const size_t copy_size = std::min(old_size, new_size);
    if (copy_size != 0) {
        std::vector<uint8_t> tmp(copy_size);
        mem.read_bytes(old_vaddr, tmp.data(), copy_size);
        mem.write_bytes(next, tmp.data(), copy_size);
    }
    free(old_vaddr);
    return next;
}

void HeapAllocator::free(uint64_t vaddr) {
    if (vaddr == 0) return;
    std::lock_guard<std::mutex> lk(mtx_);
    auto it = allocated_.find(vaddr);
    if (it != allocated_.end()) {
        inuse_ -= it->second;
        free_list_.push_back(Block{vaddr, it->second});
        allocated_.erase(it);
    }
}

bool HeapAllocator::owns(uint64_t vaddr) const {
    std::lock_guard<std::mutex> lk(mtx_);
    return allocated_.find(vaddr) != allocated_.end();
}

HeapAllocator::Stats HeapAllocator::stats() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return {static_cast<size_t>(bump_cursor_ - heap_base_), peak_inuse_, inuse_};
}

void HeapAllocator::configure(uint64_t begin, uint64_t end) {
    std::lock_guard<std::mutex> lk(mtx_);
    heap_base_ = bump_cursor_ = begin;
    heap_end_ = end;
    inuse_ = peak_inuse_ = 0;
    allocated_.clear();
    free_list_.clear();
}

void HeapAllocator::reset_for_tests() {
    std::lock_guard<std::mutex> lk(mtx_);
    heap_base_ = bump_cursor_ = kHeapBase;
    heap_end_ = UINT64_MAX;
    inuse_ = 0;
    peak_inuse_ = 0;
    allocated_.clear();
    free_list_.clear();
}

} // namespace ps4::runtime
