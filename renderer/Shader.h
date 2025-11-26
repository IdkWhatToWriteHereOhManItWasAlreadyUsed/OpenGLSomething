#ifndef SHADER_H
#define SHADER_H

#include <GL/glew.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader
{
public:
    GLuint Program;
    std::unordered_map<std::string, GLint> uniformLocations;

    Shader() {};

    Shader(const GLchar* vertexPath, const GLchar* fragmentPath, const GLchar* geometryPath = nullptr);

    void Use() const;

    GLint GetUniformLocation(const std::string& name);

    void SetUniform1i(const std::string& name, int value);

    void SetUniform1f(const std::string& name, float value);

    void SetUniform3f(const std::string& name, float x, float y, float z);

    void SetUniform3f(const std::string& name, const glm::vec3& value);

    void SetUniform4f(const std::string& name, float x, float y, float z, float w);

    void SetUniform4f(const std::string& name, const glm::vec4& value);

    void SetUniformMatrix4fv(const std::string& name, const glm::mat4& matrix);

    void SetUniformTexture(const std::string& name, int textureUnit);

private:
    void checkCompileErrors(GLuint shader, std::string type);
};

#endif