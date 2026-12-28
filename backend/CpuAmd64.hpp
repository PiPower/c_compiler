#pragma once
#include <unordered_map>
#include <string_view>
#include <stdint.h>

namespace Amd64
{

struct Register
{
    uint64_t regId;
    uint8_t bitSize;
};

class CPU
{
public:
    CPU();
    void Alloca(
        std::string_view idx,
        uint32_t alignment,
        uint32_t size);
private:
    struct StackEntry
    {
        uint32_t alignment;
        uint32_t size;
        uint32_t offset;
    };

    std::unordered_map<std::string_view, Register> registerContent;
    std::unordered_map<std::string_view, StackEntry> stackContent;
    uint64_t stackSize; 
};


};