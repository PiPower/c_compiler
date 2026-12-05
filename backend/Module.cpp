#include "Module.hpp"
using ComponentLlvmExt = std::variant<std::monostate, Variable, FunctionGraph>;

struct ProcessingState
{
    std::string_view baseFile;
    std::string_view curr;
};


static ComponentLlvmExt parseComponent(ProcessingState* fileState)
{

}


Module loadModule(std::string_view ir)
{
    Module module{};
    ProcessingState ps{ir, ir};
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