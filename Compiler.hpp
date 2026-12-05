#pragma once
#include "utils/CompilationOpts.hpp"
#include "utils/FileManager.hpp"
#include "frontend/SemanticAnalysis.hpp"

struct Compiler
{
    Compiler(int argc, char* argv[]);
    void Compile();
    void ConstructPathFile();
    std::string GetLlvmFilename(size_t fileIdx);
    int argc;
    char** argv;
    CompilationOpts opts;
    FileManager fileManager;
};
