#pragma once

#include "ast/module.h"
#include "ast/decl.h"
#include "ast/scopeTable.h"
#include "ast/symbolTable.h"
#include "ast/typeSystem.h"
#include "codegen/codeGenerator.h"
#include "common/descriptions.h"
#include "ir/irModule.h"
#include "reflection/reflection.h"

namespace ionsl
{
struct ParseDescription
{
    std::string name;
    std::string source;
    std::filesystem::path path{};
};

struct LinkDescription
{
    std::vector<Module*> modules;
    std::vector<EntrypointSpecialization> specializations;
};

class Compiler
{
public:
    Compiler();

    Module parse(const ParseDescription& desc);
    Module link(const LinkDescription& desc);
    Module extract(const Module& module, const std::vector<DeclId> &entryPoints = {});
    IRModule lower(const Module& module);
    refl::ReflectionData reflect(const Module& module);

    template<typename T>
    requires std::is_base_of_v<CodeGenerator, T> && std::is_constructible_v<T, const Module&, const SymbolTable&, const TypeTable&>
    std::string generate(const Module& module)
    {
        return T(module, m_symbolTable, m_typeTable).generate();
    }

    Compiler(const Compiler&) = delete;
    Compiler& operator=(const Compiler&) = delete;

    Compiler(Compiler&&) noexcept = default;
    Compiler& operator=(Compiler&&) noexcept = default;
private:
    friend class Module;
    friend class Parser;
    friend class Extractor;
    friend class ImportResolver;

    SymbolTable m_symbolTable;
    TypeTable m_typeTable;
    ScopeTable m_scopeTable;
    TypeSystem m_typeSystem;
    DeclAllocator m_declAllocator;

    Module m_stdlib{};
};
}
