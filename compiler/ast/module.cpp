#include "module.h"

#include "declarations.h"
#include "../compiler.h"
#include "../lexer/lexer.h"
#include "../parser/parser.h"
#include "../sema/semaContext.h"
#include "../sema/semanticAnalyzer.h"

namespace ionsl
{
    Module::Module(Compiler& compiler, std::string name, std::filesystem::path path)
        : m_name(name), m_path(path), m_arena(std::make_unique<Arena>()), m_compiler(&compiler)
    {

    }

    Module Module::clone() const
    {
        Module newModule{*m_compiler, m_name, m_path};
        clone(newModule);
        return newModule;
    }

    void Module::clone(Module &newModule) const
    {
        for(const auto* decl : m_declarations)
            newModule.m_declarations.push_back(decl->clone(*newModule.m_arena));
    }

    std::vector<Declaration *> Module::allDeclarations() const
    {
        std::vector<Declaration*> out;
        out.reserve(m_declarations.size() + m_functionInstances.size());
        out.insert(out.end(), m_declarations.begin(), m_declarations.end());
        out.insert(out.end(), m_functionInstances.begin(), m_functionInstances.end());
        return out;
    }

    std::optional<DeclId> Module::findEntryPoint(const std::string &name) const
    {
        const auto symbolId = m_compiler->m_symbolTable.find(name);
        if(!symbolId) return std::nullopt;

        for(const auto* decl : allDeclarations())
            if(decl->name == *symbolId && decl->attributes->find("shader", m_compiler->m_symbolTable) && decl->is<FunctionDecl>())
                return decl->id;

        return std::nullopt;
    }

    std::optional<TypeId> Module::findType(const std::string &name) const
    {
        // FIXME PLEASE
        auto tokens = Lexer::tokenize(name, "");
        Parser parser{tokens, *m_compiler, "", ""};
        auto type = parser.parseType();

        DeclTable declTable{};

        GlobalScope globalScope{*this};

        Module m{*m_compiler, "", ""};
        DeclAllocator d{};
        SemanticAnalyzer analyzer{m, m_compiler->m_symbolTable, m_compiler->m_typeSystem, m_compiler->m_scopeTable, d};
        return analyzer.resolveType(*type, SemaContext{});
    }
}
