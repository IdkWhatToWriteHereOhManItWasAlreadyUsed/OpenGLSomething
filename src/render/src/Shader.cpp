#include <render/Shader.hpp>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>

std::string Shader::ReadFileFast(const char* filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "ERROR::SHADER: Failed to open file: " << filePath << std::endl;
        return "";
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::string buffer;
    buffer.resize(static_cast<size_t>(size));
    file.read(&buffer[0], size);

    return buffer;
}

Shader::Shader(const char* vertexPath, const char* fragmentPath, const char* geometryPath)
    : Program(0)
{
    uniformCache.reserve(32);

    std::string vertexCode = ReadFileFast(vertexPath);
    std::string fragmentCode = ReadFileFast(fragmentPath);

    if (vertexCode.empty() || fragmentCode.empty()) {
        std::cerr << "ERROR::SHADER: Failed to load shader files" << std::endl;
        return;
    }

    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    std::uint32_t vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, nullptr);
    glCompileShader(vertex);
    CheckCompileErrors(vertex, "VERTEX");

    std::uint32_t fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, nullptr);
    glCompileShader(fragment);
    CheckCompileErrors(fragment, "FRAGMENT");

    std::uint32_t geometry = 0;
    if (geometryPath != nullptr) {
        std::string geometryCode = ReadFileFast(geometryPath);
        const char* gShaderCode = geometryCode.c_str();

        geometry = glCreateShader(GL_GEOMETRY_SHADER);
        glShaderSource(geometry, 1, &gShaderCode, nullptr);
        glCompileShader(geometry);
        CheckCompileErrors(geometry, "GEOMETRY");
    }

    Program = glCreateProgram();
    glAttachShader(Program, vertex);
    glAttachShader(Program, fragment);
    if (geometry != 0) {
        glAttachShader(Program, geometry);
    }

    glLinkProgram(Program);
    CheckLinkErrors(Program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    if (geometry != 0) {
        glDeleteShader(geometry);
    }

}

void Shader::CheckCompileErrors(std::uint32_t shader, const std::string& type) {
    std::int32_t success;
    char infoLog[1024];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n"
            << infoLog << "\n" << std::endl;
    }
}

void Shader::CheckLinkErrors(std::uint32_t program) {
    std::int32_t success;
    char infoLog[1024];

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 1024, nullptr, infoLog);
        std::cerr << "ERROR::PROGRAM_LINKING_ERROR\n"
            << infoLog << "\n" << std::endl;
    }
}