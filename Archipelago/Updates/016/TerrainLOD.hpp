#pragma once

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace Archipelago
{
    struct TerrainLODData
    {
        std::uint32_t firstIndex = 0;
        std::uint32_t indexCount = 0;

        float heightErrorBound = 0.0f;

        bool available = false;
    };

    class TerrainLOD
    {
    public:
        static constexpr int BlockSize = 4;

        static constexpr float ProtectedDepth = 4.0f;

        template<typename VertexType, typename ChunkType>
        static TerrainLODData buildChunk(
            const std::vector<VertexType>& vertices,
            std::vector<std::uint32_t>& indices,
            const ChunkType& chunk,
            int stride)
        {
            TerrainLODData result;

            if (chunk.maximum.y >= -ProtectedDepth)
                return result;

            if (chunk.cellsX % BlockSize != 0 ||
                chunk.cellsZ % BlockSize != 0)
            {
                return result;
            }

            const int startX = chunk.startX;
            const int startZ = chunk.startZ;

            const int endX =
                startX + chunk.cellsX;

            const int endZ =
                startZ + chunk.cellsZ;

            const std::size_t first = indices.size();

            auto vertexIndex =
                [stride](int x, int z)
            {
                return static_cast<std::uint32_t>(
                    z * stride + x
                );
            };

            auto triangle =
                [&](std::uint32_t a,
                    std::uint32_t b,
                    std::uint32_t c)
            {
                if (a >= vertices.size() ||
                    b >= vertices.size() ||
                    c >= vertices.size())
                {
                    throw std::runtime_error(
                        "Terrain LOD index out of range."
                    );
                }

                indices.push_back(a);
                indices.push_back(b);
                indices.push_back(c);
            };

            float maximumVariation = 0.0f;

            for (int z = startZ;
                 z < endZ;
                 z += BlockSize)
            {
                for (int x = startX;
                     x < endX;
                     x += BlockSize)
                {
                    const int x1 = x + BlockSize;
                    const int z1 = z + BlockSize;

                    const int centerX =
                        x + BlockSize / 2;

                    const int centerZ =
                        z + BlockSize / 2;

                    const std::uint32_t center =
                        vertexIndex(centerX, centerZ);

                    float minimum =
                        vertices[center].position.y;

                    float maximum = minimum;

                    for (int sz = z; sz <= z1; ++sz)
                    {
                        for (int sx = x; sx <= x1; ++sx)
                        {
                            const float h =
                                vertices[
                                    vertexIndex(sx, sz)
                                ].position.y;

                            minimum = std::min(minimum, h);
                            maximum = std::max(maximum, h);
                        }
                    }

                    maximumVariation =
                        std::max(
                            maximumVariation,
                            maximum - minimum
                        );

                    const int leftStep =
                        x == startX ? 1 : BlockSize;

                    const int rightStep =
                        x1 == endX ? 1 : BlockSize;

                    const int topStep =
                        z == startZ ? 1 : BlockSize;

                    const int bottomStep =
                        z1 == endZ ? 1 : BlockSize;

                    // Left edge: north to south.
                    for (int i = z; i < z1; i += leftStep)
                    {
                        triangle(
                            center,
                            vertexIndex(x, i),
                            vertexIndex(x, i + leftStep)
                        );
                    }

                    // Bottom edge: west to east.
                    for (int i = x; i < x1; i += bottomStep)
                    {
                        triangle(
                            center,
                            vertexIndex(i, z1),
                            vertexIndex(i + bottomStep, z1)
                        );
                    }

                    // Right edge: south to north.
                    for (int i = z1; i > z; i -= rightStep)
                    {
                        triangle(
                            center,
                            vertexIndex(x1, i),
                            vertexIndex(x1, i - rightStep)
                        );
                    }

                    // Top edge: east to west.
                    for (int i = x1; i > x; i -= topStep)
                    {
                        triangle(
                            center,
                            vertexIndex(i, z),
                            vertexIndex(i - topStep, z)
                        );
                    }
                }
            }

            const std::size_t count =
                indices.size() - first;

            if (count == 0 ||
                count >= chunk.indexCount ||
                count % 3u != 0)
            {
                indices.resize(first);
                return result;
            }

            result.firstIndex =
                static_cast<std::uint32_t>(first);

            result.indexCount =
                static_cast<std::uint32_t>(count);

            result.heightErrorBound = maximumVariation;

            result.available = true;

            return result;
        }

        static bool selectReduced(
            const TerrainLODData& lod,
            const glm::vec3& center,
            const glm::vec3& extent,
            const glm::vec3& camera,
            float projectionScale,
            bool previouslyReduced)
        {
            if (!lod.available)
                return false;

            const glm::vec3 delta =
                glm::max(
                    glm::abs(camera - center) - extent,
                    glm::vec3(0.0f)
                );

            const float distance =
                glm::length(delta);

            const float minimumDistance =
                previouslyReduced ? 280.0f : 340.0f;

            if (distance < minimumDistance)
                return false;

            const float projectedVariation =
                lod.heightErrorBound
                * projectionScale
                / std::max(distance, 1.0f);

            const float threshold =
                previouslyReduced ? 2.00f : 1.35f;

            return projectedVariation <= threshold;
        }
    };
}
