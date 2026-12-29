#pragma once
#include <unordered_map>
#include <string_view>
#include <stdint.h>
#include "Llvm.hpp"
#include <variant>
#include <vector>
namespace Amd64
{

struct MemoryDesc
{
    uint32_t alignment;
    uint32_t byteSize;
    const llvm::Type* type;
};

struct Register
{
    uint64_t regId;
    uint8_t bitSize;
};

struct StackDesc
{
    std::string_view name;
    MemoryDesc mem;
};

struct Immidiate
{
    std::string_view value;
};

typedef std::variant<Register, StackDesc, Immidiate> Operand;
typedef std::variant<Register, MemoryDesc> CpuLocation;

class CPU
{
public:
    CPU(size_t stackSizeHint = 0);
    bool Alloca(
        std::string_view name,
        const MemoryDesc& memDesc);

    void BuildStack();
    CpuLocation GetCpuLocation(std::string_view name);
private:

    struct StackAddr
    {
        MemoryDesc mem;
        uint32_t offset;
    };

    struct StackEntry
    {
        std::string_view name;
        MemoryDesc mem;
    };


    std::unordered_map<std::string_view, Register> registers;
    std::unordered_map<std::string_view, StackAddr> stack;
    std::vector<StackEntry> stackEntries;
    uint64_t stackSize; 
    uint64_t stackAlignment; 
};


};