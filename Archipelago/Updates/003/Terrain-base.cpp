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
    Terrain::~Terrain()
    {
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

        for (int z = 0; z <= resolution; ++z)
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
                    glm::vec3(
                        0.04f,
                        0.29f,
                        0.40f
                    );
            }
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

            heightData.reserve(vertices.size());

            for (const auto& v : vertices)
            {
                heightData.push_back(v.position.y);
            }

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

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            indices.size()
                * sizeof(std::uint32_t),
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
