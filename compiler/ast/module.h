#pragma once

#include <memory>
#include <optional>
#include <filesystem>

#include "decl.h"
#include "type.h"

#include "../common/arena.h"
#include "../common/diagnostics.h"


namespace ionsl
{
    class FunctionDecl;
    class StructDecl;
    class Compiler;
class Declaration;

class Module
{
public:
    Module() = default;
    explicit Module(Compiler& compiler, std::string name, std::filesystem::path path);

    [[nodiscard]] Module clone() const;
    void clone(Module& newModule) const;

    Module(const Module&) = delete;
    Module& operator=(const Module&) = delete;

    Module(Module&&) noexcept = default;
    Module& operator=(Module&&) noexcept = default;

    [[nodiscard]] const DiagnosticSink& diagnostics() const { return m_diagnostics; }
    DiagnosticSink& diagnostics() { return m_diagnostics; }

    [[nodiscard]] const std::vector<Declaration*>& declarations() const { return m_declarations; }
    std::vector<Declaration*>& declarations() { return m_declarations; }

    [[nodiscard]] const std::vector<FunctionDecl*>& functionInstances() const { return m_functionInstances; }
    std::vector<FunctionDecl*>& functionInstances() { return m_functionInstances; }

    [[nodiscard]] const std::vector<StructDecl*>& structInstances() const { return m_structInstances; }
    std::vector<StructDecl*>& structInstances() { return m_structInstances; }

    std::vector<Declaration*> allDeclarations() const;

    [[nodiscard]] Arena& arena() const { return *m_arena; }

    [[nodiscard]] std::string name() const { return m_name; }
    [[nodiscard]] std::filesystem::path path() const { return m_path; }

    [[nodiscard]] std::optional<DeclId> findEntryPoint(const std::string &name) const;

    // WARNING this is a very bad function and should not be run often
    [[nodiscard]] std::optional<TypeId> findType(const std::string &name); // FIXME
private:
    std::string m_name;
    std::filesystem::path m_path;
    std::unique_ptr<Arena> m_arena;
    DiagnosticSink m_diagnostics;

    std::vector<Declaration*> m_declarations;
    std::vector<FunctionDecl*> m_functionInstances;
    std::vector<StructDecl*> m_structInstances;

    Compiler* m_compiler{};

};
}
