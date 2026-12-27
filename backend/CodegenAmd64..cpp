#include "CodegenAmd64.hpp"
using namespace Amd64;

static void EmitFunction(const FunctionGraph& fg, Amd64::Function* func)
{

}

AssmBuffer GenerateVirtualAmd64(Module *module)
{
    AssmBuffer out{};
    out.alloc = std::make_unique<LinearAllocator>(10);
    out.functions.reserve(module->functions.size());

    for(size_t i = 0; i < module->functions.size(); i++)
    {
        out.functions.push_back(std::make_unique<Function>());
        EmitFunction(module->functions[i], out.functions.back().get());
    }

    return out;
}
