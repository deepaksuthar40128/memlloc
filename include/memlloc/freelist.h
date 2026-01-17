#pragma once
#include <atomic>
#include <cstddef>

namespace memlloc{
    struct FreeNode {
        FreeNode* next;
    };

    class FreeList{
    public:
        FreeList() noexcept;
        void push(void*p)noexcept;
        bool pop(void*& out)noexcept;
    private:
        std::atomic<FreeNode*> head_;
    };


}