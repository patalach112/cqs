#include "Engine/Renderer/Shader.hpp"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace
{
    std::string readFile(const std::string& path)
    {
        std::ifstream file(path);

        if (!file)
        {
            throw std::runtime_error(
                "Cannot open shader: " + path
            );
        }

        std::stringstream stream;
        stream << file.rdbuf();

        return stream.str();
    }

    GLuint compileShader(
        GLenum type,
        const std::string& source
    )
    {
        GLuint shader = glCreateShader(type);

        const char* data = source.c_str();

        glShaderSource(shader, 1, &data, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (success != GL_TRUE)
        {
            char log[4096]{};

            glGetShaderInfoLog(
                shader,
                sizeof(log),
                nullptr,
                log
            );

            glDeleteShader(shader);

            throw std::runtime_error(
                std::string("Shader compilation failed:\n")
                + log
            );
        }

        return shader;
    }
}

namespace Pelagos
{
    Shader::Shader(
        const std::string& vertexPath,
        const std::string& fragmentPath
    )
    {
        const auto vertexSource =
            readFile(vertexPath);

        const auto fragmentSource =
            readFile(fragmentPath);

        const GLuint vertex = compileShader(
            GL_VERTEX_SHADER,
            vertexSource
        );

        GLuint fragment = 0;

        try
        {
            fragment = compileShader(
                GL_FRAGMENT_SHADER,
                fragmentSource
            );
        }
        catch (...)
        {
            glDeleteShader(vertex);
            throw;
        }

        program = glCreateProgram();

        glAttachShader(program, vertex);
        glAttachShader(program, fragment);

        glLinkProgram(program);

        glDeleteShader(vertex);
        glDeleteShader(fragment);

        GLint success = GL_FALSE;

        glGetProgramiv(
            program,
            GL_LINK_STATUS,
            &success
        );

        if (success != GL_TRUE)
        {
            char log[4096]{};

            glGetProgramInfoLog(
                program,
                sizeof(log),
                nullptr,
                log
            );

            glDeleteProgram(program);
            program = 0;

            throw std::runtime_error(
                std::string("Shader linking failed:\n")
                + log
            );
        }
    }

    Shader::~Shader()
    {
        if (program != 0)
        {
            glDeleteProgram(program);
        }
    }

    void Shader::use() const
    {
        glUseProgram(program);
    }

    void Shader::setMat4(
        const char* name,
        const glm::mat4& value
    ) const
    {
        glUniformMatrix4fv(
            glGetUniformLocation(program, name),
            1,
            GL_FALSE,
            glm::value_ptr(value)
        );
    }

    void Shader::setVec3(
        const char* name,
        const glm::vec3& value
    ) const
    {
        glUniform3fv(
            glGetUniformLocation(program, name),
            1,
            glm::value_ptr(value)
        );
    }

    void Shader::setFloat(
        const char* name,
        float value
    ) const
    {
        glUniform1f(
            glGetUniformLocation(program, name),
            value
        );
    }

    void Shader::setInt(
        const char* name,
        int value
    ) const
    {
        glUniform1i(
            glGetUniformLocation(program, name),
            value
        );
    }
}
