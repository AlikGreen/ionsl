#include "hlslGenerator.h"

#include "../../ast/typeTable.h"

namespace ionsl
{
    void HlslGenerator::genType(const TypeId id)
    {
        TypeInfo info = m_typeTable.getInfo(id);

        if(const auto primitive = info.as<PrimitiveType>())
            genPrimitiveType(primitive->kind);
        else if(const auto vector = info.as<VectorType>())
            genVectorType(*vector);
        else if(const auto matrix = info.as<MatrixType>())
            genMatrixType(*matrix);
        else if(const auto structure = info.as<StructType>())
            genStructType(*structure);
        else if(const auto enumeration = info.as<EnumType>())
            genEnumType(*enumeration);
        else if(const auto array = info.as<ArrayType>())
            genType(array->elementType);
    }

    void HlslGenerator::genVectorType(VectorType &type)
    {
        // use the simplified type name if possible
        if (type.scalarType == PrimitiveKind::Float32)
        {
            switch (type.dimension)
            {
                case 2:
                    m_writer.write("float2");
                    return;
                case 3:
                    m_writer.write("float3");
                    return;
                case 4:
                    m_writer.write("float4");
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
                    m_writer.write("uint2");
                    return;
                case 3:
                    m_writer.write("uint3");
                    return;
                case 4:
                    m_writer.write("uint4");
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
                    m_writer.write("int2");
                    return;
                case 3:
                    m_writer.write("int3");
                    return;
                case 4:
                    m_writer.write("int4");
                    return;
                default:
                    break;
            }
        }

        m_writer.write("vector<");
        genPrimitiveType(type.scalarType);
        m_writer.write(", {}>", type.dimension);
    }

    void HlslGenerator::genMatrixType(MatrixType &type)
    {
        if (type.scalarType == PrimitiveKind::Float32)
        {
            if (type.rows == 4 && type.columns == 4)
            {
                m_writer.write("float4x4");
                return;
            }

            if (type.rows == 3 && type.columns == 3)
            {
                m_writer.write("float3x3");
                return;
            }

            if (type.rows == 2 && type.columns == 2)
            {
                m_writer.write("float2x2");
                return;
            }
        }

        m_writer.write("matrix<");
        genPrimitiveType(type.scalarType);
        m_writer.write(", {}, {}>", type.rows, type.columns);
    }

    void HlslGenerator::genPrimitiveType(const PrimitiveKind kind)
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
            m_writer.write(it->second);
        else
            m_writer.write("unknown_type");
    }

    void HlslGenerator::genEnumType(EnumType &type)
    {
        auto decl = m_declTable.get(type.declId);
        m_writer.writeSymbol(decl->as<EnumDecl>()->name);
    }

    void HlslGenerator::genStructType(StructType& type)
    {
        auto decl = m_declTable.get(type.declId)->as<StructDecl>();

        if (decl->representation == Representation::Transparent)
            genType(decl->fields.at((0))->type->resolvedType); // TODO probably improve this
        else
            m_writer.writeSymbol(decl->name);
    }


    void HlslGenerator::genArraySuffix(TypeId type)
    {
        TypeInfo info = m_typeTable.getInfo(type);

        if (const auto array = info.as<ArrayType>())
        {
            m_writer.write("[");
            if (array->size.has_value())
                m_writer.write("{}", *array->size);
            m_writer.write("]");

            genArraySuffix(array->elementType);
        }
    }
}
