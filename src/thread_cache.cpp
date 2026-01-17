#include "memlloc/thread_cache.h"

namespace memlloc{
    thread_local ThreadCache cache = {};

    ThreadCache& thread_cache() noexcept{
        return cache;
    }

    void* tc_alloc(std::size_t size_class) noexcept{
        void* p = nullptr;
        cache.lists[size_class].pop(p);
        return p;
    }

    void tc_free(std::size_t size_class, void* p) noexcept{
        cache.lists[size_class].push(p);
    }
}