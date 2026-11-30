#pragma once
#include <unordered_set>

#include "../ast/module.h"
#include "../ast/symbolTable.h"

namespace ionsl
{
class ImportResolver
{
public:
    explicit ImportResolver(Compiler& compiler);
    std::vector<Module> resolve(Module& module);
private:
    SymbolTable& m_symbols;
    Compiler& m_compiler;
};
}
