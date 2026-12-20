#pragma once

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
#include <unordered_map>

namespace Archipelago
{
    class WaterSurface
    {
    public:
        struct Sample
        {
            bool present = false;
            bool ocean = false;

            float level = 0.0f;
            float depth = 0.0f;
        };

        template<typename RiverMeshType>
        void rebuild(
            const std::vector<std::uint8_t>& oceanMask,
            const RiverMeshType& rivers,
            int gridRow,
            float cellSize)
        {
            if (gridRow < 2 || cellSize <= 0.0f)
            {
                throw std::runtime_error(
                    "Invalid water surface resolution."
                );
            }

            const std::size_t expected =
                static_cast<std::size_t>(gridRow)
                * gridRow;

            if (oceanMask.size() != expected)
            {
                throw std::runtime_error(
                    "Water surface ocean mask mismatch."
                );
            }

            mask = oceanMask;

            row = gridRow;
            resolution = row - 1;
            step = cellSize;

            half =
                static_cast<float>(resolution)
                * step * 0.5f;

            riverTriangles.clear();

            bins.clear();


            const std::size_t indexCount =
                rivers.indices.size();

            if (indexCount % 3u != 0)
            {
                throw std::runtime_error(
                    "Invalid river triangle count."
                );
            }

            riverTriangles.reserve(indexCount / 3u);

            for (std::size_t i = 0;
                 i < indexCount;
                 i += 3)
            {
                const auto ia = rivers.indices[i];
                const auto ib = rivers.indices[i + 1];
                const auto ic = rivers.indices[i + 2];

                if (ia >= rivers.vertices.size() ||
                    ib >= rivers.vertices.size() ||
                    ic >= rivers.vertices.size())
                {
                    throw std::runtime_error(
                        "Invalid river water vertex."
                    );
                }

                Triangle triangle;

                triangle.a = rivers.vertices[ia].position;
                triangle.b = rivers.vertices[ib].position;
                triangle.c = rivers.vertices[ic].position;

                const glm::vec3 minimum =
                    glm::min(
                        triangle.a,
                        glm::min(triangle.b, triangle.c)
                    );

                const glm::vec3 maximum =
                    glm::max(
                        triangle.a,
                        glm::max(triangle.b, triangle.c)
                    );

                const int x0 = cell(minimum.x);
                const int x1 = cell(maximum.x);

                const int z0 = cell(minimum.z);
                const int z1 = cell(maximum.z);

                const std::uint32_t id =
                    static_cast<std::uint32_t>(
                        riverTriangles.size()
                    );

                riverTriangles.push_back(triangle);

                for (int z = z0; z <= z1; ++z)
                {
                    for (int x = x0; x <= x1; ++x)
                    {
                        bins[
                            static_cast<std::size_t>(z)
                            * resolution + x
                        ].push_back(id);
                    }
                }
            }

            std::cout
                << "\n[PLAYER WATER SURFACE]\n"
                << "Ocean samples: "
                << mask.size() << "\n"
                << "Freshwater triangles: "
                << riverTriangles.size() << "\n"
                << "Sea level: 0 m\n"
                << "Freshwater interpolation: ENABLED\n"
                << "Previous water geometry cleared: YES\n";
        }

        Sample sample(
            float x,
            float z,
            float ground) const
        {
            Sample result;

            if (mask.empty() ||
                row < 2 ||
                x < -half || x > half ||
                z < -half || z > half)
            {
                return result;
            }

            const int ix = cell(x);
            const int iz = cell(z);

            const float gx =
                (x + half) / step;

            const float gz =
                (z + half) / step;

            const float u = std::clamp(
                gx - ix,
                0.0f,
                1.0f
            );

            const float v = std::clamp(
                gz - iz,
                0.0f,
                1.0f
            );

            const std::size_t i =
                static_cast<std::size_t>(iz)
                * row + ix;

            const float a =
                static_cast<float>(mask[i]) / 255.0f;

            const float b =
                static_cast<float>(mask[i + 1]) / 255.0f;

            const float c =
                static_cast<float>(mask[i + row]) / 255.0f;

            const float d =
                static_cast<float>(mask[i + row + 1])
                / 255.0f;

            const float oceanCoverage =
                (a * (1.0f - u) + b * u) * (1.0f - v)
                + (c * (1.0f - u) + d * u) * v;

            if (oceanCoverage >= 0.08f && ground < 0.0f)
            {
                result.present = true;
                result.ocean = true;
                result.level = 0.0f;
            }

            const std::size_t cellIndex =
                static_cast<std::size_t>(iz)
                * resolution + ix;

            const auto found = bins.find(cellIndex);

            if (found == bins.end())
            {
                if (result.present)
                    result.depth = result.level - ground;

                return result;
            }

            const auto& candidates = found->second;

            for (const auto id : candidates)
            {
                const auto& t = riverTriangles[id];

                const glm::vec2 p(x, z);

                const glm::vec2 pa(t.a.x, t.a.z);
                const glm::vec2 pb(t.b.x, t.b.z);
                const glm::vec2 pc(t.c.x, t.c.z);

                const glm::vec2 e0 = pb - pa;
                const glm::vec2 e1 = pc - pa;

                const glm::vec2 q = p - pa;

                const float determinant =
                    e0.x * e1.y - e0.y * e1.x;

                if (std::abs(determinant) < 0.000001f)
                    continue;

                const float s =
                    (q.x * e1.y - q.y * e1.x)
                    / determinant;

                const float t2 =
                    (e0.x * q.y - e0.y * q.x)
                    / determinant;

                constexpr float epsilon = 0.0001f;

                if (s < -epsilon ||
                    t2 < -epsilon ||
                    s + t2 > 1.0f + epsilon)
                {
                    continue;
                }

                const float level =
                    t.a.y
                    + (t.b.y - t.a.y) * s
                    + (t.c.y - t.a.y) * t2;

                if (level <= ground)
                    continue;

                if (!result.present || level > result.level)
                {
                    result.present = true;
                    result.ocean = false;
                    result.level = level;
                }
            }

            if (result.present)
            {
                result.depth =
                    std::max(0.0f, result.level - ground);
            }

            return result;
        }

    private:
        struct Triangle
        {
            glm::vec3 a;
            glm::vec3 b;
            glm::vec3 c;
        };

        int cell(float coordinate) const
        {
            return std::clamp(
                static_cast<int>(
                    std::floor(
                        (coordinate + half) / step
                    )
                ),
                0,
                resolution - 1
            );
        }

        std::vector<std::uint8_t> mask;

        std::vector<Triangle> riverTriangles;

        std::unordered_map<std::size_t, std::vector<std::uint32_t>> bins;

        int row = 0;
        int resolution = 0;

        float half = 0.0f;
        float step = 1.0f;
    };
}
