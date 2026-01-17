#pragma once

#include <cstddef>

namespace memlloc
{
    constexpr std::size_t MAX_SMALL_SIZE = 16 * 1024;
    constexpr std::size_t MIN_ALLIGNMENT = 16;

    constexpr std::size_t SIZE_CLASSES[] = {
        16, 32, 64, 128, 256, 512,
        1024, 2048, 4096, 8192, 16384};

    constexpr std::size_t NUM_SIZE_CLASSES = sizeof(SIZE_CLASSES) / sizeof(SIZE_CLASSES[0]);

    constexpr std::size_t SLAB_SIZE = 1 << 20;

    constexpr std::size_t BATCH_REFILL = 32;

    inline constexpr std::size_t size_class(std::size_t size) noexcept {
        for (std::size_t i = 0; i < NUM_SIZE_CLASSES; ++i) {
            if (size <= SIZE_CLASSES[i]) {
                return i;
            }
        }
        return NUM_SIZE_CLASSES - 1;
    }

    inline constexpr std::size_t size_for_class(std::size_t sc) noexcept {
        return SIZE_CLASSES[sc];
    }
}