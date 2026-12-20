#include <cstdint>
#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <robin_hood.h>
#include <map>

class Shader
{
private:
    std::uint32_t Program;
    robin_hood::unordered_flat_map<std::string, std::int32_t> uniformCache;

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

    std::int32_t GetUniformLocation(const std::string& name) {
        auto it = uniformCache.find(name);
        if (it != uniformCache.end()) {
            return it->second;
        }

        std::int32_t location = glGetUniformLocation(Program, name.c_str());
        uniformCache[name] = location;
        return location;
    }

    void SetUniform1i(const std::string& name, int value) {
        std::int32_t loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform1i(loc, value);
        }
    }

    void SetUniform1f(const std::string& name, float value) {
        std::int32_t loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform1f(loc, value);
        }
    }

    void SetUniform3f(const std::string& name, float x, float y, float z) {
        std::int32_t loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform3f(loc, x, y, z);
        }
    }

    void SetUniform3f(const std::string& name, const glm::vec3& value) {
        SetUniform3f(name, value.x, value.y, value.z);
    }

    void SetUniform4f(const std::string& name, float x, float y, float z, float w) {
        std::int32_t loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniform4f(loc, x, y, z, w);
        }
    }

    void SetUniform4f(const std::string& name, const glm::vec4& value) {
        SetUniform4f(name, value.x, value.y, value.z, value.w);
    }

    void SetUniformMatrix4fv(const std::string& name, const glm::mat4& matrix) {
        std::int32_t loc = GetUniformLocation(name);
        if (loc != -1) {
            glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(matrix));
        }
    }

    void SetUniformTexture(const std::string& name, int textureUnit) {
        SetUniform1i(name, textureUnit);
    }

    std::uint32_t GetID() const { return Program; }
    bool IsValid() const { return Program != 0; }

private:
    void CheckCompileErrors(std::uint32_t shader, const std::string& type);
    void CheckLinkErrors(std::uint32_t program);
    static std::string ReadFileFast(const char* filePath);
};

#endif