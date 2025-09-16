#pragma once

#include <vector>
#include <GL/glew.h> 

enum class AttribType {
    Float = GL_FLOAT
};

enum class ElementType {
    UnsignedInt = GL_UNSIGNED_INT
};


class BufferObject; 

class ArrayObject {
public:
    ArrayObject();
    ~ArrayObject();

    void Activate();
    void Deactivate();
    bool IsActive() const;

    void AttachBuffer(BufferObject* buffer);
    void AttribPointer(GLuint index, GLint elementsPerVertex, AttribType type, GLsizei stride, GLsizei offset);

    void Draw(GLint start, GLsizei count);
    void DrawElements(GLint start, GLsizei count, ElementType type);

    void DisableAttribAll();
    void Delete();

private:
    GLuint m_arrayID = 0;
    bool m_active = false;
    std::vector<GLuint> m_attribsList;
    std::vector<BufferObject*> m_buffersList;
};