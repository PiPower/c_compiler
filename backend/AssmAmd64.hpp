#pragma once
#include <memory>
#include "CpuAmd64.hpp"
#include "../utils/LinearAllocator.hpp"
namespace Amd64
{

enum Opcode : uint16_t
{
    // Data movement
    MOV, MOVABS, MOVSX, MOVSXD, MOVZX, LEA, XCHG, BSWAP, CMOV,

    // Stack operations
    PUSH, POP, PUSHF, POPF,

    // Arithmetic
    ADD, ADC, SUB, SBB, INC, DEC, MUL, IMUL, DIV, IDIV, NEG, CMP, TEST,

    // Logical operations
    AND, OR, XOR, NOT,

    // Bitwise shifts and rotations
    SHL, SHR, SAR, SAL, ROL, ROR, RCL, RCR,

    // Conditional jumps
    JE, JNE, JZ, JNZ, JA, JAE, JB, JBE, JG, JGE, JL, JLE,
    JC, JNC, JO, JNO, JS, JNS, JP, JNP,

    // Control flow
    JMP, CALL, RET, RETF, SYSCALL, SYSRET, INT, INT3, UD2,

    // Conditional operations
    SETE, SETNE, SETZ, SETNZ, SETA, SETAE, SETB, SETBE,
    SETG, SETGE, SETL, SETLE,

    // Unknown / invalid
    UNKNOWN
};

enum OpSize
{
    BYTE = 1,
    WORD = 2,
    DWORD = 4,
    QWORD = 8,
};

enum RegisterId
{
    // 64-bit
    RAX, RCX, RDX, RBX,
    RSP, RBP, RSI, RDI,
    R8, R9, R10, R11,
    R12, R13, R14, R15,

    REG_UNKNOWN
};

struct Instruction
{
    Opcode opcode;
    OpSize opsize;
    Operand left;
    Operand right;
};

struct Function;
struct CodeBlock
{
    std::string_view name;
    size_t instructionCount;
    Instruction* instArray;
    Function* parentFn;
};

struct Function
{
    std::string_view name;
    size_t blockCount;
    CodeBlock* blockArray;
    std::shared_ptr<LinearAllocator> alloc;
    CPU cpu;
};

struct AssmBuffer
{
    std::shared_ptr<LinearAllocator> alloc;
    std::vector<std::unique_ptr<Function>> functions;
};


};