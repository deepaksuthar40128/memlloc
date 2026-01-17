#pragma once

#include<cstddef>
#include<cstdint>

#include "memlloc/config.h"
#include<memlloc/freelist.h>
#include<memlloc/allignment.h>

namespace memlloc{
    struct alignas(CACHE_LINE) ThreadCache{
        FreeList lists[NUM_SIZE_CLASSES];
        std::size_t local_bytes;
    };
    
    ThreadCache& thread_cache() noexcept;

    void* tc_alloc(std::size_t size_class) noexcept;

    void tc_free(std::size_t size_class, void* ptr) noexcept;
}