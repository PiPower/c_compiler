#include "CpuAmd64.hpp"
#include <memory>
#include "../utils/LinearAllocator.hpp"
namespace Amd64
{

struct Register
{
    uint64_t regId;
    uint8_t bitSize;
};

struct Operand
{
    Register vReg;
};

struct Instruction
{
    Opcode opcode;
    Operand left;
    Operand right;
};

struct CodeBlock
{
    std::string_view name;
    size_t instructionCount;
    Instruction* instArray;
};

struct Function
{
    std::string_view name;
    size_t blockCount;
    CodeBlock* blockArray;
};

struct AssmBuffer
{
    std::unique_ptr<LinearAllocator> alloc;
    std::vector<std::unique_ptr<Function>> functions;
};


};