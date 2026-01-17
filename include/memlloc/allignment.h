#pragma once

#include <cstddef>
#include <cstdint>

namespace memlloc
{
    constexpr std::size_t CACHE_LINE = 64;

    inline constexpr std::size_t align_up(std::size_t x, std::size_t a) noexcept
    {
        return (x + a - 1) & ~(a - 1);
    }

    inline void* align_ptr(void*p,std::size_t a) noexcept{
        auto v = reinterpret_cast<std::uintptr_t>(p);
        v = (v+a-1)&~(a-1);
        return reinterpret_cast<void*>(v);
    }
}