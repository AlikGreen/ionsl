#include "hlslGenerator.h"

#include "../../ast/typeTable.h"

namespace ionsl
{
    void HlslGenerator::genType(const TypeId id, const CodeGenContext& ctx)
    {
        TypeInfo info = m_typeTable.getInfo(id);

        if(const auto primitive = info.as<PrimitiveType>())
            genPrimitiveType(primitive->kind, ctx);
        else if(const auto vector = info.as<VectorType>())
            genVectorType(*vector, ctx);
        else if(const auto matrix = info.as<MatrixType>())
            genMatrixType(*matrix, ctx);
        else if(const auto structure = info.as<StructType>())
            genStructType(*structure, ctx);
        else if(const auto enumeration = info.as<EnumType>())
            genEnumType(*enumeration, ctx);
        else if(const auto array = info.as<ArrayType>())
            genType(array->elementType, ctx);
    }

    void HlslGenerator::genVectorType(const VectorType &type, const CodeGenContext& ctx)
    {
        // use the simplified type name if possible
        if (type.scalarType == PrimitiveKind::Float32)
        {
            switch (type.dimension)
            {
                case 2:
                    ctx.writer().write("float2");
                    return;
                case 3:
                    ctx.writer().write("float3");
                    return;
                case 4:
                    ctx.writer().write("float4");
                    return;
                default:
                    break;
            }
        }
        if (type.scalarType == PrimitiveKind::UInt32)
        {
            switch (type.dimension)
            {
                case 2:
                    ctx.writer().write("uint2");
                    return;
                case 3:
                    ctx.writer().write("uint3");
                    return;
                case 4:
                    ctx.writer().write("uint4");
                    return;
                default:
                    break;
            }
        }
        if (type.scalarType == PrimitiveKind::Int32)
        {
            switch (type.dimension)
            {
                case 2:
                    ctx.writer().write("int2");
                    return;
                case 3:
                    ctx.writer().write("int3");
                    return;
                case 4:
                    ctx.writer().write("int4");
                    return;
                default:
                    break;
            }
        }

        ctx.writer().write("vector<");
        genPrimitiveType(type.scalarType, ctx);
        ctx.writer().write(", {}>", type.dimension);
    }

    void HlslGenerator::genMatrixType(const MatrixType &type, const CodeGenContext& ctx)
    {
        if (type.scalarType == PrimitiveKind::Float32)
        {
            if (type.rows == 4 && type.columns == 4)
            {
                ctx.writer().write("float4x4");
                return;
            }

            if (type.rows == 3 && type.columns == 3)
            {
                ctx.writer().write("float3x3");
                return;
            }

            if (type.rows == 2 && type.columns == 2)
            {
                ctx.writer().write("float2x2");
                return;
            }
        }

        ctx.writer().write("matrix<");
        genPrimitiveType(type.scalarType, ctx);
        ctx.writer().write(", {}, {}>", type.rows, type.columns);
    }

    void HlslGenerator::genPrimitiveType(const PrimitiveKind kind, const CodeGenContext& ctx)
    {
        std::unordered_map<PrimitiveKind, std::string> typeNames {
            { PrimitiveKind::Bool, "bool" },
            { PrimitiveKind::UInt32, "uint" },
            { PrimitiveKind::Int32, "int" },
            { PrimitiveKind::Float32, "float" },
            { PrimitiveKind::String, "string" },
            { PrimitiveKind::Void, "void" },
        };

        if(const auto it = typeNames.find(kind); it != typeNames.end())
            ctx.writer().write(it->second);
        else
            ctx.writer().write("unknown_type");
    }

    void HlslGenerator::genEnumType(const EnumType &type, const CodeGenContext& ctx)
    {
        auto decl = m_declTable.get(type.declId);
        ctx.writer().writeSymbol(decl->as<EnumDecl>()->name);
    }

    void HlslGenerator::genStructType(const StructType& type, const CodeGenContext& ctx)
    {
        auto decl = m_declTable.get(type.declId)->as<StructDecl>();

        if (decl->representation == Representation::Transparent)
            genType(decl->fields.at((0))->type->resolvedType, ctx); // TODO probably improve this
        else
            ctx.writer().writeSymbol(decl->name);
    }


    void HlslGenerator::genArraySuffix(TypeId type, const CodeGenContext& ctx)
    {
        TypeInfo info = m_typeTable.getInfo(type);

        if (const auto array = info.as<ArrayType>())
        {
            ctx.writer().write("[");
            if (array->size.has_value())
                ctx.writer().write("{}", *array->size);
            ctx.writer().write("]");

            genArraySuffix(array->elementType, ctx);
        }
    }
}
