#pragma once

#include <cstdint>

#include <vector>
#include <glad/glad.h> 

enum class AttribType
{
    Float = GL_FLOAT
};

class BufferObject;

class ArrayObject 
{
public:
    ArrayObject();
    ~ArrayObject();
    ArrayObject(ArrayObject&& other) noexcept;
    ArrayObject& operator=(ArrayObject&& other) noexcept;

    void Create();
    void Activate();
    void Deactivate();
    bool IsActive() const;

    void AttribPointer(std::uint32_t index, std::int32_t elementsPerVertex, AttribType type, std::int32_t stride, std::int32_t offset);

    void DrawElements(std::int32_t start, std::int32_t count);

    void DisableAttribAll();
    void Delete();

private:
    std::uint32_t m_arrayID = 0;
    bool m_active = false;
    std::vector<std::uint32_t> m_attribsList;
};