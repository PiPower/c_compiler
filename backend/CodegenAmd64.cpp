#include "CodegenAmd64.hpp"
#include "CpuAmd64.hpp"
#include "UtilsAmd64.hpp"

using namespace Amd64;

static void AddInstruction(
    const Instruction& inst,
    Amd64::CodeBlock* block)
{
    LinearAllocator* alloc = block->parentFn->alloc.get();
    Instruction* currInst;
    if(block->instArray== nullptr)
    {
        block->instArray = alloc->startArray<Amd64::Instruction>(block->instructionCount * 3);
        currInst = block->instArray;
    }
    else
    {
        currInst = alloc->allocNextElem<Amd64::Instruction>();
    }
    block->instructionCount++;
    *currInst = inst;
}

static Operand FetchOperand(
    std::string_view operand,
    Amd64::CodeBlock* block)
{
    char prefix = operand[0];
    switch (prefix)
    {
    case '@':
        /* code */
        break;
    case '%':
        /* code */
        break;
    default:
        return Immidiate{operand};    
    }
    printf("Unsupported Operand \n");
    exit(-1);
}

static void HandleAlloca( 
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block)
{

    MemoryDesc entry = {};
    entry.byteSize = (instruction->trt.alloca.type->bitSize + 7)/ 8;
    entry.alignment = instruction->trt.alloca.alignment == 0 ?
                    instruction->trt.alloca.type->alignment :
                    instruction->trt.alloca.alignment;
    entry.type = instruction->trt.alloca.type;

    block->parentFn->cpu.Alloca(instruction->dest, entry);
}

static void HandleStore( 
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block)
{
    Opcode op = Amd64::MOV;
    Operand src = FetchOperand(instruction->src1, block);

    if(instruction->dest[0] == '%')
    {
        CpuLocation loc = block->parentFn->cpu.GetCpuLocation(instruction->dest);
        if(std::holds_alternative<MemoryDesc>(loc))
        {
            MemoryDesc mem = std::get<1>(loc);
            OpSize opsize = toOpsSize(mem.byteSize);
            Operand dst = StackDesc{instruction->dest, mem};

            Instruction movInst;
            movInst.opcode = op;
            movInst.opsize = opsize;
            movInst.left = src;
            movInst.right = dst;

            AddInstruction(movInst, block);
        }
        else
        {

        }
    }
}

static void EmitInstruction(
    const llvm::Instruction* instruction,
    Amd64::CodeBlock* block)
{
    switch (instruction->opcode)
    {
    case llvm::Opcode::Alloca: HandleAlloca(instruction, block); break;    
    case llvm::Opcode::Store: HandleStore(instruction, block); break;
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
        asmBlock.instArray = nullptr; 
        asmBlock.instructionCount = 0;
        asmBlock.parentFn = func;

        for(size_t i =0; i < block->instructionCount; i++)
        {
            const llvm::Instruction* inst = &block->instArray[i];
            EmitInstruction(inst, &asmBlock);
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
