#include "Game/World/Terrain.hpp"

#include <glm/gtc/noise.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace
{
    std::uint32_t mixSeed(std::uint32_t x)
    {
        x ^= x >> 16;
        x *= 0x7feb352du;
        x ^= x >> 15;
        x *= 0x846ca68bu;
        x ^= x >> 16;
        return x;
    }

    float fbm(glm::vec2 p, int octaves = 5)
    {
        float result = 0.0f;
        float amplitude = 0.5f;

        for (int i = 0; i < octaves; ++i)
        {
            result += glm::simplex(p) * amplitude;

            p = glm::vec2(
                0.8f * p.x - 0.6f * p.y,
                0.6f * p.x + 0.8f * p.y
            ) * 2.03f;

            amplitude *= 0.49f;
        }

        return result;
    }

    float heightAt(
        float x,
        float z,
        const glm::vec2& offset
    )
    {
        const glm::vec2 world(x, z);

        const glm::vec2 p =
            world * 0.0045f + offset;

        const glm::vec2 warp(
            fbm(p * 1.3f + glm::vec2(8.1f, 2.4f), 3),
            fbm(p * 1.3f + glm::vec2(3.7f, 7.8f), 3)
        );

        const glm::vec2 warped =
            world + warp * 62.0f;

        const float angle =
            offset.x * 0.47f;

        const float c = std::cos(angle);
        const float s = std::sin(angle);

        glm::vec2 rotated(
            c * warped.x - s * warped.y,
            s * warped.x + c * warped.y
        );

        const float aspect =
            0.82f + 0.18f * std::sin(offset.y);

        rotated.x /= aspect;
        rotated.y *= 0.95f;

        const float islandNoise =
            fbm(p * 1.2f, 4);

        const float coastlineDetail =
            fbm(p * 4.3f, 3);

        const float radius =
            215.0f
            + islandNoise * 80.0f
            + coastlineDetail * 17.0f;

        const float inland =
            radius - glm::length(rotated);

        const float coastMask =
            glm::smoothstep(
                -8.0f,
                48.0f,
                inland
            );

        const float mountainMask =
            glm::smoothstep(
                -0.10f,
                0.42f,
                fbm(
                    p * 0.88f
                    + glm::vec2(12.7f, 44.1f),
                    4
                )
            );

        const float mountainDistance =
            glm::smoothstep(
                42.0f,
                145.0f,
                inland
            );

        const float ridge =
            1.0f - std::abs(
                fbm(
                    p * 1.65f + warp * 0.32f,
                    5
                )
            );

        const float mountainHeight =
            20.0f
            + 115.0f * mountainMask;

        const float mountain =
            mountainDistance
            * mountainHeight
            * std::pow(
                std::max(ridge, 0.0f),
                2.4f
            );

        const float plains =
            5.5f
            + fbm(p * 2.5f, 4) * 6.0f
            + fbm(p * 8.0f, 3) * 1.1f;

        const float beach =
            std::clamp(
                inland * 0.095f,
                -24.0f,
                4.5f
            );

        const float seabed =
            std::max(
                -38.0f,
                inland * 0.20f
            );

        const float shore =
            glm::mix(
                seabed,
                beach,
                glm::smoothstep(
                    -32.0f,
                    -3.0f,
                    inland
                )
            );

        const float surface =
            glm::mix(
                shore,
                plains,
                coastMask
            );

        const float edge =
            1.0f - glm::smoothstep(
                275.0f,
                317.0f,
                std::max(
                    std::abs(x),
                    std::abs(z)
                )
            );

        return glm::mix(
            -38.0f,
            surface + mountain,
            edge
        );
    }

    glm::vec3 terrainColor(
        float height,
        float upward
    )
    {
        const glm::vec3 sand(
            0.78f, 0.69f, 0.50f
        );

        const glm::vec3 grass(
            0.24f, 0.34f, 0.145f
        );

        const glm::vec3 rock(
            0.38f, 0.36f, 0.32f
        );

        const glm::vec3 mountain(
            0.44f, 0.43f, 0.41f
        );

        glm::vec3 color = glm::mix(
            sand,
            grass,
            glm::smoothstep(
                1.4f,
                4.5f,
                height
            )
        );

        color = glm::mix(
            color,
            rock,
            1.0f - glm::smoothstep(
                0.60f,
                0.90f,
                upward
            )
        );

        color = glm::mix(
            color,
            mountain,
            glm::smoothstep(
                55.0f,
                110.0f,
                height
            )
        );

        return color;
    }
}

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

        const auto hashedSeed = mixSeed(seed);
        const glm::vec2 seedOffset(
            static_cast<float>(hashedSeed & 65535u) * 0.0031f,
            static_cast<float>(hashedSeed >> 16) * 0.0031f
        );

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
                    : heightAt(
                        wx,
                        wz,
                        seedOffset
                    );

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
                        terrainColor(
                            vertex.position.y,
                            vertex.normal.y
                        );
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
