#pragma once

#include <glm/glm.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace Archipelago
{
    struct TerrainChunk
    {
        glm::vec3 minimum{0.0f};
        glm::vec3 maximum{0.0f};

        glm::vec3 center{0.0f};
        glm::vec3 halfExtent{0.0f};

        float boundingRadius = 0.0f;

        std::uint32_t firstIndex = 0;
        std::uint32_t indexCount = 0;

        int gridX = 0;
        int gridZ = 0;

        int startX = 0;
        int startZ = 0;

        int cellsX = 0;
        int cellsZ = 0;
    };

    class TerrainChunkGrid
    {
    public:
        static constexpr int DefaultChunkCells = 24;

        void clear()
        {
            chunks.clear();

            columns = 0;
            rows = 0;
            totalIndices = 0;
        }

        const std::vector<TerrainChunk>& data() const
        {
            return chunks;
        }

        std::size_t count() const
        {
            return chunks.size();
        }

        int columnCount() const
        {
            return columns;
        }

        int rowCount() const
        {
            return rows;
        }

        std::uint32_t indexCount() const
        {
            return totalIndices;
        }

        template<typename VertexType>
        void build(
            const std::vector<VertexType>& vertices,
            std::vector<std::uint32_t>& indices,
            int resolution,
            int chunkCells = DefaultChunkCells)
        {
            using Clock = std::chrono::steady_clock;

            const auto start = Clock::now();

            clear();

            if (resolution <= 0 || chunkCells <= 0)
            {
                throw std::runtime_error(
                    "Invalid terrain chunk dimensions."
                );
            }

            const int stride = resolution + 1;

            const std::size_t expectedVertices =
                static_cast<std::size_t>(stride) * stride;

            const std::size_t expectedIndices =
                static_cast<std::size_t>(resolution)
                * resolution * 6u;

            if (vertices.size() != expectedVertices)
            {
                throw std::runtime_error(
                    "Terrain chunk vertex count mismatch."
                );
            }

            if (indices.size() != expectedIndices)
            {
                throw std::runtime_error(
                    "Terrain chunk index count mismatch."
                );
            }

            columns =
                (resolution + chunkCells - 1) / chunkCells;

            rows = columns;

            chunks.reserve(
                static_cast<std::size_t>(columns) * rows
            );

            std::vector<std::uint32_t> reordered;

            reordered.reserve(expectedIndices);

            std::size_t underwaterChunks = 0;
            std::size_t coastalChunks = 0;
            std::size_t landChunks = 0;

            for (int cz = 0; cz < rows; ++cz)
            {
                for (int cx = 0; cx < columns; ++cx)
                {
                    TerrainChunk chunk;

                    chunk.gridX = cx;
                    chunk.gridZ = cz;

                    chunk.startX = cx * chunkCells;
                    chunk.startZ = cz * chunkCells;

                    const int endX =
                        std::min(
                            chunk.startX + chunkCells,
                            resolution
                        );

                    const int endZ =
                        std::min(
                            chunk.startZ + chunkCells,
                            resolution
                        );

                    chunk.cellsX = endX - chunk.startX;
                    chunk.cellsZ = endZ - chunk.startZ;

                    chunk.firstIndex =
                        static_cast<std::uint32_t>(
                            reordered.size()
                        );

                    const std::size_t firstVertex =
                        static_cast<std::size_t>(
                            chunk.startZ
                        ) * stride + chunk.startX;

                    chunk.minimum =
                        vertices[firstVertex].position;

                    chunk.maximum = chunk.minimum;

                    for (int z = chunk.startZ;
                         z <= endZ;
                         ++z)
                    {
                        for (int x = chunk.startX;
                             x <= endX;
                             ++x)
                        {
                            const std::size_t i =
                                static_cast<std::size_t>(z)
                                * stride + x;

                            const glm::vec3& p =
                                vertices[i].position;

                            chunk.minimum =
                                glm::min(chunk.minimum, p);

                            chunk.maximum =
                                glm::max(chunk.maximum, p);
                        }
                    }

                    chunk.center =
                        (chunk.minimum + chunk.maximum)
                        * 0.5f;

                    chunk.halfExtent =
                        (chunk.maximum - chunk.minimum)
                        * 0.5f;

                    chunk.boundingRadius =
                        glm::length(chunk.halfExtent);

                    if (chunk.maximum.y < 0.0f)
                    {
                        ++underwaterChunks;
                    }
                    else if (chunk.minimum.y <= 0.0f)
                    {
                        ++coastalChunks;
                    }
                    else
                    {
                        ++landChunks;
                    }

                    for (int z = chunk.startZ;
                         z < endZ;
                         ++z)
                    {
                        for (int x = chunk.startX;
                             x < endX;
                             ++x)
                        {
                            const std::size_t cell =
                                static_cast<std::size_t>(z)
                                * resolution + x;

                            const std::size_t offset =
                                cell * 6u;

                            const std::uint32_t a =
                                static_cast<std::uint32_t>(
                                    z * stride + x
                                );

                            const std::uint32_t b = a + 1;
                            const std::uint32_t c = a + stride;
                            const std::uint32_t d = c + 1;

                            for (std::size_t k = 0;
                                 k < 6;
                                 ++k)
                            {
                                const std::uint32_t index =
                                    indices[offset + k];

                                if (index != a &&
                                    index != b &&
                                    index != c &&
                                    index != d)
                                {
                                    throw std::runtime_error(
                                        "Unexpected terrain grid topology."
                                    );
                                }

                                reordered.push_back(index);
                            }
                        }
                    }

                    chunk.indexCount =
                        static_cast<std::uint32_t>(
                            reordered.size()
                        ) - chunk.firstIndex;

                    const std::uint32_t expected =
                        static_cast<std::uint32_t>(
                            chunk.cellsX
                            * chunk.cellsZ
                            * 6
                        );

                    if (chunk.indexCount != expected)
                    {
                        throw std::runtime_error(
                            "Invalid terrain chunk index range."
                        );
                    }

                    chunks.push_back(chunk);
                }
            }

            if (reordered.size() != expectedIndices)
            {
                throw std::runtime_error(
                    "Terrain chunk geometry was lost."
                );
            }

            indices.swap(reordered);

            totalIndices =
                static_cast<std::uint32_t>(indices.size());

            const double elapsed =
                std::chrono::duration<double, std::milli>(
                    Clock::now() - start
                ).count();

            const double metadataKiB =
                static_cast<double>(
                    chunks.size() * sizeof(TerrainChunk)
                ) / 1024.0;

            std::cout
                << "\n================================\n"
                << "[PELAGOS TERRAIN CHUNK SYSTEM]\n"
                << "Version: 1.0\n"
                << "Grid columns: " << columns << "\n"
                << "Grid rows: " << rows << "\n"
                << "Total chunks: " << chunks.size() << "\n"
                << "Chunk cells: " << chunkCells
                << " x " << chunkCells << "\n"
                << "Shared vertices: "
                << vertices.size() << "\n"
                << "Total indices: "
                << totalIndices << "\n"
                << "Total triangles: "
                << totalIndices / 3u << "\n"
                << "Land chunks: "
                << landChunks << "\n"
                << "Sea-level crossing chunks: "
                << coastalChunks << "\n"
                << "Submerged chunks: "
                << underwaterChunks << "\n"
                << "Chunk metadata: "
                << metadataKiB << " KiB\n"
                << "Chunk preparation: "
                << elapsed << " ms\n"
                << "Shared vertex buffer: YES\n"
                << "Shared index buffer: YES\n"
                << "Geometry count validation: PASSED\n"
                << "Visibility culling: NOT ACTIVE\n"
                << "Geometry LOD: NOT ACTIVE\n"
                << "================================\n";
        }

    private:
        std::vector<TerrainChunk> chunks;

        int columns = 0;
        int rows = 0;

        std::uint32_t totalIndices = 0;
    };
}
