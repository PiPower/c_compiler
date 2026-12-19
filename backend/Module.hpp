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
    uint32_t size;
    uint32_t alignment;
    llvm::Type type;
};


struct Instruction
{
    std::string_view dest;
    std::string_view src1;
    std::string_view src2;
    llvm::Opcode opcode;
};

struct CodeBlock
{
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
