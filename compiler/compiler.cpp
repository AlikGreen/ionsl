#include "compiler.h"

#include <filesystem>
#include <fstream>

#include "extractor/extractor.h"
#include "ir/lowerer.h"
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "reflection/reflector.h"
#include "sema/globalScope.h"
#include "sema/importResolver.h"
#include "sema/semanticAnalyzer.h"

namespace ionsl
{
    std::optional<std::string> loadFile(const std::string& path)
    {
        std::ifstream file{path, std::ios::in | std::ios::binary};
        if (!file)
            return std::nullopt;

        std::ostringstream buffer;
        buffer << file.rdbuf();

        if (file.bad())
            return std::nullopt;

        return buffer.str();
    }

    Compiler::Compiler()
        : m_typeSystem(m_typeTable, m_symbolTable)
    {
        const auto stdLibSource = loadFile("stdlib.ionsl");
        if (!stdLibSource)
        {
            // TODO print error
            return;
        }

        ParseDescription desc
        {
            "standard library",
            *stdLibSource,
            "stdlib.ionsl"
        };

        m_stdlib = parse(desc);

        for (const auto& log : m_stdlib.diagnostics().logs())
            std::cout << log.formatMessage() << std::endl;
    }

    Module Compiler::parse(const ParseDescription& desc)
    {
        auto tokens = Lexer::tokenize(desc.source, desc.path);
        return Parser::parse(tokens, *this, desc.name, desc.path);
    }

    Module Compiler::link(const LinkDescription &desc)
    {
        if (desc.modules.empty())
            return {}; // TODO error

        Module module{*this, desc.modules.at(0)->name(), desc.modules.at(0)->path()};

        ImportResolver importResolver{*this};

        for(Module* m : desc.modules)
        {
            for (auto& import : importResolver.resolve(*m))
            {
                import.clone(module);
                for (const auto& diag : import.diagnostics().logs())
                    module.diagnostics().add(diag);
            }
        }

        if (!module.diagnostics().logs().empty())
            return module;


        for(const Module* m : desc.modules)
            m->clone(module);

        m_stdlib.clone(module);

        SemanticAnalyzer::analyze(module, m_symbolTable, m_typeSystem, m_scopeTable, m_declAllocator, desc.specializations);

        return module;
    }

    Module Compiler::extract(const Module &module, const std::vector<DeclId> &entryPoints)
    {
        return Extractor(module, *this, entryPoints).extract();
    }

    IRModule Compiler::lower(const Module &module)
    {
        return Lowerer().lower(module);
    }

    refl::ReflectionData Compiler::reflect(const Module &module)
    {
        return Reflector(m_symbolTable, m_typeTable, module).reflect();
    }
}
