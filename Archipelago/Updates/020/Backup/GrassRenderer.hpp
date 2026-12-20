#pragma once

#include "Game/World/Vegetation/GrassGenerator.hpp"
#include "Engine/Renderer/Shader.hpp"

#include <GL/glew.h>
#include <SDL3/SDL.h>

#include <glm/glm.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <utility>
#include <vector>

namespace Archipelago
{
    class GrassRenderer
    {
    public:
        GrassRenderer()
            : shader(
                "Assets/Shaders/Vegetation/Grass.vert",
                "Assets/Shaders/Vegetation/Grass.frag")
        {
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &instanceBuffer);

            glBindVertexArray(vao);

            glBindBuffer(
                GL_ARRAY_BUFFER,
                instanceBuffer
            );

            configureAttribute(
                0,
                offsetof(GrassInstance, rootHeight)
            );

            configureAttribute(
                1,
                offsetof(GrassInstance, appearance)
            );

            configureAttribute(
                2,
                offsetof(GrassInstance, surface)
            );

            glBindVertexArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0);

            staging.reserve(
                (radius * 2 + 1) *
                (radius * 2 + 1) *
                GrassGenerator::gridResolution *
                GrassGenerator::gridResolution
            );

            std::cout
                << "\n[VEGETATION SYSTEM V1]\n"
                << "Procedural grass: ENABLED\n"
                << "GPU instancing: ENABLED\n"
                << "Chunk caching: ENABLED\n"
                << "Climate distribution: ENABLED\n"
                << "Wind animation: ENABLED\n"
                << "Distance rejection: ENABLED\n"
                << "Chunk size: 8 m\n"
                << "Grass render distance: 37 m\n"
                << "Toggle vegetation: F10\n"
                << std::endl;
        }

        ~GrassRenderer()
        {
            if (instanceBuffer != 0)
            {
                glDeleteBuffers(
                    1,
                    &instanceBuffer
                );
            }

            if (vao != 0)
            {
                glDeleteVertexArrays(
                    1,
                    &vao
                );
            }
        }

        GrassRenderer(const GrassRenderer&) = delete;

        GrassRenderer& operator=(
            const GrassRenderer&) = delete;

        void update(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float temperature,
            float humidity,
            const glm::vec3& camera)
        {
            handleInput();

            if (!terrain.valid())
            {
                inRange = false;
                return;
            }

            if (terrain.generation() != lastGeneration ||
                seed != lastSeed)
            {
                reset();

                lastGeneration = terrain.generation();
                lastSeed = seed;

                std::cout
                    << "[VEGETATION] World cache reset. Seed: "
                    << seed
                    << std::endl;
            }

            if (!enabled)
            {
                return;
            }

            if (!terrain.contains(camera.x, camera.z))
            {
                inRange = false;
                return;
            }

            const float localGround =
                terrain.heightAt(
                    camera.x,
                    camera.z
                );

            if (std::abs(camera.y - localGround) > 65.0f)
            {
                inRange = false;
                return;
            }

            inRange = true;

            const int centerX = static_cast<int>(
                std::floor(
                    camera.x / GrassGenerator::chunkSize
                )
            );

            const int centerZ = static_cast<int>(
                std::floor(
                    camera.z / GrassGenerator::chunkSize
                )
            );

            if (centerX == lastCenterX &&
                centerZ == lastCenterZ)
            {
                return;
            }

            const auto begin =
                std::chrono::steady_clock::now();

            lastCenterX = centerX;
            lastCenterZ = centerZ;

            std::size_t generated = 0;

            for (auto it = chunks.begin();
                 it != chunks.end();)
            {
                const int dx =
                    it->first.first - centerX;

                const int dz =
                    it->first.second - centerZ;

                if (!chunkRequired(dx, dz))
                {
                    it = chunks.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            for (int z = centerZ - radius;
                 z <= centerZ + radius;
                 ++z)
            {
                for (int x = centerX - radius;
                     x <= centerX + radius;
                     ++x)
                {
                    if (!chunkRequired(
                        x - centerX,
                        z - centerZ))
                    {
                        continue;
                    }

                    const auto key =
                        std::make_pair(x, z);

                    if (chunks.contains(key))
                    {
                        continue;
                    }

                    chunks.emplace(
                        key,
                        GrassGenerator::generate(
                            x,
                            z,
                            seed,
                            temperature,
                            humidity,
                            terrain
                        )
                    );

                    ++generated;
                }
            }

            staging.clear();

            for (const auto& chunk : chunks)
            {
                const auto& instances =
                    chunk.second;

                staging.insert(
                    staging.end(),
                    instances.begin(),
                    instances.end()
                );
            }

            instanceCount =
                static_cast<GLsizei>(staging.size());

            const auto bytes =
                static_cast<GLsizeiptr>(
                    staging.size() *
                    sizeof(GrassInstance)
                );

            if (instanceCount > 0)
            {
                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    instanceBuffer
                );

                glBufferData(
                    GL_ARRAY_BUFFER,
                    bytes,
                    staging.data(),
                    GL_STREAM_DRAW
                );

                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    0
                );
            }

            const auto end =
                std::chrono::steady_clock::now();

            const double elapsed =
                std::chrono::duration<double, std::milli>(
                    end - begin
                ).count();

            if (firstReport ||
                generated > 30 ||
                elapsed > 8.0)
            {
                std::cout
                    << "\n[GRASS STREAMING]\n"
                    << "Active chunks: "
                    << chunks.size() << '\n'
                    << "New chunks: "
                    << generated << '\n'
                    << "Grass instances: "
                    << instanceCount << '\n'
                    << "Grass blades submitted: "
                    << instanceCount * bladesPerInstance
                    << '\n'
                    << "Instance buffer: "
                    << static_cast<double>(bytes)
                        / 1048576.0
                    << " MiB\n"
                    << "Streaming CPU time: "
                    << elapsed << " ms\n"
                    << "Draw calls when visible: "
                    << (instanceCount > 0 ? 1 : 0)
                    << std::endl;

                firstReport = false;
            }
        }

        void draw(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& camera)
        {
            if (!enabled ||
                !inRange ||
                instanceCount <= 0)
            {
                return;
            }

            shader.use();

            shader.setMat4(
                "uView",
                view
            );

            shader.setMat4(
                "uProjection",
                projection
            );

            shader.setVec3(
                "uCameraPosition",
                camera
            );

            shader.setFloat(
                "uTime",
                static_cast<float>(
                    SDL_GetTicks() * 0.001
                )
            );

            glBindVertexArray(vao);

            glDrawArraysInstanced(
                GL_TRIANGLES,
                0,
                bladesPerInstance * 3,
                instanceCount
            );

            glBindVertexArray(0);
        }

    private:
        static constexpr int radius = 5;
        static constexpr int bladesPerInstance = 5;

        Pelagos::Shader shader;

        GLuint vao = 0;
        GLuint instanceBuffer = 0;

        GLsizei instanceCount = 0;

        bool enabled = true;
        bool previousToggle = false;
        bool inRange = false;
        bool firstReport = true;

        std::uint64_t lastGeneration =
            std::numeric_limits<std::uint64_t>::max();

        std::uint32_t lastSeed = 0;

        int lastCenterX =
            std::numeric_limits<int>::max();

        int lastCenterZ =
            std::numeric_limits<int>::max();

        std::map<
            std::pair<int, int>,
            std::vector<GrassInstance>
        > chunks;

        std::vector<GrassInstance> staging;

        static bool chunkRequired(int dx, int dz)
        {
            dx = std::abs(dx);
            dz = std::abs(dz);

            if (dx > radius || dz > radius)
            {
                return false;
            }

            const int gapX =
                std::max(dx - 1, 0);

            const int gapZ =
                std::max(dz - 1, 0);

            constexpr float size =
                GrassGenerator::chunkSize;

            constexpr float distance = 37.5f;

            const float distanceSquared =
                static_cast<float>(
                    gapX * gapX + gapZ * gapZ
                ) * size * size;

            return distanceSquared <=
                distance * distance;
        }

        static void configureAttribute(
            GLuint location,
            std::size_t offset)
        {
            glEnableVertexAttribArray(location);

            glVertexAttribPointer(
                location,
                4,
                GL_FLOAT,
                GL_FALSE,
                sizeof(GrassInstance),
                reinterpret_cast<const void*>(offset)
            );

            glVertexAttribDivisor(location, 1);
        }

        void reset()
        {
            chunks.clear();
            staging.clear();

            instanceCount = 0;
            inRange = false;
            firstReport = true;

            lastCenterX =
                std::numeric_limits<int>::max();

            lastCenterZ =
                std::numeric_limits<int>::max();
        }

        void handleInput()
        {
            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool pressed =
                keys[SDL_SCANCODE_F10];

            if (pressed && !previousToggle)
            {
                enabled = !enabled;

                std::cout
                    << "[VEGETATION] Grass: "
                    << (enabled ? "ON" : "OFF")
                    << std::endl;
            }

            previousToggle = pressed;
        }
    };
}
