#pragma once

#include <glm/glm.hpp>

#include <array>
#include <stdexcept>
#include <vector>

namespace Archipelago
{
    class StoneMesh
    {
    public:
        static std::vector<glm::vec3> generate(
            int subdivisions)
        {
            if (subdivisions < 0 ||
                subdivisions > 5)
            {
                throw std::runtime_error(
                    "Invalid stone subdivision level."
                );
            }

            std::vector<glm::vec3> vertices;

            const std::size_t triangleCount =
                8u << (subdivisions * 2);

            vertices.reserve(triangleCount * 3);

            const glm::vec3 top(0.0f, 1.0f, 0.0f);
            const glm::vec3 bottom(0.0f, -1.0f, 0.0f);

            const std::array<glm::vec3, 4> ring{
                glm::vec3(1.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 0.0f, 1.0f),
                glm::vec3(-1.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 0.0f, -1.0f)
            };

            for (int i = 0; i < 4; ++i)
            {
                const auto& a = ring[i];
                const auto& b = ring[(i + 1) % 4];

                subdivide(
                    top, b, a,
                    subdivisions,
                    vertices
                );

                subdivide(
                    bottom, a, b,
                    subdivisions,
                    vertices
                );
            }

            return vertices;
        }

    private:
        static void subdivide(
            const glm::vec3& a,
            const glm::vec3& b,
            const glm::vec3& c,
            int level,
            std::vector<glm::vec3>& result)
        {
            if (level == 0)
            {
                result.push_back(a);
                result.push_back(b);
                result.push_back(c);

                return;
            }

            const glm::vec3 ab =
                glm::normalize(a + b);

            const glm::vec3 bc =
                glm::normalize(b + c);

            const glm::vec3 ca =
                glm::normalize(c + a);

            subdivide(
                a, ab, ca, level - 1, result
            );

            subdivide(
                ab, b, bc, level - 1, result
            );

            subdivide(
                ca, bc, c, level - 1, result
            );

            subdivide(
                ab, bc, ca, level - 1, result
            );
        }
    };
}
