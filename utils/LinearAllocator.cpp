#include "LinearAllocator.hpp"
#include "PagedHeap.hpp"
#include <sys/mman.h>
#include <limits>

LinearAllocator::LinearAllocator(uint32_t nrOfPages)
    : growthPages(nrOfPages)
{
}

LinearAllocator::~LinearAllocator()
{
    for (size_t i = 0; i < basePtrs.size(); ++i)
    {
        munmap(basePtrs[i], mappedSizes[i]);
    }
}

bool LinearAllocator::ensureCapacity(uint64_t requiredBytes)
{
    if (!basePtrs.empty() && mappedSizes.back() >= usedBytes &&
        requiredBytes <= mappedSizes.back() - usedBytes)
    {
        return true;
    }
    if (growthPages == 0)
    {
        return false;
    }
    if (requiredBytes > std::numeric_limits<uint64_t>::max() - usedBytes)
    {
        return false;
    }
    const uint64_t requiredEnd = usedBytes + requiredBytes;

    const uint64_t growthBytes = static_cast<uint64_t>(growthPages) * CPU_PAGE_SIZE;
    uint64_t newMappedBytes = basePtrs.empty() ? 0 : mappedSizes.back();

    while (newMappedBytes < requiredEnd)
    {
        if (newMappedBytes > std::numeric_limits<uint64_t>::max() - growthBytes)
        {
            return false;
        }
        newMappedBytes += growthBytes;
    }

    if (basePtrs.empty())
    {
        return allocateChunk(requiredBytes);
    }

    void* mapping = mremap(basePtrs.back(), mappedSizes.back(), newMappedBytes, 0);
    if (mapping == MAP_FAILED || mapping != basePtrs.back())
    {
        return false;
    }
    mappedSizes.back() = newMappedBytes;
    return true;
}

bool LinearAllocator::allocateChunk(uint64_t requiredBytes)
{
    if (growthPages == 0)
    {
        return false;
    }

    const uint64_t growthBytes = static_cast<uint64_t>(growthPages) * CPU_PAGE_SIZE;
    uint64_t chunkSize = growthBytes;
    while (chunkSize < requiredBytes)
    {
        if (chunkSize > std::numeric_limits<uint64_t>::max() - growthBytes)
        {
            return false;
        }
        chunkSize += growthBytes;
    }

    void* mapping = mmap(nullptr, chunkSize, PROT_READ | PROT_WRITE,
                         MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapping == MAP_FAILED)
    {
        return false;
    }

    basePtrs.push_back(static_cast<char*>(mapping));
    mappedSizes.push_back(chunkSize);
    usedBytes = 0;
    return true;
}

void* LinearAllocator::allocateElement(uint64_t size, uint64_t alignment)
{
    if (size == 0 || alignment == 0)
    {
        return nullptr;
    }

    const uint64_t remainder = usedBytes % alignment;
    const uint64_t padding = remainder == 0 ? 0 : alignment - remainder;
    if (usedBytes > std::numeric_limits<uint64_t>::max() - padding ||
        usedBytes + padding > std::numeric_limits<uint64_t>::max() - size)
    {
        return nullptr;
    }
    const uint64_t elementOffset = usedBytes + padding;
    const uint64_t requiredEnd = elementOffset + size;
    if (!ensureCapacity(requiredEnd - usedBytes))
    {
        return nullptr;
    }

    usedBytes = requiredEnd;
    return basePtrs.back() + elementOffset;
}
