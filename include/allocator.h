#pragma once
#include <memory_resource>
#include <map>
#include <vector>
#include <algorithm>
#include <iostream>
#include <cstdlib>

using namespace std;

class FixedMapMemoryResource : public pmr::memory_resource {
private:
    void* fixed_buffer;
    size_t buffer_size;
    size_t current_offset;
    map<void*, size_t> active_blocks;
    map<size_t, vector<void*>> free_blocks;
    bool resource_active;

public:
    FixedMapMemoryResource(void* buffer, size_t size) 
        : fixed_buffer(buffer), buffer_size(size), current_offset(0), resource_active(true) {}

    void* do_allocate(size_t bytes, size_t alignment) override {
        if (!resource_active || bytes == 0) {
            throw bad_alloc();
        }

        for (auto& [size_key, blocks] : free_blocks) {
            if (size_key >= bytes && !blocks.empty()) {
                void* block = blocks.back();
                blocks.pop_back();
                
                if (blocks.empty()) {
                    free_blocks.erase(size_key);
                }
                
                if (size_key > bytes) {
                    free_blocks[size_key - bytes].push_back(static_cast<char*>(block) + bytes);
                }
                
                active_blocks[block] = bytes;
                return block;
            }
        }

        size_t aligned_offset = (current_offset + alignment - 1) & ~(alignment - 1);
        
        if (aligned_offset + bytes > buffer_size) {
            throw bad_alloc();
        }
        
        void* block = static_cast<char*>(fixed_buffer) + aligned_offset;
        active_blocks[block] = bytes;
        current_offset = aligned_offset + bytes;
        
        return block;
    }

    void do_deallocate(void* ptr, size_t, size_t) override {
        if (!ptr) return;

        auto it = active_blocks.find(ptr);
        if (it == active_blocks.end()) {
            return;
        }

        size_t block_size = it->second;
        active_blocks.erase(it);
        free_blocks[block_size].push_back(ptr);
    }

    bool do_is_equal(const pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

    ~FixedMapMemoryResource() {
        resource_active = false;
    }
};