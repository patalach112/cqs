#pragma once

#include <algorithm>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Pelagos
{
    class Camera
    {
    public:
        glm::vec3 position{0.0f, 520.0f, 1050.0f};

        float yaw = -90.0f;
        float pitch = -25.0f;

        float sensitivity = 0.10f;
        float fov = 75.0f;

        glm::vec3 forward() const
        {
            const float y = glm::radians(yaw);
            const float p = glm::radians(pitch);

            return glm::normalize(glm::vec3(
                std::cos(y) * std::cos(p),
                std::sin(p),
                std::sin(y) * std::cos(p)
            ));
        }

        glm::vec3 right() const
        {
            return glm::normalize(
                glm::cross(
                    forward(),
                    glm::vec3(0.0f, 1.0f, 0.0f)
                )
            );
        }

        void rotate(float dx, float dy)
        {
            yaw += dx * sensitivity;
            pitch -= dy * sensitivity;

            pitch = std::clamp(
                pitch,
                -89.0f,
                89.0f
            );
        }

        glm::mat4 view() const
        {
            return glm::lookAt(
                position,
                position + forward(),
                glm::vec3(0.0f, 1.0f, 0.0f)
            );
        }

        glm::mat4 projection(float aspect) const
        {
            return glm::perspective(
                glm::radians(fov),
                aspect,
                0.15f,
                12000.0f
            );
        }
    };
}
