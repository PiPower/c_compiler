#include "Module.hpp"
#include "LexerLlvm.hpp"

struct ProcessingState
{
    LexerLlvm lexer;
};


using ComponentLlvmExt = std::variant<std::monostate, Variable, FunctionGraph>;


static ComponentLlvmExt parseComponent(ProcessingState* ps)
{
    TokenIr token = ps->lexer.PeekNextToken();
    if(token.kind == IR::TokenKind::Keyword && 
       std::get<0>(token.spec) == IR::Keyword::Define)
    {
        FunctionGraph Func;

        return Func;
    }
}


Module loadModule(std::string_view ir)
{
    Module module{};
    ProcessingState ps{LexerLlvm{ir}};

    while (true)
    {
        ComponentLlvmExt componentExt = parseComponent(&ps);
        if(componentExt.index() == 0)
        {
            break;
        }

        auto visitorLambda = [&](auto&& component)
        {
            using T = std::decay_t<decltype(component)>;

            if constexpr (!std::is_same_v<T, std::monostate>)
            {
                module.components.emplace_back(std::forward<decltype(component)>(component));
            }
        };

        std::visit(visitorLambda, std::move(componentExt));
    }
    


    return module;
}