#pragma once
#include <vector>
#include <variant>
#include <string_view>
#include "Llvm.hpp"
#include "../utils/Logger.hpp"

struct FunctionGraph
{
    llvm::Linkage linkage;
    llvm::PreemptionSpecifier preemptionSpec;
    llvm::Visibility visibility;
    llvm::DLLStorageClass dllStorageClass;
    llvm::CallingConvention callingConvention;
    llvm::ReturnAttribute returnAttribute;
    
};

struct Variable
{

};

using ComponentLlvm = std::variant<Variable, FunctionGraph>;

struct Module
{
    std::vector<ComponentLlvm> components;
};

Module loadModule(std::string_view ir);
