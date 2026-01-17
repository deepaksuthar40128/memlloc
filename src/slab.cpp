#include "memlloc/slab.h"
#include "memlloc/config.h"
#include <sys/mman.h>
#include <cassert>

namespace memlloc
{
    SlabAllocator &SlabAllocator::instance()
    {
        static SlabAllocator inst;
        return inst;
    }

    void *SlabAllocator::allocate_slab()
    {
        void *p = mmap(nullptr,
                       SLAB_SIZE,
                       PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS,
                       -1,
                       0);

        assert(p != MAP_FAILED);
        return p;
    }

    void *SlabAllocator::allocate_batch(std::size_t size, FreeList &out, std::size_t count)
    {
        assert(size >= MIN_ALLIGNMENT);

        void *slab = allocate_slab();

        char *p = static_cast<char *>(slab);

        std::size_t n = SLAB_SIZE / size;
        std::size_t used = count < n ? count : n;

        for(std::size_t i=0;i<used;i++){
            out.push(p+i*size);
        }

        return slab;
    }
}