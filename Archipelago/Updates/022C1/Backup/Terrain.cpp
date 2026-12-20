#include "Game/World/Hydrology/RiverGenerator.hpp"
#include <thread>
#include "Game/World/Water/OceanConnectivity.hpp"
#include "Game/World/IslandGenerator.hpp"
#include <chrono>
#include <iostream>
#include "Game/World/Terrain.hpp"

#include <glm/gtc/noise.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace Archipelago
{

    void Terrain::releaseRiverBuffers()
    {
        riverIndexCount = 0;

        if (riverVAO != 0)
        {
            glDeleteVertexArrays(1, &riverVAO);
            riverVAO = 0;
        }

        if (riverVBO != 0)
        {
            glDeleteBuffers(1, &riverVBO);
            riverVBO = 0;
        }

        if (riverEBO != 0)
        {
            glDeleteBuffers(1, &riverEBO);
            riverEBO = 0;
        }
    }

    Terrain::~Terrain()
    {
        releaseRiverBuffers();
        if (oceanMaskTexture != 0)
            glDeleteTextures(1, &oceanMaskTexture);

        if (heightTexture != 0)
            glDeleteTextures(1, &heightTexture);
        if (vao != 0)
        {
            glDeleteVertexArrays(1, &vao);
            glDeleteBuffers(1, &vbo);
            glDeleteBuffers(1, &ebo);
        }
    }

    void Terrain::generate(
        int resolution,
        float size,
        std::uint32_t seed,
        bool ocean
    )
    {
        ++generationNumber;

        const GLsizei previousRiverIndices =
            riverIndexCount;

        riverIndexCount = 0;
        indexCount = 0;

        if (!ocean)
        {
            std::cout
                << "\n[WORLD REGENERATION]\n"
                << "Generation number: "
                << generationNumber << std::endl
                << "Seed: " << seed << std::endl
                << "Previous river triangles: "
                << previousRiverIndices / 3 << std::endl
                << "Previous draw counts reset.\n";
        }

        std::vector<Vertex> vertices;
        std::vector<std::uint32_t> indices;

        const int row = resolution + 1;

        vertices.resize(row * row);

        indices.reserve(
            resolution * resolution * 6
        );

        const float step =
            size / static_cast<float>(resolution);

        const auto generationStart =
            std::chrono::steady_clock::now();
        IslandGenerator generator(seed);

        const unsigned int workers =
            ocean
            ? 1u
            : std::clamp(
                std::thread::hardware_concurrency(),
                1u,
                4u
            );

        auto generateRows =
            [&](unsigned int worker)
        {
            for (
                int z = static_cast<int>(worker);
                z <= resolution;
                z += static_cast<int>(workers)
            )
            {
                for (int x = 0; x <= resolution; ++x)
                {
                    const float wx =
                        x * step - size * 0.5f;

                    const float wz =
                        z * step - size * 0.5f;

                    const float height =
                        ocean
                        ? 0.0f
                        : generator.heightAt(wx, wz);

                    auto& vertex =
                        vertices[z * row + x];

                    vertex.position =
                        glm::vec3(wx, height, wz);

                    vertex.normal =
                        glm::vec3(0.0f, 1.0f, 0.0f);

                    vertex.color =
                        glm::vec3(0.04f, 0.29f, 0.40f);
                }
            }
        };

        {
            std::vector<std::jthread> threads;

            threads.reserve(workers - 1);

            for (unsigned int i = 1; i < workers; ++i)
                threads.emplace_back(generateRows, i);

            generateRows(0);
        }

        if (!ocean)
        {
            std::cout
                << "\n[TERRAIN JOBS]\n"
                << "Height generation workers: "
                << workers << '\n';
        }

        if (!ocean)
        {
            std::vector<float> filtered(
                vertices.size()
            );

            for (int pass = 0; pass < 3; ++pass)
            {
                for (int z = 1; z < resolution; ++z)
                {
                    for (int x = 1; x < resolution; ++x)
                    {
                        const int i = z * row + x;

                        const float center =
                            vertices[i].position.y;

                        const float adjacent =
                            vertices[i - 1].position.y
                            + vertices[i + 1].position.y
                            + vertices[i - row].position.y
                            + vertices[i + row].position.y;

                        const float diagonal =
                            vertices[i - row - 1].position.y
                            + vertices[i - row + 1].position.y
                            + vertices[i + row - 1].position.y
                            + vertices[i + row + 1].position.y;

                        filtered[i] = (
                            center * 4.0f
                            + adjacent * 2.0f
                            + diagonal
                        ) / 16.0f;
                    }
                }

                for (int z = 1; z < resolution; ++z)
                {
                    for (int x = 1; x < resolution; ++x)
                    {
                        const int i = z * row + x;

                        vertices[i].position.y =
                            filtered[i];
                    }
                }
            }
        }


        // Determine ocean connectivity BEFORE carving rivers.
        // Freshwater channels must not become ocean flood-fill paths.
        std::vector<std::uint8_t> oceanMask;

        if (!ocean)
        {
            std::vector<float> originalHeights;

            originalHeights.reserve(vertices.size());

            for (const auto& vertex : vertices)
            {
                originalHeights.push_back(
                    vertex.position.y
                );
            }

            oceanMask = OceanConnectivity::generate(
                originalHeights,
                row,
                row,
                0.0f
            );

            const auto riverStart =
                std::chrono::steady_clock::now();

            const auto rivers =
                RiverGenerator::generate(
                    vertices,
                    oceanMask,
                    row,
                    step,
                    seed
                );

            // PLAYER WATER COLLISION V1
            collisionSurface.rebuildWater(
                oceanMask,
                rivers,
                row,
                step
            );


            riverIndexCount =
                static_cast<GLsizei>(
                    rivers.indices.size()
                );

            if (riverIndexCount > 0)
            {
                if (riverVAO == 0)
                {
                    glGenVertexArrays(1, &riverVAO);
                    glGenBuffers(1, &riverVBO);
                    glGenBuffers(1, &riverEBO);
                }

                glBindVertexArray(riverVAO);

                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    riverVBO
                );

                glBufferData(
                    GL_ARRAY_BUFFER,
                    rivers.vertices.size() * sizeof(Vertex),
                    rivers.vertices.data(),
                    GL_STATIC_DRAW
                );

                glBindBuffer(
                    GL_ELEMENT_ARRAY_BUFFER,
                    riverEBO
                );

                glBufferData(
                    GL_ELEMENT_ARRAY_BUFFER,
                    rivers.indices.size()
                        * sizeof(std::uint32_t),
                    rivers.indices.data(),
                    GL_STATIC_DRAW
                );

                glEnableVertexAttribArray(0);

                glVertexAttribPointer(
                    0, 3, GL_FLOAT, GL_FALSE,
                    sizeof(Vertex),
                    reinterpret_cast<void*>(
                        offsetof(Vertex, position)
                    )
                );

                glEnableVertexAttribArray(1);

                glVertexAttribPointer(
                    1, 3, GL_FLOAT, GL_FALSE,
                    sizeof(Vertex),
                    reinterpret_cast<void*>(
                        offsetof(Vertex, normal)
                    )
                );

                glEnableVertexAttribArray(2);

                glVertexAttribPointer(
                    2, 3, GL_FLOAT, GL_FALSE,
                    sizeof(Vertex),
                    reinterpret_cast<void*>(
                        offsetof(Vertex, color)
                    )
                );

                glBindVertexArray(0);
            }

            if (riverIndexCount == 0)
            {
                releaseRiverBuffers();

                std::cout
                    << "[WORLD CLEANUP] "
                    << "No freshwater buffers retained.\n";
            }
            else
            {
                std::cout
                    << "[WORLD CLEANUP] "
                    << "Current freshwater triangles: "
                    << riverIndexCount / 3 << std::endl;
            }

            const auto riverEnd =
                std::chrono::steady_clock::now();

            std::cout
                << "River generation + upload: "
                << std::chrono::duration<double, std::milli>(
                    riverEnd - riverStart
                ).count()
                << " ms\n";
        }

        if (!ocean)
        {
            auto getHeight =
                [&](int x, int z)
            {
                x = std::clamp(
                    x, 0, resolution
                );

                z = std::clamp(
                    z, 0, resolution
                );

                return vertices[
                    z * row + x
                ].position.y;
            };

            for (int z = 0;
                 z <= resolution;
                 ++z)
            {
                for (int x = 0;
                     x <= resolution;
                     ++x)
                {
                    auto& vertex =
                        vertices[z * row + x];

                    const float left =
                        getHeight(x - 1, z);

                    const float right =
                        getHeight(x + 1, z);

                    const float down =
                        getHeight(x, z - 1);

                    const float up =
                        getHeight(x, z + 1);

                    vertex.normal =
                        glm::normalize(
                            glm::vec3(
                                left - right,
                                2.0f * step,
                                down - up
                            )
                        );

                    vertex.color =
                        glm::vec3(0.35f, 0.42f, 0.18f);
                }
            }
        }

        for (int z = 0; z < resolution; ++z)
        {
            for (int x = 0; x < resolution; ++x)
            {
                const std::uint32_t a =
                    z * row + x;

                const std::uint32_t b = a + 1;
                const std::uint32_t c = a + row;
                const std::uint32_t d = c + 1;

                indices.insert(
                    indices.end(),
                    {a, c, b, b, c, d}
                );
            }
        }

        if (!ocean)
        {
            std::vector<float> heightData;

        if (!ocean)
        {
            float highest = -10000.0f;
            float lowest = 10000.0f;

            std::size_t landCount = 0;
            std::size_t flatCount = 0;

            for (const auto& vertex : vertices)
            {
                const float h = vertex.position.y;

                highest = std::max(highest, h);
                lowest = std::min(lowest, h);

                if (h > 0.0f)
                {
                    ++landCount;

                    if (
                        h > 1.5f
                        && vertex.normal.y > 0.9848f
                    )
                    {
                        ++flatCount;
                    }
                }
            }

            const double flatPercent =
                landCount > 0
                ? 100.0
                    * static_cast<double>(flatCount)
                    / static_cast<double>(landCount)
                : 0.0;

            const double area =
                static_cast<double>(landCount)
                * step * step;

            const auto generationEnd =
                std::chrono::steady_clock::now();

            const double generationMs =
                std::chrono::duration<
                    double,
                    std::milli
                >(
                    generationEnd - generationStart
                ).count();

            std::cout
                << "\n================================\n"
                << "[ISLAND GENERATOR V5]\n"
                << "Seed: " << seed << '\n'
                << "Type: " << generator.typeName() << '\n'
                << "Highest point: " << highest << " m\n"
                << "Lowest point: " << lowest << " m\n"
                << "Land area: " << area << " m2\n"
                << "Buildable estimate: "
                << flatPercent << " %\n"
                << "CPU generation: "
                << generationMs << " ms\n"
                << "================================\n"
                << std::flush;
        }


            // Settlement suitability analysis.
            // Largest axis-aligned square with gentle slopes.

            std::vector<int> previous(
                resolution + 1,
                0
            );

            std::vector<int> current(
                resolution + 1,
                0
            );

            int largestSquare = 0;
            int bestX = 0;
            int bestZ = 0;

            std::size_t gentleCells = 0;

            for (int z = 1; z <= resolution; ++z)
            {
                current[0] = 0;

                for (int x = 1; x <= resolution; ++x)
                {
                    const float h00 =
                        vertices[
                            (z - 1) * row + x - 1
                        ].position.y;

                    const float h10 =
                        vertices[
                            (z - 1) * row + x
                        ].position.y;

                    const float h01 =
                        vertices[
                            z * row + x - 1
                        ].position.y;

                    const float h11 =
                        vertices[
                            z * row + x
                        ].position.y;

                    const float minimumHeight =
                        std::min(
                            std::min(h00, h10),
                            std::min(h01, h11)
                        );

                    const float gradientA =
                        (h10 - h00) * (h10 - h00)
                        + (h01 - h00) * (h01 - h00);

                    const float gradientB =
                        (h11 - h01) * (h11 - h01)
                        + (h11 - h10) * (h11 - h10);

                    const float maxGradient =
                        step * 0.08748866f;

                    const bool suitable =
                        minimumHeight > 2.5f
                        && gradientA <= maxGradient * maxGradient
                        && gradientB <= maxGradient * maxGradient;

                    if (suitable)
                    {
                        ++gentleCells;

                        current[x] =
                            1 + std::min(
                                previous[x],
                                std::min(
                                    previous[x - 1],
                                    current[x - 1]
                                )
                            );

                        if (current[x] > largestSquare)
                        {
                            largestSquare = current[x];
                            bestX = x;
                            bestZ = z;
                        }
                    }
                    else
                    {
                        current[x] = 0;
                    }
                }

                previous.swap(current);
            }


            const float settlementWidth =
                static_cast<float>(largestSquare)
                * step;

            const float settlementCenterX =
                (static_cast<float>(bestX)
                 - largestSquare * 0.5f)
                * step - size * 0.5f;

            const float settlementCenterZ =
                (static_cast<float>(bestZ)
                 - largestSquare * 0.5f)
                * step - size * 0.5f;

            std::cout
                << "\n[SETTLEMENT ANALYSIS]\n"
                << "Maximum slope: 5 degrees\n"
                << "Gentle terrain: "
                << gentleCells * step * step
                / 1000000.0f
                << " km2\n"
                << "Largest continuous square: "
                << settlementWidth
                << " x "
                << settlementWidth
                << " m\n"
                << "Square area: "
                << settlementWidth * settlementWidth
                << " m2\n";

            if (largestSquare > 0)
            {
                std::cout
                    << "Center X: "
                    << settlementCenterX
                    << " Z: "
                    << settlementCenterZ
                    << '\n';
            }

            std::cout
                << "=============================\n";

            heightData.reserve(vertices.size());

            for (const auto& v : vertices)
            {
                heightData.push_back(v.position.y);
            }



            if (oceanMaskTexture == 0)
            {
                glGenTextures(
                    1,
                    &oceanMaskTexture
                );
            }

            glActiveTexture(GL_TEXTURE8);

            glBindTexture(
                GL_TEXTURE_2D,
                oceanMaskTexture
            );

            GLint oldAlignment = 4;

            glGetIntegerv(
                GL_UNPACK_ALIGNMENT,
                &oldAlignment
            );

            glPixelStorei(
                GL_UNPACK_ALIGNMENT,
                1
            );

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_R8,
                row,
                row,
                0,
                GL_RED,
                GL_UNSIGNED_BYTE,
                oceanMask.data()
            );

            glPixelStorei(
                GL_UNPACK_ALIGNMENT,
                oldAlignment
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MIN_FILTER,
                GL_LINEAR
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MAG_FILTER,
                GL_LINEAR
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_WRAP_S,
                GL_CLAMP_TO_EDGE
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_WRAP_T,
                GL_CLAMP_TO_EDGE
            );

            glActiveTexture(GL_TEXTURE0);

            if (heightTexture == 0)
            {
                glGenTextures(1, &heightTexture);
            }

            glActiveTexture(GL_TEXTURE0);

            glBindTexture(
                GL_TEXTURE_2D,
                heightTexture
            );

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_R32F,
                row,
                row,
                0,
                GL_RED,
                GL_FLOAT,
                heightData.data()
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MIN_FILTER,
                GL_LINEAR
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MAG_FILTER,
                GL_LINEAR
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_WRAP_S,
                GL_CLAMP_TO_EDGE
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_WRAP_T,
                GL_CLAMP_TO_EDGE
            );
        }

        if (!ocean)
        {
            glActiveTexture(GL_TEXTURE8);
            glBindTexture(GL_TEXTURE_2D, oceanMaskTexture);

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, heightTexture);

            std::cout
                << "[WORLD CLEANUP] Current height and ocean maps bound.\n";
        }

        indexCount =
            static_cast<GLsizei>(indices.size());

        if (vao == 0)
        {
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);
            glGenBuffers(1, &ebo);
        }

        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);

        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(Vertex),
            vertices.data(),
            GL_STATIC_DRAW
        );

        glBindBuffer(
            GL_ELEMENT_ARRAY_BUFFER,
            ebo
        );



        // PLAYER TERRAIN COLLISION SURFACE V1
        if (!ocean)
        {
            collisionSurface.rebuild(
                vertices,
                resolution,
                size
            );
        }

        // PELAGOS TERRAIN AND OCEAN CHUNKS V2

        std::cout
            << "\n[WORLD SURFACE] "
            << (ocean ? "OCEAN" : "TERRAIN")
            << "\n";

        chunkGrid.build(
            vertices,
            indices,
            resolution,
            ocean ? 16 : 24
        );

        visibility.resetLODHistory();

        indexCount = static_cast<GLsizei>(
            chunkGrid.indexCount()
        );

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(
                indices.size() * sizeof(std::uint32_t)
            ),
            indices.data(),
            GL_STATIC_DRAW
        );

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, position)
            )
        );

        glEnableVertexAttribArray(1);

        glVertexAttribPointer(
            1,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, normal)
            )
        );

        glEnableVertexAttribArray(2);

        glVertexAttribPointer(
            2,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, color)
            )
        );

        glBindVertexArray(0);
    }

    void Terrain::drawRivers() const
    {
        if (riverIndexCount <= 0)
            return;

        glBindVertexArray(riverVAO);
        glDrawElements(
            GL_TRIANGLES,
            riverIndexCount,
            GL_UNSIGNED_INT,
            nullptr
        );
        glBindVertexArray(0);
    }

    void Terrain::draw() const
    {
        glBindVertexArray(vao);

        glDrawElements(
            GL_TRIANGLES,
            indexCount,
            GL_UNSIGNED_INT,
            nullptr
        );

        glBindVertexArray(0);
    }
}
