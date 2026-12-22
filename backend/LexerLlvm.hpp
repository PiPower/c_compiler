#pragma once
#include "LlvmIR.hpp"
#include "Llvm.hpp"
#include <unordered_map>
#include <queue>
using TokenSpec = std::variant<IR::Keyword, llvm::Opcode>;
struct TokenIr
{
    IR::TokenKind kind;
    TokenSpec spec;
    std::string_view tokenView;
    uint32_t line;
    uint32_t offset;
};

class LexerLlvm
{
public:
    LexerLlvm(std::string_view baseFile);
    void Putback(TokenIr token);
    TokenIr GetNextToken();
    TokenIr PeekNextToken();
    bool IsNextToken(IR::TokenKind kind);
    bool ConsumeToken(IR::TokenKind kind);
    TokenIr FetchToken(IR::TokenKind kind);
private:
    TokenIr Identifier();
    TokenIr KeywordToken();
    TokenIr Constant();
    TokenIr ConstatnFloat();
    bool IsAlpha(const char &c);
    bool IsDigit(const char c);
    bool IsHorizontalWhiteSpace(char C);
    bool IsVerticalWhiteSpace(char C);
private:
    TokenIr GetNextTokenInternal();
private:
    TokenIr tmp;
    std::string_view baseFile;
    size_t curr;
    uint32_t currLine;
    uint32_t offset;
    std::unordered_map<std::string_view, IR::Keyword> keywords; 
    std::unordered_map<std::string_view, llvm::Opcode> opcodes; 
    std::queue<TokenIr> putback;
};
