#include "importResolver.h"

#include <filesystem>
#include <fstream>
#include <ranges>

#include "../compiler.h"
#include "../ast/declarations.h"

namespace ionsl
{
    ImportResolver::ImportResolver(Compiler &compiler)
        : m_symbols(compiler.m_symbolTable), m_compiler(compiler)
    {

    }

    // TODO extract into propper file loading with better error handling
    std::optional<std::string> loadFile1(const std::string& path)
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

    std::vector<Module> ImportResolver::resolve(Module& module)
    {
        std::unordered_set<std::filesystem::path> imported;
        std::vector<Module> modules;

        const std::filesystem::path basePath = module.path().parent_path();

        for(const auto decl : module.declarations())
        {
            const auto importDecl = decl->as<ImportDecl>();
            if (!importDecl) continue;

            if (basePath.empty()) return {}; // TODO error

            std::filesystem::path path = basePath;

            for (const auto part : importDecl->pathParts)
            {
                path /= m_symbols.get(part);
            }

            path.replace_extension("ionsl");

            if (imported.contains(path)) continue;

            if (!std::filesystem::exists(path)) return {}; // TODO error

            std::string source = loadFile1(path.string()).value(); // TODO handle error

            ParseDescription parseDesc{};
            parseDesc.name = path.filename().stem().string();
            parseDesc.source = source;
            parseDesc.path = path;

            auto m = m_compiler.parse(parseDesc);
            auto recursiveImports = resolve(m);

            for (auto& importModule : modules)
            {
                if (!imported.contains(importModule.path()))
                {
                    imported.insert(importModule.path());
                    modules.push_back(std::move(importModule));
                }
            }

            modules.push_back(std::move(m));

            imported.insert(path);

        }

        return modules;
    }
}