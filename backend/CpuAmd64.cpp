#include "CpuAmd64.hpp"

constexpr uint64_t SYSV_STACK_ALIGNMENT = 16;

Amd64::CPU::CPU(size_t stackSizeHint) 
:
stackSize(0), stackAlignment(0)
{
    if(stackSizeHint != 0)
    {
        stack.reserve(stackSizeHint);
        stackEntries.reserve(stackSizeHint);
    }
}

void Amd64::CPU::BuildStack() 
{
    std::sort(stackEntries.begin(), stackEntries.end(), 
        [](const StackEntry& l, const StackEntry& r)
        {
            return l.mem.alignment > r.mem.alignment;
        });
}

Amd64::CpuLocation Amd64::CPU::GetCpuLocation(std::string_view name)
{
    auto stackIt = stack.find(name);
    if(stackIt == stack.cend())
    {
        return Amd64::MemoryDesc{};
    }

    return stackIt->second.mem;
}

bool Amd64::CPU::Alloca( 
    std::string_view name,
    const MemoryDesc& memDesc)
{
    if(stack.find(name) != stack.cend())
    {
        return false;
    }

    stack[name] = CPU::StackAddr{memDesc, 0};
    stackEntries.push_back(StackEntry{name, memDesc});
    return true;
}