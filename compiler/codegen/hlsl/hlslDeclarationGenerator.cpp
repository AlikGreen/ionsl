#include "hlslGenerator.h"

#include "../../ast/typeTable.h"

namespace ionsl
{
    void HlslGenerator::genDecl(const Declaration &decl)
    {
        bool emitted = true;

        if(const auto funcDecl = decl.as<FunctionDecl>())
            emitted = genFunctionDecl(*funcDecl);
        else if(const auto interfaceDecl = decl.as<InterfaceDecl>())
            genInterfaceDecl(*interfaceDecl);
        else if(const auto structDecl = decl.as<StructDecl>())
            emitted = genStructDecl(*structDecl);
        else if(const auto valDecl = decl.as<ValueDecl>())
            genVarDecl(*valDecl);
        else if(const auto enumDecl = decl.as<EnumDecl>())
            genEnumDecl(*enumDecl);
        else if(const auto resourceDecl = decl.as<ResourceDecl>())
            genResourceDecl(*resourceDecl);
        else
            emitted = false;

        if(emitted && m_writer.getIndent() == 0)
            m_writer.newline();
    }


    bool HlslGenerator::genFunctionDecl(const FunctionDecl &decl)
    {
        if(!decl.genericParams.empty() || (decl.attributes && decl.attributes->contains("hlsl", m_symbols)))
            return false;

        if (auto threadCount = decl.attributes->find("numthreads", m_symbols))
        {
            uint64_t threadsX = std::get_if<ConstantInt>(&threadCount->findArg("x", m_symbols)->value.value())->value;
            uint64_t threadsY = std::get_if<ConstantInt>(&threadCount->findArg("y", m_symbols)->value.value())->value;
            uint64_t threadsZ = std::get_if<ConstantInt>(&threadCount->findArg("z", m_symbols)->value.value())->value;

            m_writer.write("[numthreads({}, {}, {})]\n", threadsX, threadsY, threadsZ);
        }

        genType(decl.returnType->resolvedType);
        m_writer.space();
        m_writer.writeSymbol(decl.name);
        m_writer.write("(");

        m_writer.writeSeparated(decl.params, ", ", [this](const ValueDecl* param)
        {
            genType(param->type->resolvedType);
            m_writer.space();
            m_writer.writeSymbol(param->name);

            if (param->attributes)
                for (const auto* attrib : param->attributes->attributes)
                {
                    std::string hlslName = convertAttribute(*attrib);
                    if (!hlslName.empty())
                    {
                        m_writer.write(" : {}", hlslName);
                        break;
                    }
                }

            if(param->initializer)
            {
                m_writer.write(" = ");
                genExpr(*param->initializer);
            }
        });

        m_writer.write(")");

        if(decl.body)
            genBlockStmt(*decl.body);
        else
            m_writer.write(";");

        return true;
    }

    bool HlslGenerator::genStructDecl(const StructDecl &decl)
    {
        if(!decl.genericParams.empty() || (decl.attributes && decl.attributes->contains("hlsl", m_symbols)))
            return false;

        if (decl.representation == Representation::Transparent)
        {
            genType(decl.fields.at(0)->type->resolvedType);
            return true;
        }

        for(auto interface : decl.resolvedInterfaces)
        {
            m_writer.write("// Implements interface '");
            genType(interface);
            m_writer.write("'");
            m_writer.newline();
        }

        m_writer.write("struct ");
        m_writer.writeSymbol(decl.name);
        m_writer.beginBlock();

        for(const auto field : decl.fields)
        {
            genVarDeclHeader(*field);
            m_writer.write(";");

            if(field->initializer)
            {
                m_writer.write("// = ");
                genExpr(*field->initializer);
            }

            m_writer.newline();
        }

        for(const auto method : decl.methods)
        {
            if (genFunctionDecl(*method))
                m_writer.newline();
        }

        m_writer.unindent();
        m_writer.writeLine("};");

        return true;
    }

    void HlslGenerator::genInterfaceDecl(const InterfaceDecl &decl)
    {
        m_writer.write("// interface ");
        m_writer.writeSymbol(decl.name);
        m_writer.newline();
    }

    void HlslGenerator::genVarDeclHeader(const ValueDecl &decl)
    {
        genType(decl.type->resolvedType);
        m_writer.space();
        m_writer.writeSymbol(decl.name);
        genArraySuffix(decl.type->resolvedType);

        if(decl.initializer)
        {
            m_writer.write(" = ");
            genExpr(*decl.initializer);
        }

    }

    void HlslGenerator::genVarDecl(const ValueDecl &decl)
    {
        genVarDeclHeader(decl);
        m_writer.write(";");
        m_writer.newline();
    }

    void HlslGenerator::genEnumDecl(const EnumDecl &decl)
    {
        m_writer.writeLine("enum {}", m_symbols.get(decl.name));
        m_writer.beginBlock();

        for (const auto member : decl.members)
        {
            m_writer.writeLine("{} = {},", m_symbols.get(member->name), constantIntToString(member->value));
        }

        m_writer.endBlock();
    }

    void HlslGenerator::genResourceDecl(const ResourceDecl& decl)
    {
        if (decl.kind == ResourceKind::ConstantBuffer || decl.kind == ResourceKind::PushConstant)
        {
            m_writer.write("ConstantBuffer<");
            genType(decl.type);
            m_writer.write("> ");
            m_writer.writeSymbol(decl.name);

            m_writer.write(" : register(b{}, space{});", decl.index, decl.space);
        }
        else if (decl.kind == ResourceKind::StorageBuffer)
        {
            char bindingPrefix = 't';
            std::string resourceTypePrefix;

            if (decl.access == ResourceAccess::ReadWrite)
            {
                resourceTypePrefix = "RW";
                bindingPrefix = 'u';
            }

            const auto primitiveType = m_typeTable.getInfo(decl.type).as<PrimitiveType>();
            if (primitiveType && primitiveType->kind == PrimitiveKind::UInt8)
            {
                m_writer.write("{}ByteAddressBuffer ", resourceTypePrefix);
            }
            else
            {
                m_writer.write("{}StructuredBuffer<", resourceTypePrefix);
                genType(decl.type);
                m_writer.write("> ");
            }

            m_writer.writeSymbol(decl.name);
            m_writer.write(" : register({}{}, space{});", bindingPrefix, decl.index, decl.space);
        }

        m_writer.newline();
    }

}