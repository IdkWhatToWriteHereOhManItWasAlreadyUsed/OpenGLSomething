#include "BufferObject.h"

BufferObject::BufferObject(BufferType type) 
    : m_type(static_cast<GLenum>(type)) {
    glGenBuffers(1, &m_bufferID);
}

BufferObject::~BufferObject() {
    Delete();
}

void BufferObject::Activate() {
    m_active = true;
    glBindBuffer(m_type, m_bufferID);
}

void BufferObject::Deactivate() {
    m_active = false;
    glBindBuffer(m_type, 0);
}

bool BufferObject::IsActive() const {
    return m_active;
}

void BufferObject::Delete() {
    if (m_bufferID) 
    {
        Deactivate();
        glDeleteBuffers(1, &m_bufferID);
        m_bufferID = 0;
    }
}