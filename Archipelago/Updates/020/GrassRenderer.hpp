#pragma once

#include "Game/World/Vegetation/GrassGenerator.hpp"
#include "Engine/Renderer/Shader.hpp"

#include <GL/glew.h>
#include <SDL3/SDL.h>

#include <glm/glm.hpp>

#include <algorithm>
#include <array>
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

            glBindVertexArray(vao);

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

            glVertexBindingDivisor(0, 1);

            glBindVertexArray(0);

            pending.reserve(400);
            recycled.reserve(400);

            std::cout
                << "\n[VEGETATION SYSTEM V2]\n"
                << "Micro grass: ENABLED\n"
                << "Medium grass: ENABLED\n"
                << "Wild grass: ENABLED\n"
                << "GPU instancing: ENABLED\n"
                << "Vegetation LOD: ENABLED\n"
                << "Vegetation frustum culling: ENABLED\n"
                << "Incremental streaming: ENABLED\n"
                << "GPU buffer recycling: ENABLED\n"
                << "Near blades per instance: 125\n"
                << "Middle blades per instance: 25\n"
                << "Far blades per instance: 5\n"
                << "Maximum distance: 70 m\n"
                << "Toggle grass: F10\n"
                << std::endl;
        }

        ~GrassRenderer()
        {
            for (auto& entry : chunks)
            {
                if (entry.second.buffer != 0)
                {
                    glDeleteBuffers(
                        1, &entry.second.buffer
                    );
                }
            }

            if (!recycled.empty())
            {
                glDeleteBuffers(
                    static_cast<GLsizei>(recycled.size()),
                    recycled.data()
                );
            }

            if (vao != 0)
            {
                glDeleteVertexArrays(1, &vao);
            }
        }

        GrassRenderer(const GrassRenderer&) = delete;

        GrassRenderer& operator=(
            const GrassRenderer&) = delete;

        bool active() const
        {
            return enabled;
        }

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
                    << "[GRASS V2] Cache reset. Seed: "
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

            const float ground =
                terrain.heightAt(camera.x, camera.z);

            if (std::abs(camera.y - ground) > 105.0f)
            {
                inRange = false;
                return;
            }

            inRange = true;

            const int cx = static_cast<int>(
                std::floor(camera.x / chunkSize)
            );

            const int cz = static_cast<int>(
                std::floor(camera.z / chunkSize)
            );

            if (cx != lastCenterX ||
                cz != lastCenterZ)
            {
                lastCenterX = cx;
                lastCenterZ = cz;

                refreshQueue(cx, cz, camera);
            }

            if (pending.empty())
            {
                return;
            }

            const auto begin =
                std::chrono::steady_clock::now();

            int generated = 0;

            while (!pending.empty() &&
                   generated < maxChunksPerFrame)
            {
                const Request request = pending.back();
                pending.pop_back();

                const auto key = std::make_pair(
                    request.x,
                    request.z
                );

                if (chunks.contains(key))
                {
                    continue;
                }

                auto instances = GrassGenerator::generate(
                    request.x,
                    request.z,
                    seed,
                    temperature,
                    humidity,
                    terrain
                );

                uploadChunk(
                    request.x,
                    request.z,
                    instances
                );

                ++generated;

                const double elapsed =
                    millisecondsSince(begin);

                if (elapsed >= streamingBudgetMs)
                {
                    break;
                }
            }

            const double elapsed =
                millisecondsSince(begin);

            maximumStreamingMs = std::max(
                maximumStreamingMs,
                elapsed
            );

            totalStreamingMs += elapsed;
            totalGenerated += generated;

            if (elapsed > 4.0)
            {
                std::cout
                    << "[GRASS STREAMING SPIKE] "
                    << elapsed << " ms | "
                    << generated << " chunks"
                    << std::endl;
            }

            if (pending.empty() && initialLoading)
            {
                initialLoading = false;

                std::cout
                    << "\n[GRASS STREAMING V2]\n"
                    << "Initial local streaming complete.\n"
                    << "Cached chunks: "
                    << chunks.size() << '\n'
                    << "Generated chunks: "
                    << totalGenerated << '\n'
                    << "Total streaming CPU time: "
                    << totalStreamingMs << " ms\n"
                    << "Maximum streaming frame cost: "
                    << maximumStreamingMs << " ms\n"
                    << std::endl;
            }
        }

        void draw(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& camera)
        {
            if (!enabled || !inRange || chunks.empty())
            {
                return;
            }

            const glm::mat4 matrix =
                projection * view;

            const auto planes =
                extractPlanes(matrix);

            shader.use();

            shader.setMat4("uView", view);
            shader.setMat4("uProjection", projection);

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

            std::size_t drawCalls = 0;
            std::size_t nearChunks = 0;
            std::size_t middleChunks = 0;
            std::size_t farChunks = 0;

            std::size_t rejected = 0;
            std::size_t instances = 0;
            std::size_t blades = 0;

            for (const auto& entry : chunks)
            {
                const Chunk& chunk = entry.second;

                if (chunk.count == 0 ||
                    chunk.buffer == 0)
                {
                    continue;
                }

                const glm::vec3 delta = glm::max(
                    glm::abs(camera - chunk.center)
                        - chunk.extent,
                    glm::vec3(0.0f)
                );

                const float distanceSquared =
                    glm::dot(delta, delta);

                if (distanceSquared > 70.0f * 70.0f)
                {
                    ++rejected;
                    continue;
                }

                if (!visible(
                    planes,
                    chunk.center,
                    chunk.extent))
                {
                    ++rejected;
                    continue;
                }

                int bladeCount;

                if (distanceSquared < 13.0f * 13.0f)
                {
                    bladeCount = 125;
                    ++nearChunks;
                }
                else if (
                    distanceSquared < 35.0f * 35.0f)
                {
                    bladeCount = 25;
                    ++middleChunks;
                }
                else
                {
                    bladeCount = 5;
                    ++farChunks;
                }

                glBindVertexBuffer(
                    0,
                    chunk.buffer,
                    0,
                    sizeof(GrassInstance)
                );

                glDrawArraysInstanced(
                    GL_TRIANGLES,
                    0,
                    bladeCount * 3,
                    chunk.count
                );

                ++drawCalls;

                instances +=
                    static_cast<std::size_t>(chunk.count);

                blades +=
                    static_cast<std::size_t>(chunk.count)
                    * static_cast<std::size_t>(bladeCount);
            }

            glBindVertexArray(0);

            const std::uint64_t now = SDL_GetTicks();

            if (now - lastReport >= 5000)
            {
                lastReport = now;

                std::size_t cachedInstances = 0;

                for (const auto& entry : chunks)
                {
                    cachedInstances +=
                        static_cast<std::size_t>(
                            entry.second.count
                        );
                }

                std::cout
                    << "\n[GRASS V2 DIAGNOSTICS]\n"
                    << "Cached chunks: "
                    << chunks.size() << '\n'
                    << "Pending chunks: "
                    << pending.size() << '\n'
                    << "LOD0 chunks: "
                    << nearChunks << '\n'
                    << "LOD1 chunks: "
                    << middleChunks << '\n'
                    << "LOD2 chunks: "
                    << farChunks << '\n'
                    << "Rejected nonempty chunks: "
                    << rejected << '\n'
                    << "Submitted instances: "
                    << instances << '\n'
                    << "Submitted blades: "
                    << blades << '\n'
                    << "Draw calls: "
                    << drawCalls << '\n'
                    << "Active instance data: "
                    << static_cast<double>(
                        cachedInstances *
                        sizeof(GrassInstance)
                    ) / 1048576.0
                    << " MiB\n"
                    << "Recycled buffers: "
                    << recycled.size() << '\n'
                    << "Peak streaming cost since reset: "
                    << maximumStreamingMs
                    << " ms\n"
                    << std::endl;
            }
        }

    private:
        static constexpr float chunkSize = 8.0f;

        static constexpr int radius = 9;

        static constexpr int maxChunksPerFrame = 8;

        static constexpr double streamingBudgetMs = 1.25;

        struct Chunk
        {
            GLuint buffer = 0;
            GLsizei count = 0;

            glm::vec3 center{0.0f};
            glm::vec3 extent{0.0f};
        };

        struct Request
        {
            int x = 0;
            int z = 0;

            float distanceSquared = 0.0f;
        };

        using Planes = std::array<glm::vec4, 6>;

        Pelagos::Shader shader;

        GLuint vao = 0;

        bool enabled = true;
        bool previousToggle = false;
        bool inRange = false;
        bool initialLoading = true;

        std::uint32_t lastSeed = 0;

        std::uint64_t lastGeneration =
            std::numeric_limits<std::uint64_t>::max();

        std::uint64_t lastReport = 0;

        int lastCenterX =
            std::numeric_limits<int>::max();

        int lastCenterZ =
            std::numeric_limits<int>::max();

        double maximumStreamingMs = 0.0;
        double totalStreamingMs = 0.0;

        std::size_t totalGenerated = 0;

        std::map<
            std::pair<int, int>,
            Chunk
        > chunks;

        std::vector<Request> pending;
        std::vector<GLuint> recycled;

        static double millisecondsSince(
            std::chrono::steady_clock::time_point begin)
        {
            return std::chrono::duration<double, std::milli>(
                std::chrono::steady_clock::now() - begin
            ).count();
        }

        static void configureAttribute(
            GLuint location,
            std::size_t offset)
        {
            glEnableVertexAttribArray(location);

            glVertexAttribFormat(
                location,
                4,
                GL_FLOAT,
                GL_FALSE,
                static_cast<GLuint>(offset)
            );

            glVertexAttribBinding(
                location,
                0
            );
        }

        static bool chunkRequired(int dx, int dz)
        {
            dx = std::abs(dx);
            dz = std::abs(dz);

            if (dx > radius || dz > radius)
            {
                return false;
            }

            const int gapX = std::max(dx - 1, 0);
            const int gapZ = std::max(dz - 1, 0);

            const float d2 =
                static_cast<float>(
                    gapX * gapX + gapZ * gapZ
                ) * chunkSize * chunkSize;

            return d2 <= 71.0f * 71.0f;
        }

        void refreshQueue(
            int cx,
            int cz,
            const glm::vec3& camera)
        {
            for (auto it = chunks.begin();
                 it != chunks.end();)
            {
                const int dx =
                    it->first.first - cx;

                const int dz =
                    it->first.second - cz;

                if (!chunkRequired(dx, dz))
                {
                    recycle(it->second);
                    it = chunks.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            pending.clear();

            for (int z = cz - radius;
                 z <= cz + radius;
                 ++z)
            {
                for (int x = cx - radius;
                     x <= cx + radius;
                     ++x)
                {
                    if (!chunkRequired(x - cx, z - cz))
                    {
                        continue;
                    }

                    const auto key =
                        std::make_pair(x, z);

                    if (chunks.contains(key))
                    {
                        continue;
                    }

                    const float dx =
                        (static_cast<float>(x) + 0.5f)
                        * chunkSize - camera.x;

                    const float dz =
                        (static_cast<float>(z) + 0.5f)
                        * chunkSize - camera.z;

                    pending.push_back({
                        x,
                        z,
                        dx * dx + dz * dz
                    });
                }
            }

            std::sort(
                pending.begin(),
                pending.end(),
                [](const Request& a, const Request& b)
                {
                    return a.distanceSquared >
                           b.distanceSquared;
                }
            );
        }

        GLuint acquireBuffer()
        {
            if (!recycled.empty())
            {
                const GLuint buffer =
                    recycled.back();

                recycled.pop_back();

                return buffer;
            }

            GLuint buffer = 0;

            glGenBuffers(1, &buffer);

            return buffer;
        }

        void recycle(Chunk& chunk)
        {
            if (chunk.buffer != 0)
            {
                recycled.push_back(chunk.buffer);

                chunk.buffer = 0;
            }

            chunk.count = 0;
        }

        void uploadChunk(
            int x,
            int z,
            const std::vector<GrassInstance>& data)
        {
            Chunk chunk{};

            if (!data.empty())
            {
                float low =
                    std::numeric_limits<float>::max();

                float high =
                    std::numeric_limits<float>::lowest();

                for (const auto& instance : data)
                {
                    low = std::min(
                        low,
                        instance.rootHeight.y
                    );

                    high = std::max(
                        high,
                        instance.rootHeight.y
                    );
                }

                low -= 1.0f;
                high += 1.3f;

                chunk.center = glm::vec3(
                    (static_cast<float>(x) + 0.5f)
                        * chunkSize,
                    (low + high) * 0.5f,
                    (static_cast<float>(z) + 0.5f)
                        * chunkSize
                );

                chunk.extent = glm::vec3(
                    chunkSize * 0.5f + 1.0f,
                    (high - low) * 0.5f,
                    chunkSize * 0.5f + 1.0f
                );

                chunk.buffer = acquireBuffer();

                chunk.count = static_cast<GLsizei>(
                    data.size()
                );

                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    chunk.buffer
                );

                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(
                        data.size() * sizeof(GrassInstance)
                    ),
                    data.data(),
                    GL_STATIC_DRAW
                );

                glBindBuffer(GL_ARRAY_BUFFER, 0);
            }

            chunks.emplace(
                std::make_pair(x, z),
                chunk
            );
        }

        static Planes extractPlanes(
            const glm::mat4& matrix)
        {
            const glm::mat4 rows =
                glm::transpose(matrix);

            Planes planes{
                rows[3] + rows[0],
                rows[3] - rows[0],
                rows[3] + rows[1],
                rows[3] - rows[1],
                rows[3] + rows[2],
                rows[3] - rows[2]
            };

            for (auto& plane : planes)
            {
                const float length =
                    glm::length(glm::vec3(plane));

                if (length > 0.000001f)
                {
                    plane /= length;
                }
            }

            return planes;
        }

        static bool visible(
            const Planes& planes,
            const glm::vec3& center,
            const glm::vec3& extent)
        {
            for (const auto& plane : planes)
            {
                const glm::vec3 normal(plane);

                const float distance =
                    glm::dot(normal, center) + plane.w;

                const float bound =
                    glm::dot(glm::abs(normal), extent);

                if (distance + bound < -0.5f)
                {
                    return false;
                }
            }

            return true;
        }

        void reset()
        {
            for (auto& entry : chunks)
            {
                recycle(entry.second);
            }

            chunks.clear();
            pending.clear();

            inRange = false;
            initialLoading = true;

            maximumStreamingMs = 0.0;
            totalStreamingMs = 0.0;
            totalGenerated = 0;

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
                    << "[GRASS V2] Vegetation: "
                    << (enabled ? "ON" : "OFF")
                    << std::endl;
            }

            previousToggle = pressed;
        }
    };
}
