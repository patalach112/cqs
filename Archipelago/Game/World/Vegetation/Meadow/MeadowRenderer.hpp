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
            glGenBuffers(1, &streamBuffer);
            visiblePlants.reserve(2048);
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
                << "\n[MEADOW SYSTEM V2.2]\n"
                << "Procedural plants: ENABLED\n"
                << "Plant variants: 9\n"
                << "Geometry: GPU GENERATED\n"
                << "Chunk size: 24 m\n"
                << "Render distance: 55 m\n"
                << "Toggle key: M\n";
        }

        ~MeadowRenderer()
        {
            clear();

            if (streamBuffer != 0)
                glDeleteBuffers(1, &streamBuffer);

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

                const auto queueStart = Clock::now();
                refreshQueue(camera);
                const double queueMs =
                    std::chrono::duration<double, std::milli>(
                        Clock::now() - queueStart
                    ).count();
                peakQueueMs = std::max(peakQueueMs, queueMs);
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
                    << "[MEADOW CPU STREAMING SPIKE] "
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

            const auto begin = Clock::now();

            visiblePlants.clear();

            std::size_t rejectedChunks = 0;
            std::size_t rejectedPlants = 0;

            constexpr float maxDistance = 55.0f;

            constexpr float maxDistanceSquared =
                maxDistance * maxDistance;

            for (const auto& entry : chunks)
            {
                const Chunk& chunk = entry.second;

                if (chunk.plants.empty())
                    continue;

                if (!frustum.intersectsBox(
                    chunk.center,
                    chunk.extent,
                    1.0f))
                {
                    ++rejectedChunks;
                    continue;
                }

                const glm::vec3 delta =
                    glm::max(
                        glm::abs(camera - chunk.center)
                        - chunk.extent,
                        glm::vec3(0.0f)
                    );

                if (glm::dot(delta, delta) >
                    maxDistanceSquared)
                {
                    ++rejectedChunks;
                    continue;
                }

                for (const auto& plant : chunk.plants)
                {
                    const glm::vec3 position(
                        plant.rootHeight
                    );

                    const glm::vec3 difference =
                        position - camera;

                    if (glm::dot(difference, difference) >
                        maxDistanceSquared)
                    {
                        ++rejectedPlants;
                        continue;
                    }

                    if (!frustum.intersectsSphere(
                        position,
                        2.60f))
                    {
                        ++rejectedPlants;
                        continue;
                    }

                    visiblePlants.push_back(plant);
                }
            }

            // PELAGOS VEGETATION GEOMETRY GROUPS

            constexpr GLsizei regularVertices = 108;
            constexpr GLsizei shrubVertices = 5664;

            const auto shrubBegin =
                std::partition(
                    visiblePlants.begin(),
                    visiblePlants.end(),
                    [](const MeadowInstance& plant)
                    {
                        return plant.appearance.x < 7.5f;
                    }
                );

            const std::size_t regularCount =
                static_cast<std::size_t>(
                    shrubBegin - visiblePlants.begin()
                );

            const std::size_t shrubCount =
                visiblePlants.size() - regularCount;

            const std::size_t vegetationDrawCalls =
                (regularCount > 0 ? 1u : 0u) +
                (shrubCount > 0 ? 1u : 0u);

            const std::size_t submittedTriangles =
                regularCount *
                static_cast<std::size_t>(
                    regularVertices / 3
                ) +
                shrubCount *
                static_cast<std::size_t>(
                    shrubVertices / 3
                );

            const auto visibilityFinished =
                Clock::now();

            const double visibilityMs =
                std::chrono::duration<double, std::milli>(
                    visibilityFinished - begin
                ).count();

            double uploadMs = 0.0;
            double submissionMs = 0.0;

            if (!visiblePlants.empty())
            {
                const auto uploadStart =
                    Clock::now();

                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    streamBuffer
                );

                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(
                        visiblePlants.size() *
                        sizeof(MeadowInstance)
                    ),
                    visiblePlants.data(),
                    GL_STREAM_DRAW
                );

                glBindBuffer(GL_ARRAY_BUFFER, 0);

                const auto uploadEnd = Clock::now();

                uploadMs =
                    std::chrono::duration<
                        double,
                        std::milli
                    >(
                        uploadEnd - uploadStart
                    ).count();

                shader.use();

                shader.setMat4("uView", view);

                shader.setMat4(
                    "uProjection",
                    projection
                );

                shader.setVec3(
                    "uCameraPosition",
                    camera
                );

                const float seconds =
                    static_cast<float>(
                        SDL_GetTicks() % 10000000ULL
                    ) * 0.001f;

                shader.setFloat(
                    "uTime",
                    seconds
                );

                glBindVertexArray(vao);

                glBindVertexBuffer(
                    0,
                    streamBuffer,
                    0,
                    sizeof(MeadowInstance)
                );

                // PELAGOS SEPARATE SHRUB GEOMETRY V2

                if (regularCount > 0)
                {
                    glDrawArraysInstanced(
                        GL_TRIANGLES,
                        0,
                        regularVertices,
                        static_cast<GLsizei>(
                            regularCount
                        )
                    );
                }

                if (shrubCount > 0)
                {
                    glDrawArraysInstancedBaseInstance(
                        GL_TRIANGLES,
                        0,
                        shrubVertices,
                        static_cast<GLsizei>(
                            shrubCount
                        ),
                        static_cast<GLuint>(
                            regularCount
                        )
                    );
                }
                glBindVertexArray(0);

                submissionMs =
                    std::chrono::duration<
                        double,
                        std::milli
                    >(
                        Clock::now() - uploadEnd
                    ).count();
            }

            totalVisibilityMs += visibilityMs;
            totalUploadMs += uploadMs;
            totalSubmissionMs += submissionMs;

            peakUploadMs =
                std::max(peakUploadMs, uploadMs);

            peakSubmissionMs =
                std::max(
                    peakSubmissionMs,
                    submissionMs
                );

            ++renderSamples;

            const std::uint64_t now =
                SDL_GetTicks();

            if (now - lastReport >= 5000)
            {
                lastReport = now;

                const double samples =
                    static_cast<double>(renderSamples);

                const double cacheKiB =
                    static_cast<double>(
                        cachedPlants *
                        sizeof(MeadowInstance)
                    ) / 1024.0;

                const double uploadKiB =
                    static_cast<double>(
                        visiblePlants.size() *
                        sizeof(MeadowInstance)
                    ) / 1024.0;

                std::cout
                    << "\n[MEADOW DIAGNOSTICS V2.2]\n"
                    << "Cached chunks: "
                    << chunks.size() << "\n"
                    << "Pending chunks: "
                    << pending.size() << "\n"
                    << "Cached plants: "
                    << cachedPlants << "\n"
                    << "Visible plants: "
                    << visiblePlants.size() << "\n"
                    << "Visible shrubs: "
                    << shrubCount << std::endl
                    << "Other visible plants: "
                    << regularCount << std::endl
                    << "Rejected chunks: "
                    << rejectedChunks << "\n"
                    << "Individually rejected plants: "
                    << rejectedPlants << "\n"
                    << "Draw calls: "
                    << vegetationDrawCalls
                    << "\n"
                    << "Submitted triangles: "
                    << submittedTriangles
                    << "\n"
                    << "CPU instance payload: "
                    << cacheKiB << " KiB\n"
                    << "Current GPU upload: "
                    << uploadKiB << " KiB\n"
                    << "Average visibility CPU: "
                    << totalVisibilityMs / samples
                    << " ms\n"
                    << "Average upload CPU: "
                    << totalUploadMs / samples
                    << " ms\n"
                    << "Average submission CPU: "
                    << totalSubmissionMs / samples
                    << " ms\n"
                    << "Peak upload CPU: "
                    << peakUploadMs << " ms\n"
                    << "Peak submission CPU: "
                    << peakSubmissionMs << " ms\n"
                    << "Peak geology lookup: "
                    << peakRockLookupMs << " ms\n"
                    << "Peak plant generation: "
                    << peakPlantGenerationMs << " ms\n"
                    << "Peak complete chunk CPU: "
                    << peakGenerationMs << " ms\n"
                    << "Peak queue refresh: "
                    << peakQueueMs << " ms\n";

                totalVisibilityMs = 0.0;
                totalUploadMs = 0.0;
                totalSubmissionMs = 0.0;

                peakUploadMs = 0.0;
                peakSubmissionMs = 0.0;

                renderSamples = 0;
            }
        }
    private:
        using Clock =
            std::chrono::steady_clock;

        using Key = std::pair<int, int>;

        static constexpr int radius = 3;

        struct Chunk
        {
            std::vector<MeadowInstance> plants;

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
        GLuint streamBuffer = 0;

        std::map<Key, Chunk> chunks;

        std::map<
            Key,
            std::vector<BoulderShape>
        > rockCache;

        std::vector<Request> pending;

        std::vector<MeadowInstance> visiblePlants;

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
        double peakRockLookupMs = 0.0;
        double peakPlantGenerationMs = 0.0;
        double peakQueueMs = 0.0;

        double totalVisibilityMs = 0.0;
        double totalUploadMs = 0.0;
        double totalSubmissionMs = 0.0;

        double peakUploadMs = 0.0;
        double peakSubmissionMs = 0.0;

        std::uint64_t renderSamples = 0;

        void clear()
        {
            chunks.clear();
            pending.clear();
            rockCache.clear();
            visiblePlants.clear();

            cachedPlants = 0;

            centerX =
                std::numeric_limits<int>::max();

            centerZ =
                std::numeric_limits<int>::max();

            peakGenerationMs = 0.0;
            peakRockLookupMs = 0.0;
            peakPlantGenerationMs = 0.0;
            peakQueueMs = 0.0;

            totalVisibilityMs = 0.0;
            totalUploadMs = 0.0;
            totalSubmissionMs = 0.0;

            peakUploadMs = 0.0;
            peakSubmissionMs = 0.0;

            renderSamples = 0;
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
                    cachedPlants -= it->second.plants.size();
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

            const auto rockStart = Clock::now();

            std::vector<BoulderShape> rocks;

            rocks.reserve(48);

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

            const auto rockEnd = Clock::now();

            const double rockMs =
                std::chrono::duration<double, std::milli>(
                    rockEnd - rockStart
                ).count();

            peakRockLookupMs =
                std::max(
                    peakRockLookupMs,
                    rockMs
                );

            Chunk chunk;

            chunk.plants =
                MeadowGenerator::generate(
                    x,
                    z,
                    seed,
                    temperature,
                    humidity,
                    terrain,
                    rocks
                );

            const auto plantEnd = Clock::now();

            const double plantMs =
                std::chrono::duration<double, std::milli>(
                    plantEnd - rockEnd
                ).count();

            peakPlantGenerationMs =
                std::max(
                    peakPlantGenerationMs,
                    plantMs
                );

            if (!chunk.plants.empty())
            {
                glm::vec3 minimum(
                    std::numeric_limits<float>::max()
                );

                glm::vec3 maximum(
                    std::numeric_limits<float>::lowest()
                );

                for (const auto& plant : chunk.plants)
                {
                    const glm::vec3 root(
                        plant.rootHeight
                    );

                    minimum =
                        glm::min(
                            minimum,
                            root - glm::vec3(
                                2.30f, 0.20f, 2.30f
                            )
                        );

                    maximum =
                        glm::max(
                            maximum,
                            root + glm::vec3(
                                2.30f,
                                plant.rootHeight.w + 0.55f,
                                2.30f
                            )
                        );
                }

                chunk.center =
                    (minimum + maximum) * 0.5f;

                chunk.extent =
                    (maximum - minimum) * 0.5f;

                cachedPlants += chunk.plants.size();
            }

            chunks.emplace(
                key,
                std::move(chunk)
            );
        }
    };
}
