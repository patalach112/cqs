#pragma once

#include "Game/World/Vegetation/Shoreline/ShorelineGenerator.hpp"

#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/Visibility/Frustum.hpp"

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
    class ShorelineRenderer
    {
        using Clock = std::chrono::steady_clock;
        using Key = std::pair<int, int>;

        static constexpr float chunkSize = 16.0f;
        static constexpr float renderDistance = 80.0f;

        static constexpr int radius = 5;

        static constexpr std::array<int, 3> vertexCounts{
            1800,
            396,
            84
        };

        struct Chunk
        {
            std::vector<ShoreInstance> plants;

            glm::vec3 center{0.0f};
            glm::vec3 extent{0.0f};
        };

        struct Request
        {
            int x;
            int z;
            float distanceSquared;
        };

        struct Selected
        {
            Key key;
            int lod;

            bool operator==(const Selected&) const = default;
        };

        Pelagos::Shader shader;

        GLuint vao = 0;
        GLuint instanceBuffer = 0;

        std::map<Key, Chunk> chunks;
        std::vector<Request> pending;

        std::vector<Selected> visible;
        std::vector<Selected> previousVisible;

        std::vector<ShoreInstance> packed;

        std::array<GLsizei, 3> counts{};

        bool enabled = true;
        bool previousKey = false;
        bool inRange = false;
        bool uploadValid = false;

        int lastX = std::numeric_limits<int>::max();
        int lastZ = std::numeric_limits<int>::max();

        std::uint64_t worldRevision = 0;
        std::uint32_t worldSeed = 0;

        std::uint64_t lastReport = 0;

        double peakGeneration = 0.0;
        double peakQueue = 0.0;
        double peakUpload = 0.0;
        double peakSubmission = 0.0;

        double totalGeneration = 0.0;
        std::uint64_t generatedChunks = 0;

        std::uint64_t uploads = 0;
        std::uint64_t reused = 0;

        static double elapsed(
            Clock::time_point start,
            Clock::time_point end)
        {
            return std::chrono::duration<
                double, std::milli>(end - start).count();
        }

        static void attribute(
            GLuint location,
            std::size_t offset)
        {
            glEnableVertexAttribArray(location);

            glVertexAttribFormat(
                location,
                4,
                GL_FLOAT,
                GL_FALSE,
                static_cast<GLuint>(offset));

            glVertexAttribBinding(location, 0);
        }

    public:
        ShorelineRenderer()
            : shader(
                "Assets/Shaders/Vegetation/Shoreline/Shoreline.vert",
                "Assets/Shaders/Vegetation/Shoreline/Shoreline.frag")
        {
            static_assert(sizeof(ShoreInstance) == 48);

            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &instanceBuffer);

            glBindVertexArray(vao);

            attribute(
                0,
                offsetof(ShoreInstance, rootHeight));

            attribute(
                1,
                offsetof(ShoreInstance, appearance));

            attribute(
                2,
                offsetof(ShoreInstance, variation));

            glVertexBindingDivisor(0, 1);

            glBindVertexBuffer(
                0,
                instanceBuffer,
                0,
                sizeof(ShoreInstance));

            glBindVertexArray(0);

            pending.reserve(121);
            visible.reserve(121);
            previousVisible.reserve(121);

            packed.reserve(4096);

            std::cout
                << "[SHORELINE VEGETATION V1]\n"
                << "Freshwater reeds: ENABLED\n"
                << "Cattails: ENABLED\n"
                << "Wet grass: ENABLED\n"
                << "Dune grass: ENABLED\n"
                << "Procedural geometry: ENABLED\n"
                << "LOD levels: 3\n"
                << "Shared GPU buffer: ENABLED\n"
                << "Maximum draw calls: 3\n"
                << "Chunk size: 16 m\n"
                << "Render distance: 80 m\n"
                << "Toggle shoreline vegetation: N\n";
        }

        ~ShorelineRenderer()
        {
            if (instanceBuffer != 0)
                glDeleteBuffers(1, &instanceBuffer);

            if (vao != 0)
                glDeleteVertexArrays(1, &vao);
        }

        ShorelineRenderer(const ShorelineRenderer&) = delete;

        ShorelineRenderer& operator=(
            const ShorelineRenderer&) = delete;

    private:
        void reset()
        {
            chunks.clear();
            pending.clear();

            visible.clear();
            previousVisible.clear();
            packed.clear();

            counts.fill(0);

            lastX = std::numeric_limits<int>::max();
            lastZ = std::numeric_limits<int>::max();

            uploadValid = false;
            inRange = false;

            peakGeneration = 0.0;
            peakQueue = 0.0;
            peakUpload = 0.0;
            peakSubmission = 0.0;

            totalGeneration = 0.0;
            generatedChunks = 0;

            uploads = 0;
            reused = 0;

            lastReport = SDL_GetTicks();
        }

        void refreshQueue(
            int cx,
            int cz,
            const glm::vec3& camera)
        {
            const auto start = Clock::now();

            for (auto it = chunks.begin();
                 it != chunks.end();)
            {
                const int dx =
                    std::abs(it->first.first - cx);

                const int dz =
                    std::abs(it->first.second - cz);

                if (dx > radius || dz > radius)
                    it = chunks.erase(it);
                else
                    ++it;
            }

            pending.clear();

            for (int dz = -radius; dz <= radius; ++dz)
            {
                for (int dx = -radius; dx <= radius; ++dx)
                {
                    const int x = cx + dx;
                    const int z = cz + dz;

                    if (chunks.contains({x, z}))
                        continue;

                    const float wx =
                        (static_cast<float>(x) + 0.5f)
                        * chunkSize;

                    const float wz =
                        (static_cast<float>(z) + 0.5f)
                        * chunkSize;

                    const float deltaX = wx - camera.x;
                    const float deltaZ = wz - camera.z;

                    pending.push_back({
                        x,
                        z,
                        deltaX * deltaX + deltaZ * deltaZ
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
                });

            lastX = cx;
            lastZ = cz;

            peakQueue = std::max(
                peakQueue,
                elapsed(start, Clock::now()));
        }

        void generate(
            const Request& request,
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float temperature,
            float humidity)
        {
            const auto start = Clock::now();

            Chunk chunk;

            chunk.plants = ShorelineGenerator::generate(
                request.x,
                request.z,
                seed,
                temperature,
                humidity,
                terrain);

            if (!chunk.plants.empty())
            {
                glm::vec3 low(
                    std::numeric_limits<float>::max());

                glm::vec3 high(
                    std::numeric_limits<float>::lowest());

                for (const auto& plant : chunk.plants)
                {
                    const glm::vec3 root(
                        plant.rootHeight);

                    low = glm::min(
                        low,
                        root - glm::vec3(
                            2.1f, 0.35f, 2.1f));

                    high = glm::max(
                        high,
                        root + glm::vec3(
                            2.1f,
                            plant.rootHeight.w * 1.4f + 0.5f,
                            2.1f));
                }

                chunk.center = (low + high) * 0.5f;
                chunk.extent = (high - low) * 0.5f;
            }

            chunks.emplace(
                Key{request.x, request.z},
                std::move(chunk));

            const double cost =
                elapsed(start, Clock::now());

            peakGeneration = std::max(
                peakGeneration,
                cost);

            totalGeneration += cost;
            ++generatedChunks;

            if (cost > 4.0)
            {
                std::cout
                    << "[SHORELINE STREAMING SPIKE] "
                    << cost << " ms\n";
            }
        }

    public:
        void update(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float temperature,
            float humidity,
            const glm::vec3& camera)
        {
            const bool key =
                SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_N];

            if (key && !previousKey)
            {
                enabled = !enabled;

                std::cout
                    << "[SHORELINE] Rendering: "
                    << (enabled ? "ON" : "OFF")
                    << std::endl;
            }

            previousKey = key;

            if (!terrain.valid())
            {
                inRange = false;
                return;
            }

            if (worldRevision != terrain.generation() ||
                worldSeed != seed)
            {
                reset();

                worldRevision = terrain.generation();
                worldSeed = seed;

                std::cout
                    << "[SHORELINE] Cache reset. Seed: "
                    << seed << std::endl;
            }

            if (!enabled)
                return;

            inRange =
                terrain.contains(camera.x, camera.z) &&
                std::abs(
                    camera.y -
                    terrain.heightAt(camera.x, camera.z))
                    < 100.0f;

            if (!inRange)
                return;

            const int cx = static_cast<int>(
                std::floor(camera.x / chunkSize));

            const int cz = static_cast<int>(
                std::floor(camera.z / chunkSize));

            if (cx != lastX || cz != lastZ)
                refreshQueue(cx, cz, camera);

            if (!pending.empty())
            {
                const Request request = pending.back();

                pending.pop_back();

                if (!chunks.contains(
                    {request.x, request.z}))
                {
                    generate(
                        request,
                        terrain,
                        seed,
                        temperature,
                        humidity);
                }

                if (pending.empty())
                {
                    std::cout
                        << "[SHORELINE STREAMING] Ready. "
                        << "Chunks: " << chunks.size()
                        << " | Peak generation: "
                        << peakGeneration << " ms\n";
                }
            }
        }

    private:
        void rebuildBuffer()
        {
            packed.clear();
            counts.fill(0);

            for (int lod = 0; lod < 3; ++lod)
            {
                const std::size_t before =
                    packed.size();

                for (const auto& selected : visible)
                {
                    if (selected.lod != lod)
                        continue;

                    const auto& plants =
                        chunks.at(selected.key).plants;

                    packed.insert(
                        packed.end(),
                        plants.begin(),
                        plants.end());
                }

                counts[static_cast<std::size_t>(lod)] =
                    static_cast<GLsizei>(
                        packed.size() - before);
            }

            if (!packed.empty())
            {
                const auto start = Clock::now();

                glBindBuffer(
                    GL_ARRAY_BUFFER,
                    instanceBuffer);

                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(
                        packed.size() *
                        sizeof(ShoreInstance)),
                    packed.data(),
                    GL_STREAM_DRAW);

                glBindBuffer(GL_ARRAY_BUFFER, 0);

                peakUpload = std::max(
                    peakUpload,
                    elapsed(start, Clock::now()));

                ++uploads;
            }

            previousVisible = visible;
            uploadValid = true;
        }

    public:
        void draw(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& camera,
            const Pelagos::Frustum& frustum)
        {
            if (!enabled || !inRange)
                return;

            visible.clear();

            for (const auto& [key, chunk] : chunks)
            {
                if (chunk.plants.empty())
                    continue;

                if (!frustum.intersectsBox(
                    chunk.center,
                    chunk.extent,
                    1.0f))
                    continue;

                const glm::vec3 delta =
                    glm::max(
                        glm::abs(camera - chunk.center)
                        - chunk.extent,
                        glm::vec3(0.0f));

                const float d2 = glm::dot(delta, delta);

                if (d2 > renderDistance * renderDistance)
                    continue;

                const int lod =
                    d2 < 18.0f * 18.0f ? 0 :
                    d2 < 42.0f * 42.0f ? 1 : 2;

                visible.push_back({key, lod});
            }

            if (!uploadValid ||
                visible != previousVisible)
            {
                rebuildBuffer();
            }
            else
            {
                ++reused;
            }

            const auto start = Clock::now();

            int drawCalls = 0;

            std::uint64_t triangles = 0;

            if (!packed.empty())
            {
                shader.use();

                shader.setMat4("uView", view);
                shader.setMat4("uProjection", projection);

                shader.setVec3(
                    "uCameraPosition",
                    camera);

                shader.setFloat(
                    "uTime",
                    static_cast<float>(
                        SDL_GetTicks() % 10000000ULL)
                    * 0.001f);

                glBindVertexArray(vao);

                GLuint base = 0;

                for (std::size_t lod = 0;
                     lod < counts.size();
                     ++lod)
                {
                    if (counts[lod] == 0)
                        continue;

                    shader.setInt(
                        "uLOD",
                        static_cast<int>(lod));

                    glDrawArraysInstancedBaseInstance(
                        GL_TRIANGLES,
                        0,
                        vertexCounts[lod],
                        counts[lod],
                        base);

                    base += static_cast<GLuint>(
                        counts[lod]);

                    triangles +=
                        static_cast<std::uint64_t>(
                            counts[lod])
                        * static_cast<std::uint64_t>(
                            vertexCounts[lod] / 3);

                    ++drawCalls;
                }

                glBindVertexArray(0);
            }

            peakSubmission = std::max(
                peakSubmission,
                elapsed(start, Clock::now()));

            const auto now = SDL_GetTicks();

            if (now - lastReport < 5000)
                return;

            lastReport = now;

            std::array<std::size_t, 4> species{};
            std::size_t total = 0;

            for (const auto& entry : chunks)
            {
                total += entry.second.plants.size();
            }

            for (const auto& plant : packed)
            {
                const int type = static_cast<int>(
                    plant.appearance.x);

                if (type >= 0 && type < 4)
                    ++species[
                        static_cast<std::size_t>(type)];
            }

            const double averageGeneration =
                generatedChunks > 0
                ? totalGeneration /
                    static_cast<double>(generatedChunks)
                : 0.0;

            std::cout
                << "[SHORELINE DIAGNOSTICS V1]\n"
                << "Cached chunks: "
                << chunks.size() << '\n'
                << "Pending chunks: "
                << pending.size() << '\n'
                << "Cached clusters: "
                << total << '\n'
                << "Visible clusters: "
                << packed.size() << '\n'
                << "Reeds: " << species[0] << '\n'
                << "Cattails: " << species[1] << '\n'
                << "Wet grass: " << species[2] << '\n'
                << "Dune grass: " << species[3] << '\n'
                << "LOD0 instances: "
                << counts[0] << '\n'
                << "LOD1 instances: "
                << counts[1] << '\n'
                << "LOD2 instances: "
                << counts[2] << '\n'
                << "Draw calls: "
                << drawCalls << '\n'
                << "Submitted triangles: "
                << triangles << '\n'
                << "Average generation CPU: "
                << averageGeneration << " ms\n"
                << "Peak generation CPU: "
                << peakGeneration << " ms\n"
                << "Peak queue CPU: "
                << peakQueue << " ms\n"
                << "Peak upload CPU: "
                << peakUpload << " ms\n"
                << "Peak submission CPU: "
                << peakSubmission << " ms\n"
                << "Buffer uploads: "
                << uploads << '\n'
                << "Buffer reuse frames: "
                << reused << '\n'
                << "CPU instance payload: "
                << total * sizeof(ShoreInstance) / 1024.0
                << " KiB"
                << std::endl;

            uploads = 0;
            reused = 0;

            peakUpload = 0.0;
            peakSubmission = 0.0;
        }
    };
}
