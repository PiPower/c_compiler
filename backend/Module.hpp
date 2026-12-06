#pragma once
#include <vector>
#include <variant>
#include <string_view>
struct FunctionGraph
{
    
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