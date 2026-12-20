#pragma once

#include <glm/glm.hpp>

#include <array>
#include <cmath>

namespace Pelagos
{
    class Frustum
    {
    public:
        struct Plane
        {
            glm::vec3 normal{0.0f};
            glm::vec3 absoluteNormal{0.0f};
            float distance = 0.0f;
        };

        void update(const glm::mat4& viewProjection)
        {
            const glm::vec4 row0(
                viewProjection[0][0],
                viewProjection[1][0],
                viewProjection[2][0],
                viewProjection[3][0]
            );

            const glm::vec4 row1(
                viewProjection[0][1],
                viewProjection[1][1],
                viewProjection[2][1],
                viewProjection[3][1]
            );

            const glm::vec4 row2(
                viewProjection[0][2],
                viewProjection[1][2],
                viewProjection[2][2],
                viewProjection[3][2]
            );

            const glm::vec4 row3(
                viewProjection[0][3],
                viewProjection[1][3],
                viewProjection[2][3],
                viewProjection[3][3]
            );

            valid = true;

            setPlane(0, row3 + row0);
            setPlane(1, row3 - row0);

            setPlane(2, row3 + row1);
            setPlane(3, row3 - row1);

            setPlane(4, row3 + row2);
            setPlane(5, row3 - row2);
        }

        bool intersectsBox(
            const glm::vec3& center,
            const glm::vec3& halfExtent,
            float margin = 1.0f) const
        {
            if (!valid)
                return true;

            for (const Plane& plane : planes)
            {
                const float distance =
                    glm::dot(plane.normal, center)
                    + plane.distance;

                const float radius =
                    glm::dot(
                        plane.absoluteNormal,
                        halfExtent
                    );

                if (distance + radius < -margin)
                    return false;
            }

            return true;
        }

        bool intersectsSphere(
            const glm::vec3& center,
            float radius) const
        {
            if (!valid)
                return true;

            for (const Plane& plane : planes)
            {
                const float distance =
                    glm::dot(plane.normal, center)
                    + plane.distance;

                if (distance < -radius)
                    return false;
            }

            return true;
        }

        bool isValid() const
        {
            return valid;
        }

    private:
        void setPlane(
            std::size_t index,
            const glm::vec4& equation)
        {
            const glm::vec3 normal(equation);

            const float length =
                glm::length(normal);

            if (!std::isfinite(length) ||
                !std::isfinite(equation.w) ||
                length < 0.0000001f)
            {
                valid = false;
                return;
            }

            const float inverse = 1.0f / length;

            planes[index].normal =
                normal * inverse;

            planes[index].absoluteNormal =
                glm::abs(planes[index].normal);

            planes[index].distance =
                equation.w * inverse;
        }

        std::array<Plane, 6> planes{};

        bool valid = false;
    };
}
