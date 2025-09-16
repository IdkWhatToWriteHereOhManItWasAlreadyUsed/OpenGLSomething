#include "ArrayObject.h"
#include "BufferObject.h" 

ArrayObject::ArrayObject() {
    glGenVertexArrays(1, &m_arrayID);
}

ArrayObject::~ArrayObject() {
    Delete();
}

void ArrayObject::Activate() {
    m_active = true;
    glBindVertexArray(m_arrayID);
}

void ArrayObject::Deactivate() {
    m_active = false;
    glBindVertexArray(0);
}

bool ArrayObject::IsActive() const {
    return m_active;
}

void ArrayObject::AttachBuffer(BufferObject* buffer) {
    if (!IsActive())
        Activate();
    buffer->Activate(); 
    m_buffersList.push_back(buffer);
}

void ArrayObject::AttribPointer(GLuint index, GLint elementsPerVertex, AttribType type, GLsizei stride, GLsizei offset) {
    m_attribsList.push_back(index);
    glEnableVertexAttribArray(index);
    glVertexAttribPointer(index, elementsPerVertex, static_cast<GLenum>(type), GL_FALSE, stride, reinterpret_cast<void*>(offset) );
}

void ArrayObject::Draw(GLint start, GLsizei count) {
    Activate();
    glDrawArrays(GL_TRIANGLES, start, count);
}

void ArrayObject::DrawElements(GLint start, GLsizei count, ElementType type) {
    Activate();
    glDrawElements(
        GL_TRIANGLES,
        count,
        static_cast<GLenum>(type),
        reinterpret_cast<void*>(start)
    );
    Deactivate();
}

void ArrayObject::DisableAttribAll() {
    for (GLuint attrib : m_attribsList) {
        glDisableVertexAttribArray(attrib);
    }
}

void ArrayObject::Delete() {
    if (m_arrayID == 0) return;

    Deactivate();
    glDeleteVertexArrays(1, &m_arrayID);

    for (BufferObject* buffer : m_buffersList) {
       buffer->Delete(); 
    }

    m_buffersList.clear();
    m_arrayID = 0;
}