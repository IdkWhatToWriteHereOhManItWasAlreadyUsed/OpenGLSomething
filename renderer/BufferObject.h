#pragma once

#include <iostream>
#include <cmath>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <SOIL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <vector>

enum class BufferType 
{
    ArrayBuffer = GL_ARRAY_BUFFER,
    ElementBuffer = GL_ELEMENT_ARRAY_BUFFER
};

enum class DrawMode : int 
{
    STATIC = GL_STATIC_DRAW,
    DYNAMIC = GL_DYNAMIC_DRAW,
    STREAM = GL_STREAM_DRAW
};

class BufferObject sealed
{
public:
    BufferObject(BufferType type);
    ~BufferObject();
    BufferObject(BufferObject&& other) noexcept;
    BufferObject& operator=(BufferObject&& other) noexcept;

    template<typename T>
    void SetData(const std::vector<T>& data, GLenum hint)
    {
        if (data.empty())
            return;

        Activate();
        glBufferData(m_type, data.size() * sizeof(T), data.data(), hint);
    }

    void Activate();
    void Deactivate();

    void Delete();

private:
    GLuint m_bufferID = 0;
    GLenum m_type;
};