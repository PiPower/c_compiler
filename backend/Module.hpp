#pragma once
#include <vector>
#include <variant>
#include <unordered_map>
#include <string_view>
#include "Llvm.hpp"
#include <unordered_set>
#include "../utils/PagedHeap.hpp"
#include "../utils/Logger.hpp"

namespace llvm
{

struct Type
{
    size_t bitSize;
    uint32_t alignment;
    llvm::TypeSpec type;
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
    uint16_t fastMathFlags;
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

union Traits
{
    OpTraits op;
    AllocaTraits alloca;
    MemoryAccessTraits memoryAccess;
    CastTraits cast;
};

struct Instruction
{
    llvm::Opcode opcode;
    std::string_view dest;
    std::string_view src1;
    std::string_view src2;
    Traits trt;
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

struct Attributtes
{
    size_t attrIdx;
    std::unordered_map<std::string_view, std::string_view> values;
    std::unordered_set<std::string_view> opts;
};


struct Module
{
    std::vector<FunctionGraph> functions;
    std::vector<Variable> variables;
    std::vector<Attributtes> attrs;
    std::unordered_map<std::string_view, Type*> types;
    PagedHeap heap;
    std::string_view sourceView;
};

Module* loadModule(std::string_view ir);

}