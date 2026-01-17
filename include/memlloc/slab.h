#pragma once
#include <cstddef>

#include "freelist.h"

namespace memlloc
{
    class SlabAllocator
    {
    public:
        static SlabAllocator &instance();
        void *allocate_batch(std::size_t size_class, FreeList &out, std::size_t count);

    private:
        SlabAllocator() = default;
        SlabAllocator(const SlabAllocator &) = delete;
        SlabAllocator &operator=(const SlabAllocator &) = delete;
        void *allocate_slab();
    };
}
