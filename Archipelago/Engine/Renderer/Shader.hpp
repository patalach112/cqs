#pragma once

#include <GL/glew.h>

#include <glm/glm.hpp>

#include <string>

namespace Pelagos
{
    class Shader
    {
    public:
        Shader(
            const std::string& vertexPath,
            const std::string& fragmentPath
        );

        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        void use() const;

        void setMat4(
            const char* name,
            const glm::mat4& value
        ) const;

        void setVec3(
            const char* name,
            const glm::vec3& value
        ) const;

        void setFloat(
            const char* name,
            float value
        ) const;

        void setInt(
            const char* name,
            int value
        ) const;

    private:
        GLuint program = 0;
    };
}
