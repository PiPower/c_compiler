#pragma once
#include <vector>
#include <variant>
#include <unordered_map>
#include <string_view>
#include "Llvm.hpp"
#include "../utils/PagedHeap.hpp"
#include "../utils/Logger.hpp"

struct Type
{
    size_t bitSize;
    uint32_t alignment;
    llvm::Type type;
};

struct AllocaTraits
{
    bool inalloca;
    const Type* type;
    size_t elemCount;
    size_t alignment;
    size_t addrSpace;
};

struct OpTraits
{
    const Type* type; 
    bool nuw;
    bool nsw;
};

struct MemoryAccessTraits
{
    const Type* type;
    bool isVolatile;
    size_t alignment;
};

struct CastTraits
{
    const Type* sourceType;
    const Type* destinationType;
    bool nuw;
    bool nsw;
    uint16_t fastMathFlags;
};

struct Op
{
    llvm::Opcode opcode;
    union Traits
    {
        OpTraits op;
        AllocaTraits alloca;
        MemoryAccessTraits memoryAccess;
        CastTraits cast;
    } trt;
    
};

struct Instruction
{
    std::string_view dest;
    std::string_view src1;
    std::string_view src2;
    Op op;
};

struct CodeBlock
{
    std::string_view name;
    size_t instructionCount;
    Instruction* instArray;
};

struct FunctionGraph
{
    llvm::Linkage linkage;
    llvm::PreemptionSpecifier preemptionSpec;
    llvm::Visibility visibility;
    llvm::DLLStorageClass dllStorageClass;
    llvm::CallingConvention callingConvention;
    llvm::ReturnAttribute returnAttribute;
    const Type* returnType;
    std::string_view fnName;
    std::vector<CodeBlock*> codeBlocks;
};

struct Variable
{
    char placeholder;
};

using ComponentLlvm = std::variant<Variable, FunctionGraph>;

struct Module
{
    std::vector<ComponentLlvm> components;
    std::unordered_map<std::string_view, Type*> types;
    PagedHeap heap;
};

Module* loadModule(std::string_view ir);
