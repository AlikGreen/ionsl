#pragma once
#include <unordered_map>

#include "type.h"

namespace ionsl
{
class TypeTable
{
public:
    TypeTable();
    // TODO write const functions for each
    TypeId getPrimitiveType(PrimitiveKind kind);

    TypeId getVectorType(PrimitiveKind scalarKind, uint32_t dimension);
    TypeId getMatrixType(PrimitiveKind scalarKind, uint32_t rows, uint32_t columns);
    TypeId getArrayType(TypeId elementType, std::optional<uint32_t> size);

    TypeId getStructType(DeclId id);
    TypeId getStructType(DeclId id) const;
    TypeId getInterfaceType(DeclId id);
    TypeId getResourceType(DeclId id, TypeId containedType);
    TypeId getEnumType(DeclId id);

    TypeId getGenericType(DeclId id);
    TypeId getGenericVectorType(TypeId elementType, uint32_t dimension);
    TypeId getGenericMatrixType(TypeId elementType, uint32_t rows, uint32_t columns);

    [[nodiscard]] TypeInfo getInfo(TypeId id) const;
    [[nodiscard]] bool isIntegral(TypeId id) const;
    [[nodiscard]] static bool isFloat(TypeId id);

    bool containsGenericParam(TypeId id) const;

private:
    TypeId addType(TypeInfo info);

    template<typename T>
    requires std::is_constructible_v<TypeInfo, T>
    TypeId addType(T type)
    {
        const TypeId typeId{static_cast<uint32_t>(m_types.size())};
        m_types.emplace_back(type);
        return typeId;
    }

    std::vector<TypeInfo> m_types;

    std::unordered_map<VectorType, TypeId> m_vectorTypes;
    std::unordered_map<MatrixType, TypeId> m_matrixTypes;
    std::unordered_map<GenericVectorType, TypeId> m_genericVectorTypes;
    std::unordered_map<GenericMatrixType, TypeId> m_genericMatrixTypes;
    std::unordered_map<ArrayType, TypeId> m_arrayTypes;
    std::unordered_map<PrimitiveKind, TypeId> m_primitiveTypes;
    std::unordered_map<DeclId, TypeId> m_structTypes;
    std::unordered_map<DeclId, TypeId> m_interfaceTypes;
    std::unordered_map<DeclId, TypeId> m_enumTypes;
    std::unordered_map<DeclId, TypeId> m_resourceTypes;
    std::unordered_map<DeclId, TypeId> m_genericTypes;
};
}
