#ifndef FIXED_BLOCK_MEMORY_RESOURCE_H
#define FIXED_BLOCK_MEMORY_RESOURCE_H

#include <memory_resource>
#include <vector>
#include <cstddef>

class fixed_block_memory_resource : public std::pmr::memory_resource {
private:
    void* memory_block;
    size_t block_size;
    size_t current_offset;
    std::vector<bool> allocated_blocks;
    size_t block_count;
    size_t block_capacity;

public:
    fixed_block_memory_resource(size_t total_size, size_t min_block_size = 64);
    ~fixed_block_memory_resource();

    fixed_block_memory_resource(const fixed_block_memory_resource&) = delete;
    fixed_block_memory_resource& operator=(const fixed_block_memory_resource&) = delete;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

private:
    size_t calculate_blocks_needed(size_t bytes) const;
    size_t find_free_blocks(size_t blocks_needed) const;
    void mark_blocks_allocated(size_t start_index, size_t block_count);
    void mark_blocks_free(size_t start_index, size_t block_count);
    bool is_pointer_in_range(void* p) const;
    size_t get_block_index(void* p) const;
};

#endif