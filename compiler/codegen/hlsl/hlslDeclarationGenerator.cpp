#include "hlslGenerator.h"

#include "../../ast/typeTable.h"

namespace ionsl
{
    void HlslGenerator::genDecl(const Declaration &decl, const CodeGenContext& ctx)
    {
        bool emitted = true;

        if(const auto funcDecl = decl.as<FunctionDecl>())
            emitted = genFunctionDecl(*funcDecl, ctx);
        else if(const auto interfaceDecl = decl.as<InterfaceDecl>())
            genInterfaceDecl(*interfaceDecl, ctx);
        else if(const auto structDecl = decl.as<StructDecl>())
            emitted = genStructDecl(*structDecl, ctx);
        else if(const auto valDecl = decl.as<ValueDecl>())
            genVarDecl(*valDecl, ctx);
        else if(const auto enumDecl = decl.as<EnumDecl>())
            genEnumDecl(*enumDecl, ctx);
        else if(const auto resourceDecl = decl.as<ResourceDecl>())
            genResourceDecl(*resourceDecl, ctx);
        else
            emitted = false;

        if(emitted && ctx.writer().getIndent() == 0)
            ctx.writer().newline();
    }


    bool HlslGenerator::genFunctionDecl(const FunctionDecl &decl, const CodeGenContext& ctx)
    {
        if(!decl.genericParams.empty() || (decl.attributes && decl.attributes->contains("hlsl", m_symbols)))
            return false;

        if (auto threadCount = decl.attributes->find("numthreads", m_symbols))
        {
            uint64_t threadsX = std::get_if<ConstantInt>(&threadCount->findArg("x", m_symbols)->value.value())->value;
            uint64_t threadsY = std::get_if<ConstantInt>(&threadCount->findArg("y", m_symbols)->value.value())->value;
            uint64_t threadsZ = std::get_if<ConstantInt>(&threadCount->findArg("z", m_symbols)->value.value())->value;

            ctx.writer().write("[numthreads({}, {}, {})]\n", threadsX, threadsY, threadsZ);
        }

        genType(decl.returnType->resolvedType, ctx);
        ctx.writer().space();
        ctx.writer().writeSymbol(decl.name);
        ctx.writer().write("(");

        ctx.writer().writeSeparated(decl.params, ", ", [this, &ctx](const ValueDecl* param)
        {
            genType(param->type->resolvedType, ctx);
            ctx.writer().space();
            ctx.writer().writeSymbol(param->name);

            if (param->attributes)
                for (const auto* attrib : param->attributes->attributes)
                {
                    std::string hlslName = convertAttribute(*attrib);
                    if (!hlslName.empty())
                    {
                        ctx.writer().write(" : {}", hlslName);
                        break;
                    }
                }

            if(param->initializer)
            {
                ctx.writer().write(" = ");
                genExpr(*param->initializer, ctx);
            }
        });

        ctx.writer().write(")");

        if(decl.body)
            genBlockStmt(*decl.body, ctx);
        else
            ctx.writer().write(";");

        return true;
    }

    bool HlslGenerator::genStructDecl(const StructDecl &decl, const CodeGenContext& ctx)
    {
        if(!decl.genericParams.empty() || (decl.attributes && decl.attributes->contains("hlsl", m_symbols)))
            return false;

        for(auto interface : decl.resolvedInterfaces)
        {
            ctx.writer().write("// Implements interface '");
            genType(interface, ctx);
            ctx.writer().write("'");
            ctx.writer().newline();
        }

        ctx.writer().write("struct ");
        ctx.writer().writeSymbol(decl.name);
        ctx.writer().beginBlock();

        for(const auto field : decl.fields)
        {
            genVarDeclHeader(*field, ctx);
            ctx.writer().write(";");

            if(field->initializer)
            {
                ctx.writer().write("// = ");
                genExpr(*field->initializer, ctx);
            }

            ctx.writer().newline();
        }

        for(const auto method : decl.methods)
        {
            if (genFunctionDecl(*method, ctx))
                ctx.writer().newline();
        }

        ctx.writer().unindent();
        ctx.writer().writeLine("};");

        return true;
    }

    void HlslGenerator::genInterfaceDecl(const InterfaceDecl &decl, const CodeGenContext& ctx)
    {
        ctx.writer().write("// interface ");
        ctx.writer().writeSymbol(decl.name);
        ctx.writer().newline();
    }

    void HlslGenerator::genVarDeclHeader(const ValueDecl &decl, const CodeGenContext& ctx)
    {
        genType(decl.type->resolvedType, ctx);
        ctx.writer().space();
        ctx.writer().writeSymbol(decl.name);
        genArraySuffix(decl.type->resolvedType, ctx);

        if(decl.initializer)
        {
            ctx.writer().write(" = ");
            genExpr(*decl.initializer, ctx);
        }

    }

    void HlslGenerator::genVarDecl(const ValueDecl &decl, const CodeGenContext& ctx)
    {
        genVarDeclHeader(decl, ctx);
        ctx.writer().write(";");
        ctx.writer().newline();
    }

    void HlslGenerator::genEnumDecl(const EnumDecl &decl, const CodeGenContext& ctx)
    {
        ctx.writer().writeLine("enum {}", m_symbols.get(decl.name));
        ctx.writer().beginBlock();

        for (const auto member : decl.members)
        {
            ctx.writer().writeLine("{} = {},", m_symbols.get(member->name), constantIntToString(member->value));
        }

        ctx.writer().endBlock();
    }

    void HlslGenerator::genResourceDecl(const ResourceDecl& decl, const CodeGenContext& ctx)
    {
        if (decl.kind == ResourceKind::ConstantBuffer || decl.kind == ResourceKind::PushConstant)
        {
            ctx.writer().write("ConstantBuffer<");
            genType(decl.type, ctx);
            ctx.writer().write("> ");
            ctx.writer().writeSymbol(decl.name);

            ctx.writer().write(" : register(b{}, space{});", decl.index, decl.space);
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
                ctx.writer().write("{}ByteAddressBuffer ", resourceTypePrefix);
            }
            else
            {
                ctx.writer().write("{}StructuredBuffer<", resourceTypePrefix);
                genType(decl.type, ctx);
                ctx.writer().write("> ");
            }

            ctx.writer().writeSymbol(decl.name);
            ctx.writer().write(" : register({}{}, space{});", bindingPrefix, decl.index, decl.space);
        }

        ctx.writer().newline();
    }

}