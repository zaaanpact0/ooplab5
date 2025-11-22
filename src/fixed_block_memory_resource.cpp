#include "fixed_block_memory_resource.h"
#include <stdexcept>
#include <cstring>
#include <iostream>

fixed_block_memory_resource::fixed_block_memory_resource(size_t total_size, size_t min_block_size)
    : memory_block(nullptr), block_size(min_block_size), current_offset(0) {
    
    block_count = (total_size + block_size - 1) / block_size;
    block_capacity = block_count;
    
    memory_block = ::operator new(block_count * block_size);
    if (!memory_block) {
        throw std::bad_alloc();
    }
    
    allocated_blocks.resize(block_count, false);
}

fixed_block_memory_resource::~fixed_block_memory_resource() {
    ::operator delete(memory_block);
}

void* fixed_block_memory_resource::do_allocate(size_t bytes, size_t alignment) {
    size_t blocks_needed = calculate_blocks_needed(bytes);
    
    size_t start_index = find_free_blocks(blocks_needed);
    if (start_index == static_cast<size_t>(-1)) {
        throw std::bad_alloc();
    }
    
    mark_blocks_allocated(start_index, blocks_needed);
    
    void* ptr = static_cast<char*>(memory_block) + start_index * block_size;
    return ptr;
}

void fixed_block_memory_resource::do_deallocate(void* p, size_t bytes, size_t alignment) {
    if (!p || !is_pointer_in_range(p)) {
        return;
    }
    
    size_t start_index = get_block_index(p);
    size_t blocks_needed = calculate_blocks_needed(bytes);
    
    mark_blocks_free(start_index, blocks_needed);
}

bool fixed_block_memory_resource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

size_t fixed_block_memory_resource::calculate_blocks_needed(size_t bytes) const {
    return (bytes + block_size - 1) / block_size;
}

size_t fixed_block_memory_resource::find_free_blocks(size_t blocks_needed) const {
    for (size_t i = 0; i <= block_count - blocks_needed; ++i) {
        bool found = true;
        for (size_t j = 0; j < blocks_needed; ++j) {
            if (allocated_blocks[i + j]) {
                found = false;
                break;
            }
        }
        if (found) {
            return i;
        }
    }
    return static_cast<size_t>(-1);
}

void fixed_block_memory_resource::mark_blocks_allocated(size_t start_index, size_t block_count_alloc) {
    for (size_t i = 0; i < block_count_alloc; ++i) {
        allocated_blocks[start_index + i] = true;
    }
}

void fixed_block_memory_resource::mark_blocks_free(size_t start_index, size_t block_count_free) {
    for (size_t i = 0; i < block_count_free; ++i) {
        allocated_blocks[start_index + i] = false;
    }
}

bool fixed_block_memory_resource::is_pointer_in_range(void* p) const {
    return p >= memory_block && p < static_cast<char*>(memory_block) + block_count * block_size;
}

size_t fixed_block_memory_resource::get_block_index(void* p) const {
    return (static_cast<char*>(p) - static_cast<char*>(memory_block)) / block_size;
}