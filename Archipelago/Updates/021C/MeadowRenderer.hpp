#pragma once

#include <GL/glew.h>
#include <SDL3/SDL.h>

#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/Visibility/Frustum.hpp"
#include "Game/World/Vegetation/Meadow/MeadowGenerator.hpp"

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
    class MeadowRenderer
    {
    public:
        MeadowRenderer()
            : shader(
                "Assets/Shaders/Vegetation/Meadow/Meadow.vert",
                "Assets/Shaders/Vegetation/Meadow/Meadow.frag"
            )
        {
            static_assert(sizeof(MeadowInstance) == 48);

            glGenVertexArrays(1, &vao);
            glBindVertexArray(vao);

            for (GLuint i = 0; i < 3; ++i)
            {
                glEnableVertexAttribArray(i);
                glVertexAttribBinding(i, 0);
            }

            glVertexAttribFormat(
                0, 4, GL_FLOAT, GL_FALSE,
                static_cast<GLuint>(
                    offsetof(MeadowInstance, rootHeight)
                )
            );

            glVertexAttribFormat(
                1, 4, GL_FLOAT, GL_FALSE,
                static_cast<GLuint>(
                    offsetof(MeadowInstance, appearance)
                )
            );

            glVertexAttribFormat(
                2, 4, GL_FLOAT, GL_FALSE,
                static_cast<GLuint>(
                    offsetof(MeadowInstance, variation)
                )
            );

            glVertexBindingDivisor(0, 1);

            glBindVertexArray(0);

            std::cout
                << "\n[MEADOW SYSTEM V1]\n"
                << "Procedural plants: ENABLED\n"
                << "Plant variants: 4\n"
                << "Geometry: GPU GENERATED\n"
                << "Chunk size: 24 m\n"
                << "Render distance: 55 m\n"
                << "Toggle key: M\n";
        }

        ~MeadowRenderer()
        {
            clear();

            if (vao != 0)
                glDeleteVertexArrays(1, &vao);
        }

        MeadowRenderer(const MeadowRenderer&) = delete;

        MeadowRenderer& operator=(
            const MeadowRenderer&
        ) = delete;

        void update(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float temperature,
            float humidity,
            const glm::vec3& camera)
        {
            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool pressed =
                keys[SDL_SCANCODE_M];

            if (pressed && !previousToggle)
            {
                enabled = !enabled;

                std::cout
                    << "[MEADOW] Plants: "
                    << (enabled ? "ON" : "OFF")
                    << std::endl;
            }

            previousToggle = pressed;

            if (!terrain.valid())
            {
                inRange = false;
                return;
            }

            if (terrain.generation() != lastGeneration ||
                seed != lastSeed ||
                temperature != lastTemperature ||
                humidity != lastHumidity)
            {
                clear();

                lastGeneration = terrain.generation();
                lastSeed = seed;
                lastTemperature = temperature;
                lastHumidity = humidity;

                peakGenerationMs = 0.0;

                std::cout
                    << "[MEADOW] World cache cleared."
                    << " Seed: " << seed
                    << std::endl;
            }

            if (!enabled)
                return;

            inRange =
                terrain.contains(camera.x, camera.z) &&
                std::abs(
                    camera.y -
                    terrain.heightAt(camera.x, camera.z)
                ) < 75.0f;

            if (!inRange)
                return;

            const int cx =
                static_cast<int>(
                    std::floor(
                        camera.x /
                        MeadowGenerator::chunkSize
                    )
                );

            const int cz =
                static_cast<int>(
                    std::floor(
                        camera.z /
                        MeadowGenerator::chunkSize
                    )
                );

            if (cx != centerX || cz != centerZ)
            {
                centerX = cx;
                centerZ = cz;

                refreshQueue(camera);
            }

            if (pending.empty())
                return;

            const auto start = Clock::now();

            const Request request = pending.back();

            pending.pop_back();

            generateChunk(
                request.x,
                request.z,
                terrain,
                seed,
                temperature,
                humidity
            );

            const double elapsed =
                std::chrono::duration<double, std::milli>(
                    Clock::now() - start
                ).count();

            peakGenerationMs =
                std::max(peakGenerationMs, elapsed);

            if (elapsed > 3.0)
            {
                std::cout
                    << "[MEADOW STREAMING SPIKE] "
                    << elapsed
                    << " ms\n";
            }

            if (pending.empty())
            {
                std::cout
                    << "[MEADOW STREAMING] Ready."
                    << " Chunks: " << chunks.size()
                    << " | Plants: " << cachedPlants
                    << " | Peak: " << peakGenerationMs
                    << " ms\n";
            }
        }

        void draw(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& camera,
            const Pelagos::Frustum& frustum)
        {
            if (!enabled || !inRange)
                return;

            const auto start = Clock::now();

            shader.use();

            shader.setMat4("uView", view);
            shader.setMat4("uProjection", projection);

            shader.setVec3(
                "uCameraPosition",
                camera
            );

            const float seconds =
                static_cast<float>(
                    SDL_GetTicks() % 10000000ULL
                ) * 0.001f;

            shader.setFloat("uTime", seconds);

            glBindVertexArray(vao);

            std::size_t visible = 0;
            std::size_t rejected = 0;
            std::size_t drawCalls = 0;

            for (const auto& entry : chunks)
            {
                const Chunk& chunk = entry.second;

                if (chunk.count == 0)
                    continue;

                if (!frustum.intersectsBox(
                    chunk.center,
                    chunk.extent,
                    1.0f))
                {
                    ++rejected;
                    continue;
                }

                const glm::vec3 delta =
                    glm::max(
                        glm::abs(camera - chunk.center)
                        - chunk.extent,
                        glm::vec3(0.0f)
                    );

                if (glm::dot(delta, delta) >
                    55.0f * 55.0f)
                {
                    ++rejected;
                    continue;
                }

                glBindVertexBuffer(
                    0,
                    chunk.buffer,
                    0,
                    sizeof(MeadowInstance)
                );

                glDrawArraysInstanced(
                    GL_TRIANGLES,
                    0,
                    108,
                    chunk.count
                );

                visible +=
                    static_cast<std::size_t>(
                        chunk.count
                    );

                ++drawCalls;
            }

            glBindVertexArray(0);

            const double elapsed =
                std::chrono::duration<double, std::milli>(
                    Clock::now() - start
                ).count();

            cpuDrawTotal += elapsed;
            ++cpuDrawSamples;

            const std::uint64_t now = SDL_GetTicks();

            if (now - lastReport >= 5000)
            {
                lastReport = now;

                const double memoryKiB =
                    static_cast<double>(
                        cachedPlants *
                        sizeof(MeadowInstance)
                    ) / 1024.0;

                std::cout
                    << "\n[MEADOW DIAGNOSTICS V1]\n"
                    << "Cached chunks: "
                    << chunks.size() << "\n"
                    << "Pending chunks: "
                    << pending.size() << "\n"
                    << "Cached plants: "
                    << cachedPlants << "\n"
                    << "Submitted plants: "
                    << visible << "\n"
                    << "Rejected chunks: "
                    << rejected << "\n"
                    << "Draw calls: "
                    << drawCalls << "\n"
                    << "Submitted triangles: "
                    << visible * 36 << "\n"
                    << "Instance data: "
                    << memoryKiB << " KiB\n"
                    << "Average CPU submission: "
                    << cpuDrawTotal /
                        static_cast<double>(cpuDrawSamples)
                    << " ms\n"
                    << "Peak chunk generation: "
                    << peakGenerationMs << " ms\n";

                cpuDrawTotal = 0.0;
                cpuDrawSamples = 0;
            }
        }

    private:
        using Clock =
            std::chrono::steady_clock;

        using Key = std::pair<int, int>;

        static constexpr int radius = 3;

        struct Chunk
        {
            GLuint buffer = 0;
            GLsizei count = 0;

            glm::vec3 center{0.0f};
            glm::vec3 extent{0.0f};
        };

        struct Request
        {
            int x;
            int z;
            float distanceSquared;
        };

        Pelagos::Shader shader;

        GLuint vao = 0;

        std::map<Key, Chunk> chunks;

        std::map<
            Key,
            std::vector<BoulderShape>
        > rockCache;

        std::vector<Request> pending;

        bool enabled = true;
        bool previousToggle = false;
        bool inRange = false;

        int centerX =
            std::numeric_limits<int>::max();

        int centerZ =
            std::numeric_limits<int>::max();

        std::uint32_t lastSeed = 0;

        std::uint64_t lastGeneration =
            std::numeric_limits<std::uint64_t>::max();

        float lastTemperature = 0.0f;
        float lastHumidity = 0.0f;

        std::uint64_t lastReport = 0;

        std::size_t cachedPlants = 0;

        double peakGenerationMs = 0.0;
        double cpuDrawTotal = 0.0;

        std::uint64_t cpuDrawSamples = 0;

        void clear()
        {
            for (auto& entry : chunks)
            {
                if (entry.second.buffer != 0)
                {
                    glDeleteBuffers(
                        1,
                        &entry.second.buffer
                    );
                }
            }

            chunks.clear();
            pending.clear();
            rockCache.clear();

            cachedPlants = 0;

            centerX =
                std::numeric_limits<int>::max();

            centerZ =
                std::numeric_limits<int>::max();

            cpuDrawTotal = 0.0;
            cpuDrawSamples = 0;
        }

        void refreshQueue(const glm::vec3& camera)
        {
            pending.clear();

            for (auto it = chunks.begin();
                 it != chunks.end();)
            {
                const int dx =
                    std::abs(it->first.first - centerX);

                const int dz =
                    std::abs(it->first.second - centerZ);

                if (dx > radius || dz > radius)
                {
                    if (it->second.buffer != 0)
                    {
                        glDeleteBuffers(
                            1,
                            &it->second.buffer
                        );
                    }

                    cachedPlants -=
                        static_cast<std::size_t>(
                            it->second.count
                        );

                    it = chunks.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            for (auto it = rockCache.begin();
                 it != rockCache.end();)
            {
                const int dx =
                    std::abs(it->first.first - centerX);

                const int dz =
                    std::abs(it->first.second - centerZ);

                if (dx > radius + 1 ||
                    dz > radius + 1)
                {
                    it = rockCache.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            constexpr float size =
                MeadowGenerator::chunkSize;

            for (int dz = -radius;
                 dz <= radius;
                 ++dz)
            {
                for (int dx = -radius;
                     dx <= radius;
                     ++dx)
                {
                    const int x = centerX + dx;
                    const int z = centerZ + dz;

                    if (chunks.contains({x, z}))
                        continue;

                    const float wx =
                        (static_cast<float>(x) + 0.5f)
                        * size;

                    const float wz =
                        (static_cast<float>(z) + 0.5f)
                        * size;

                    const float distanceX =
                        wx - camera.x;

                    const float distanceZ =
                        wz - camera.z;

                    pending.push_back({
                        x,
                        z,
                        distanceX * distanceX +
                        distanceZ * distanceZ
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

        const std::vector<BoulderShape>& rocksAt(
            int x,
            int z,
            std::uint32_t seed,
            const TerrainSurface& terrain)
        {
            const Key key{x, z};

            const auto cached = rockCache.find(key);

            if (cached != rockCache.end())
                return cached->second;

            auto& rockList = rockCache[key];

            const auto objects =
                StoneGenerator::generate(
                    x, z, seed, terrain
                );

            for (const auto& object : objects)
            {
                if (object.id.kind !=
                    EnvironmentKind::Boulder)
                {
                    continue;
                }

                rockList.push_back(
                    BoulderShape::fromStone(
                        object.instance
                    )
                );
            }

            return rockList;
        }

        void generateChunk(
            int x,
            int z,
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float temperature,
            float humidity)
        {
            const Key key{x, z};

            if (chunks.contains(key))
                return;

            std::vector<BoulderShape> rocks;

            for (int dz = -1; dz <= 1; ++dz)
            {
                for (int dx = -1; dx <= 1; ++dx)
                {
                    const auto& localRocks =
                        rocksAt(
                            x + dx,
                            z + dz,
                            seed,
                            terrain
                        );

                    rocks.insert(
                        rocks.end(),
                        localRocks.begin(),
                        localRocks.end()
                    );
                }
            }

            const auto plants =
                MeadowGenerator::generate(
                    x,
                    z,
                    seed,
                    temperature,
                    humidity,
                    terrain,
                    rocks
                );

            Chunk chunk;

            if (!plants.empty())
            {
                glm::vec3 minimum(
                    std::numeric_limits<float>::max()
                );

                glm::vec3 maximum(
                    std::numeric_limits<float>::lowest()
                );

                for (const auto& plant : plants)
                {
                    const glm::vec3 root(
                        plant.rootHeight
                    );

                    minimum =
                        glm::min(
                            minimum,
                            root -
                            glm::vec3(
                                0.65f, 0.10f, 0.65f
                            )
                        );

                    maximum =
                        glm::max(
                            maximum,
                            root +
                            glm::vec3(
                                0.65f,
                                plant.rootHeight.w + 0.20f,
                                0.65f
                            )
                        );
                }

                chunk.center =
                    (minimum + maximum) * 0.5f;

                chunk.extent =
                    (maximum - minimum) * 0.5f;

                chunk.count =
                    static_cast<GLsizei>(
                        plants.size()
                    );

                glGenBuffers(1, &chunk.buffer);

                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    chunk.buffer
                );

                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(
                        plants.size() *
                        sizeof(MeadowInstance)
                    ),
                    plants.data(),
                    GL_STATIC_DRAW
                );

                glBindBuffer(GL_ARRAY_BUFFER, 0);

                cachedPlants += plants.size();
            }

            chunks.emplace(key, chunk);
        }
    };
}
