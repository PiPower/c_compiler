#pragma once

namespace Amd64
{

struct CPU
{
    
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

};