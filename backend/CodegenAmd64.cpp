#include "CodegenAmd64.hpp"
#include "CpuAmd64.hpp"

using namespace Amd64;


static void HandleAlloca( 
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block, 
    Function* func)
{
    MemoryDesc entry = {};
    entry.byteSize = (instruction->trt.alloca.type->bitSize + 7)/ 8;
    entry.alignment = instruction->trt.alloca.alignment == 0 ?
                    instruction->trt.alloca.type->alignment :
                    instruction->trt.alloca.alignment;
    entry.type = instruction->trt.alloca.type;

    func->cpu.Alloca(instruction->dest, entry);
}

static void HandleStore( 
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block, 
    Function* func)
{

}

static void EmitInstruction(
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block, 
    Function* func)
{
    switch (instruction->opcode)
    {
    case llvm::Opcode::Alloca: HandleAlloca(instruction, block, func); break;    
    case llvm::Opcode::Store: HandleStore(instruction, block, func); break;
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
