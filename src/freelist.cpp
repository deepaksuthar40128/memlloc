#include "memlloc/freelist.h"

namespace memlloc
{
    FreeList::FreeList() noexcept : head_(nullptr) {}

    void FreeList::push(void *p) noexcept
    {
        auto *node = static_cast<FreeNode *>(p);
        FreeNode *old;

        do
        {
            old = head_.load(std::memory_order_relaxed);
            node->next = old;
        } while (!head_.compare_exchange_weak(
            old,
            node,
            std::memory_order_release,
            std::memory_order_relaxed));
    }

    bool FreeList::pop(void *&out) noexcept
    {
        FreeNode *old;
        do
        {
            old = head_.load(std::memory_order_acquire);
            if (!old)
                return false;
        } while (!head_.compare_exchange_weak(
            old,
            old->next,
            std::memory_order_acquire,
            std::memory_order_relaxed));

        out = old;
        return true;
    }
}