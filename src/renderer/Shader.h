#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <libs/robin_hood.h>
#include <map>

class Shader
{
private:
    GLuint Program;
    robin_hood::unordered_flat_map<std::string, GLint> uniformCache;

public:
    Shader() : Program(0) 
    {
        uniformCache.reserve(100);
    }

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept
        : Program(other.Program)
        , uniformCache(std::move(other.uniformCache))
    {
        other.Program = 0;
    }

    Shader& operator=(Shader&& other) noexcept {
        if (this != &other) {
            if (Program != 0) {
                glDeleteProgram(Program);
            }

            Program = other.Program;
            uniformCache = std::move(other.uniformCache);

            other.Program = 0;
        }
        return *this;
    }

    ~Shader() {
        if (Program != 0) {
            glDeleteProgram(Program);
        }
    }

    Shader(const char* vertexPath, const char* fragmentPath, const char* geometryPath = nullptr);

    void Use() const {
        glUseProgram(Program);
    }

    GLint GetUniformLocation(const std::string& name) {
        auto it = uniformCache.find(name);
        if (it != uniformCache.end()) {
            return it->second;
        }

        GLint location = glGetUniformLocation(Program, name.c_str());
        uniformCache[name] = location;
        return location;
    }

    void SetUniform1i(const std::string& name, int value) {
        GLint loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform1i(loc, value);
        }
    }

    void SetUniform1f(const std::string& name, float value) {
        GLint loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform1f(loc, value);
        }
    }

    void SetUniform3f(const std::string& name, float x, float y, float z) {
        GLint loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform3f(loc, x, y, z);
        }
    }

    void SetUniform3f(const std::string& name, const glm::vec3& value) {
        SetUniform3f(name, value.x, value.y, value.z);
    }

    void SetUniform4f(const std::string& name, float x, float y, float z, float w) {
        GLint loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform4f(loc, x, y, z, w);
        }
    }

    void SetUniform4f(const std::string& name, const glm::vec4& value) {
        SetUniform4f(name, value.x, value.y, value.z, value.w);
    }

    void SetUniformMatrix4fv(const std::string& name, const glm::mat4& matrix) {
        GLint loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(matrix));
        }
    }

    void SetUniformTexture(const std::string& name, int textureUnit) {
        SetUniform1i(name, textureUnit);
    }

    GLuint GetID() const { return Program; }
    bool IsValid() const { return Program != 0; }

private:
    void CheckCompileErrors(GLuint shader, const std::string& type);
    void CheckLinkErrors(GLuint program);
    static std::string ReadFileFast(const char* filePath);
};

#endif