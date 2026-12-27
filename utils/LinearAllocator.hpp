#pragma once
#include <stdint.h>
#include <cstddef>
#include <new>
#include <vector>

class LinearAllocator
{
public:
    LinearAllocator(uint32_t nrOfPages);
    LinearAllocator(const LinearAllocator&) = delete;
    LinearAllocator& operator=(const LinearAllocator&) = delete;
    ~LinearAllocator();

    template <typename Type>
    inline Type* startArray(uint64_t expectedSize)
    {
        if (arrayActive)
        {
            return nullptr;
        }

        const uint64_t remainder = usedBytes % alignof(Type);
        const uint64_t padding = remainder == 0 ? 0 : alignof(Type) - remainder;
        const uint64_t reserveCount = expectedSize == 0 ? 1 : expectedSize;
        if (usedBytes > UINT64_MAX - padding)
        {
            return nullptr;
        }
        if (reserveCount > (UINT64_MAX - usedBytes - padding) / sizeof(Type))
        {
            return nullptr;
        }
        const uint64_t expectedEnd = usedBytes + padding + reserveCount * sizeof(Type);
        if (!ensureCapacity(expectedEnd - usedBytes))
        {
            const uint64_t newChunkSize = reserveCount * sizeof(Type);
            if (!allocateChunk(newChunkSize))
            {
                return nullptr;
            }
        }

        elementSize = sizeof(Type);
        elementAlignment = alignof(Type);
        arrayActive = true;
        void* element = allocateElement(sizeof(Type), alignof(Type));
        if (!element)
        {
            arrayActive = false;
        }
        return element ? new (element) Type : nullptr;
    }

    template <typename Type>
    inline Type* startArrayPreallocated(uint64_t expectedSize)
    {
        if (arrayActive)
        {
            return nullptr;
        }

        const uint64_t remainder = usedBytes % alignof(Type);
        const uint64_t padding = remainder == 0 ? 0 : alignof(Type) - remainder;
        const uint64_t reserveCount = expectedSize == 0 ? 1 : expectedSize;
        if (usedBytes > UINT64_MAX - padding ||
            reserveCount > (UINT64_MAX - usedBytes - padding) / sizeof(Type))
        {
            return nullptr;
        }
        const uint64_t expectedEnd = usedBytes + padding + reserveCount * sizeof(Type);
        if (!ensureCapacity(expectedEnd - usedBytes))
        {
            if (!allocateChunk(reserveCount * sizeof(Type)))
            {
                return nullptr;
            }
        }

        elementSize = sizeof(Type);
        elementAlignment = alignof(Type);
        arrayActive = true;
        void* element = allocateElement(sizeof(Type), alignof(Type));
        if (!element)
        {
            arrayActive = false;
        }
        return element ? new (element) Type : nullptr;
    }

    template <typename Type>
    inline Type* allocNextElem()
    {
        if (!arrayActive || elementSize != sizeof(Type) ||
            elementAlignment != alignof(Type))
        {
            return nullptr;
        }
        void* element = allocateElement(sizeof(Type), alignof(Type));
        return element ? new (element) Type : nullptr;
    }

    inline void endArray()
    {
        arrayActive = false;
    }
private:
    void* allocateElement(uint64_t size, uint64_t alignment);
    bool ensureCapacity(uint64_t requiredBytes);
    bool allocateChunk(uint64_t requiredBytes);
private:
    std::vector<char*> basePtrs;
    std::vector<uint64_t> mappedSizes;
    uint64_t usedBytes = 0;
    uint32_t growthPages;
    uint64_t elementSize = 0;
    uint64_t elementAlignment = 0;
    bool arrayActive = false;
};
