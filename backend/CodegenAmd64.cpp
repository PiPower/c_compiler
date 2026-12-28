#include "CodegenAmd64.hpp"
#include "CpuAmd64.hpp"

using namespace Amd64;

static void EmitAlloca(
    const llvm::Instruction* alloca,
    Function* func)
{
    uint64_t byteSize = (alloca->trt.alloca.type->bitSize + 7) / 8;
    func->cpu.Alloca(alloca->dest, 
                alloca->trt.alloca.alignment, 
                byteSize);
}

static void EmitInstruction(
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block, 
    Function* func)
{
    switch (instruction->opcode)
    {
    case llvm::Opcode::Alloca: 
        EmitAlloca(instruction, func);
        break;
    
    default:
        break;
    }
}

static void EmitFunction(
    const llvm::FunctionGraph& fg, 
    Amd64::Function* func)
{
    for(const llvm::CodeBlock* block : fg.codeBlocks)
    {
        Amd64::CodeBlock asmBlock{};
        asmBlock.name = block->name;
        asmBlock.instArray = func->alloc->startArray<Amd64::Instruction>(block->instructionCount * 3); // 3 is arbitrary value 
        asmBlock.instructionCount = 0;

        for(size_t i =0; i < block->instructionCount; i++)
        {
            const llvm::Instruction* inst = &block->instArray[i];
            EmitInstruction(inst, &asmBlock, func);
        }

    }
}

AssmBuffer GenerateVirtualAmd64(llvm::Module *module)
{
    AssmBuffer out{};
    out.alloc = std::make_unique<LinearAllocator>(10);
    out.functions.reserve(module->functions.size());

    for(size_t i = 0; i < module->functions.size(); i++)
    {
        out.functions.push_back(std::make_unique<Function>(Function{.alloc = out.alloc}));
        EmitFunction(module->functions[i], out.functions.back().get());
    }

    return out;
}
