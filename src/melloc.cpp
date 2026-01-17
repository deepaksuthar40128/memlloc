#include "memlloc/melloc.h"
#include "memlloc/thread_cache.h"
#include "memlloc/slab.h"
#include "memlloc/config.h"
#include <sys/mman.h>
#include <cassert>

namespace memlloc{
    void* melloc(std::size_t size){
        if(size == 0) size = 1;
        if(size > MAX_SMALL_SIZE){
            void* p = mmap(
                nullptr,
                size,
                PROT_READ | PROT_WRITE,
                MAP_PRIVATE | MAP_ANONYMOUS,
                -1,
                0
            );
            return p == MAP_FAILED ? nullptr : p;
        }

        std::size_t sc = size_class(size);
        void* p = tc_alloc(sc);

        if(!p){
            SlabAllocator::instance().allocate_batch(
                size_for_class(sc),
                thread_cache().lists[sc],
                BATCH_REFILL
            );
            p = tc_alloc(sc);
        }

        return p;
    }

    void mfree(void* p, std::size_t size){
        if(!p) return;

        if(size > MAX_SMALL_SIZE){
            munmap(p, size);
            return;
        }

        std::size_t sc = size_class(size);
        tc_free(sc, p);
    }
}