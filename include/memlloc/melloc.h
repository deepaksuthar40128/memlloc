#pragma once

#include <cstddef>

namespace memlloc{
    void* melloc(std::size_t size);
    void mfree(void* ptr, std::size_t size);
}