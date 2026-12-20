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
        using Clock = std::chrono::steady_clock;
        using Key = std::pair<int, int>;
        using Planes = std::array<glm::vec4, 6>;

        static constexpr float chunkSize = 8.0f;
        static constexpr int radius = 9;
        static constexpr int maxChunksPerFrame = 8;
        static constexpr double streamingBudgetMs = 1.25;

        static constexpr std::array<int, 3> bladeCounts{
            125, 25, 5
        };

        static_assert(sizeof(GrassInstance) == 48);
        static_assert(GrassGenerator::chunkSize == chunkSize);

        struct Chunk
        {
            std::vector<GrassInstance> instances;
            glm::vec3 center{0.0f};
            glm::vec3 extent{0.0f};
        };

        struct Request
        {
            int x;
            int z;
            float distanceSquared;
        };

        struct Selection
        {
            Key key;
            int lod;

            bool operator==(const Selection&) const = default;
        };

        struct Timing
        {
            double sum = 0.0;
            double peak = 0.0;
            std::uint64_t samples = 0;

            void add(double value)
            {
                sum += value;
                peak = std::max(peak, value);
                ++samples;
            }

            double average() const
            {
                return samples == 0
                    ? 0.0
                    : sum / static_cast<double>(samples);
            }

            void clear()
            {
                *this = Timing{};
            }
        };

    public:
        GrassRenderer()
            : shader(
                "Assets/Shaders/Vegetation/Grass.vert",
                "Assets/Shaders/Vegetation/Grass.frag")
        {
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &instanceBuffer);

            glBindVertexArray(vao);

            configureAttribute(
                0, offsetof(GrassInstance, rootHeight));

            configureAttribute(
                1, offsetof(GrassInstance, appearance));

            configureAttribute(
                2, offsetof(GrassInstance, surface));

            glVertexBindingDivisor(0, 1);

            glBindVertexBuffer(
                0, instanceBuffer, 0,
                static_cast<GLsizei>(sizeof(GrassInstance)));

            glBindVertexArray(0);

            pending.reserve(400);
            selection.reserve(400);
            previousSelection.reserve(400);
            packedInstances.reserve(50000);

            std::cout
                << "[VEGETATION SYSTEM V3]\n"
                << "Grass streaming: CPU ONLY\n"
                << "Shared GPU instance buffer: ENABLED\n"
                << "LOD batching: ENABLED\n"
                << "Redundant upload suppression: ENABLED\n"
                << "Maximum draw calls: 3\n"
                << "Micro grass: ENABLED\n"
                << "Medium grass: ENABLED\n"
                << "Wild grass: ENABLED\n"
                << "Near blades per instance: 125\n"
                << "Middle blades per instance: 25\n"
                << "Far blades per instance: 5\n"
                << "Maximum distance: 70 m\n"
                << "Streaming budget: 1.25 ms (soft)\n"
                << "Toggle grass: F10\n";
        }

        ~GrassRenderer()
        {
            if (instanceBuffer != 0)
                glDeleteBuffers(1, &instanceBuffer);

            if (vao != 0)
                glDeleteVertexArrays(1, &vao);
        }

        GrassRenderer(const GrassRenderer&) = delete;
        GrassRenderer& operator=(const GrassRenderer&) = delete;

        bool active() const
        {
            return enabled;
        }

    private:
        static double elapsed(
            Clock::time_point start,
            Clock::time_point end)
        {
            return std::chrono::duration<double, std::milli>(
                end - start).count();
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
                static_cast<GLuint>(offset));

            glVertexAttribBinding(location, 0);
        }

        void handleInput()
        {
            const bool pressed =
                SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_F10];

            if (pressed && !previousToggle)
            {
                enabled = !enabled;

                std::cout
                    << "[GRASS V3] Rendering: "
                    << (enabled ? "ON" : "OFF")
                    << std::endl;
            }

            previousToggle = pressed;
        }

        static bool chunkRequired(int dx, int dz)
        {
            if (std::abs(dx) > radius ||
                std::abs(dz) > radius)
                return false;

            const int gapX =
                std::max(std::abs(dx) - 1, 0);

            const int gapZ =
                std::max(std::abs(dz) - 1, 0);

            return static_cast<float>(
                gapX * gapX + gapZ * gapZ)
                * chunkSize * chunkSize
                <= 71.0f * 71.0f;
        }

        void reset()
        {
            chunks.clear();
            pending.clear();

            selection.clear();
            previousSelection.clear();
            packedInstances.clear();

            groupCounts.fill(0);

            lastCenterX = std::numeric_limits<int>::max();
            lastCenterZ = std::numeric_limits<int>::max();

            uploadValid = false;
            inRange = false;
            initialLoading = true;

            maximumStreamingMs = 0.0;
            totalStreamingMs = 0.0;
            totalGenerated = 0;
            streamingSpikes = 0;
            cachedInstances = 0;

            lastReport = SDL_GetTicks();

            queueTiming.clear();
            generationTiming.clear();
            clearDrawStatistics();
        }

        void clearDrawStatistics()
        {
            visibilityTiming.clear();
            packingTiming.clear();
            uploadTiming.clear();
            submissionTiming.clear();

            renderedFrames = 0;
            uploadedFrames = 0;
            reusedFrames = 0;
            uploadedBytes = 0;
        }

        void refreshQueue(
            int cx,
            int cz,
            const glm::vec3& camera)
        {
            const auto started = Clock::now();

            for (auto it = chunks.begin();
                 it != chunks.end();)
            {
                const int dx = it->first.first - cx;
                const int dz = it->first.second - cz;

                if (!chunkRequired(dx, dz))
                {
                    cachedInstances -=
                        it->second.instances.size();

                    it = chunks.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            pending.clear();

            for (int dz = -radius; dz <= radius; ++dz)
            {
                for (int dx = -radius; dx <= radius; ++dx)
                {
                    if (!chunkRequired(dx, dz))
                        continue;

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

            lastCenterX = cx;
            lastCenterZ = cz;

            queueTiming.add(
                elapsed(started, Clock::now()));
        }

        void generateChunk(
            const Request& request,
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float temperature,
            float humidity)
        {
            const auto started = Clock::now();

            Chunk chunk;

            chunk.instances = GrassGenerator::generate(
                request.x,
                request.z,
                seed,
                temperature,
                humidity,
                terrain);

            if (!chunk.instances.empty())
            {
                float low =
                    std::numeric_limits<float>::max();

                float high =
                    std::numeric_limits<float>::lowest();

                for (const auto& instance : chunk.instances)
                {
                    low = std::min(
                        low,
                        instance.rootHeight.y - 1.0f);

                    high = std::max(
                        high,
                        instance.rootHeight.y + 1.3f);
                }

                chunk.center = glm::vec3(
                    (static_cast<float>(request.x) + 0.5f)
                        * chunkSize,
                    (low + high) * 0.5f,
                    (static_cast<float>(request.z) + 0.5f)
                        * chunkSize);

                chunk.extent = glm::vec3(
                    5.0f,
                    (high - low) * 0.5f,
                    5.0f);
            }

            const std::size_t count =
                chunk.instances.size();

            const auto inserted = chunks.emplace(
                Key{request.x, request.z},
                std::move(chunk));

            if (inserted.second)
                cachedInstances += count;

            generationTiming.add(
                elapsed(started, Clock::now()));
        }

    public:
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

            if (lastGeneration != terrain.generation() ||
                lastSeed != seed ||
                lastTemperature != temperature ||
                lastHumidity != humidity)
            {
                reset();

                lastGeneration = terrain.generation();
                lastSeed = seed;
                lastTemperature = temperature;
                lastHumidity = humidity;

                std::cout
                    << "[GRASS V3] Cache reset. Seed: "
                    << seed << std::endl;
            }

            if (!enabled)
                return;

            inRange =
                terrain.contains(camera.x, camera.z) &&
                std::abs(
                    camera.y -
                    terrain.heightAt(camera.x, camera.z))
                    <= 105.0f;

            if (!inRange)
                return;

            const int cx = static_cast<int>(
                std::floor(camera.x / chunkSize));

            const int cz = static_cast<int>(
                std::floor(camera.z / chunkSize));

            const auto started = Clock::now();

            const bool refresh =
                cx != lastCenterX ||
                cz != lastCenterZ;

            if (refresh)
                refreshQueue(cx, cz, camera);

            if (pending.empty() && !refresh)
                return;

            int generated = 0;

            while (!pending.empty() &&
                   generated < maxChunksPerFrame)
            {
                if (generated > 0 &&
                    elapsed(started, Clock::now())
                        >= streamingBudgetMs)
                    break;

                const auto request = pending.back();
                pending.pop_back();

                if (chunks.contains(
                    {request.x, request.z}))
                    continue;

                generateChunk(
                    request,
                    terrain,
                    seed,
                    temperature,
                    humidity);

                ++generated;
            }

            const double cost =
                elapsed(started, Clock::now());

            maximumStreamingMs =
                std::max(maximumStreamingMs, cost);

            totalStreamingMs += cost;
            totalGenerated += generated;

            if (cost > 4.0)
            {
                ++streamingSpikes;

                if (streamingSpikes <= 5 ||
                    streamingSpikes % 50 == 0)
                {
                    std::cout
                        << "[GRASS CPU STREAMING SPIKE] "
                        << cost << " ms | "
                        << generated << " chunks | Total: "
                        << streamingSpikes
                        << std::endl;
                }
            }

            if (initialLoading && pending.empty())
            {
                initialLoading = false;

                std::cout
                    << "[GRASS STREAMING V3]\n"
                    << "Initial local streaming complete.\n"
                    << "Cached chunks: "
                    << chunks.size() << '\n'
                    << "Generated chunks: "
                    << totalGenerated << '\n'
                    << "Cached instances: "
                    << cachedInstances << '\n'
                    << "Total streaming CPU time: "
                    << totalStreamingMs << " ms\n"
                    << "Maximum streaming frame cost: "
                    << maximumStreamingMs << " ms\n"
                    << "Average chunk generation: "
                    << generationTiming.average()
                    << " ms\n"
                    << "Peak chunk generation: "
                    << generationTiming.peak << " ms\n"
                    << "Peak queue refresh: "
                    << queueTiming.peak << " ms\n"
                    << "Streaming spikes above 4 ms: "
                    << streamingSpikes << '\n'
                    << "OpenGL operations inside streaming: 0\n";
            }
        }

    private:
        static Planes extractPlanes(
            const glm::mat4& matrix)
        {
            const glm::mat4 rows =
                glm::transpose(matrix);

            Planes result{
                rows[3] + rows[0],
                rows[3] - rows[0],
                rows[3] + rows[1],
                rows[3] - rows[1],
                rows[3] + rows[2],
                rows[3] - rows[2]
            };

            for (auto& plane : result)
            {
                const float length =
                    glm::length(glm::vec3(plane));

                if (length > 0.000001f)
                    plane /= length;
            }

            return result;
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

                const float projectedExtent =
                    glm::dot(glm::abs(normal), extent);

                if (distance + projectedExtent < -0.5f)
                    return false;
            }

            return true;
        }

        void collectVisible(
            const Planes& planes,
            const glm::vec3& camera)
        {
            selection.clear();

            visibleChunks.fill(0);
            rejectedChunks = 0;

            for (const auto& [key, chunk] : chunks)
            {
                if (chunk.instances.empty())
                    continue;

                const glm::vec3 delta = glm::max(
                    glm::abs(camera - chunk.center)
                        - chunk.extent,
                    glm::vec3(0.0f));

                const float distanceSquared =
                    glm::dot(delta, delta);

                if (distanceSquared > 70.0f * 70.0f ||
                    !visible(
                        planes,
                        chunk.center,
                        chunk.extent))
                {
                    ++rejectedChunks;
                    continue;
                }

                int lod = 2;

                if (distanceSquared < 13.0f * 13.0f)
                    lod = 0;
                else if (distanceSquared < 35.0f * 35.0f)
                    lod = 1;

                selection.push_back({key, lod});

                ++visibleChunks[
                    static_cast<std::size_t>(lod)];
            }
        }

        void rebuildVisibleBuffer()
        {
            const auto packingStarted = Clock::now();

            packedInstances.clear();
            groupCounts.fill(0);

            std::size_t required = 0;

            for (const auto& item : selection)
            {
                required +=
                    chunks.at(item.key).instances.size();
            }

            if (required > packedInstances.capacity())
                packedInstances.reserve(required);

            for (int lod = 0; lod < 3; ++lod)
            {
                const std::size_t before =
                    packedInstances.size();

                for (const auto& item : selection)
                {
                    if (item.lod != lod)
                        continue;

                    const auto& data =
                        chunks.at(item.key).instances;

                    packedInstances.insert(
                        packedInstances.end(),
                        data.begin(),
                        data.end());
                }

                groupCounts[
                    static_cast<std::size_t>(lod)] =
                    static_cast<GLsizei>(
                        packedInstances.size() - before);
            }

            previousSelection = selection;

            const auto packingFinished = Clock::now();

            packingTiming.add(
                elapsed(packingStarted, packingFinished));

            if (!packedInstances.empty())
            {
                const auto uploadStarted = Clock::now();

                const auto bytes =
                    packedInstances.size()
                    * sizeof(GrassInstance);

                glBindBuffer(
                    GL_ARRAY_BUFFER, instanceBuffer);

                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(bytes),
                    packedInstances.data(),
                    GL_STREAM_DRAW);

                glBindBuffer(GL_ARRAY_BUFFER, 0);

                uploadTiming.add(
                    elapsed(uploadStarted, Clock::now()));

                uploadedBytes += bytes;
                ++uploadedFrames;
            }

            uploadValid = true;
        }

    public:
        void draw(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& camera)
        {
            if (!enabled || !inRange || chunks.empty())
                return;

            const auto visibilityStarted = Clock::now();

            const Planes planes =
                extractPlanes(projection * view);

            collectVisible(planes, camera);

            visibilityTiming.add(
                elapsed(visibilityStarted, Clock::now()));

            if (!uploadValid ||
                selection != previousSelection)
            {
                rebuildVisibleBuffer();
            }
            else
            {
                ++reusedFrames;
            }

            ++renderedFrames;

            const auto submissionStarted = Clock::now();

            int drawCalls = 0;

            std::uint64_t submittedBlades = 0;
            std::uint64_t submittedInstances = 0;

            if (!packedInstances.empty())
            {
                shader.use();

                shader.setMat4("uView", view);
                shader.setMat4("uProjection", projection);

                shader.setVec3(
                    "uCameraPosition", camera);

                shader.setFloat(
                    "uTime",
                    static_cast<float>(
                        SDL_GetTicks() * 0.001));

                glBindVertexArray(vao);

                GLuint baseInstance = 0;

                for (std::size_t lod = 0;
                     lod < groupCounts.size();
                     ++lod)
                {
                    const GLsizei count = groupCounts[lod];

                    if (count == 0)
                        continue;

                    glDrawArraysInstancedBaseInstance(
                        GL_TRIANGLES,
                        0,
                        bladeCounts[lod] * 3,
                        count,
                        baseInstance);

                    baseInstance +=
                        static_cast<GLuint>(count);

                    submittedInstances +=
                        static_cast<std::uint64_t>(count);

                    submittedBlades +=
                        static_cast<std::uint64_t>(count)
                        * static_cast<std::uint64_t>(
                            bladeCounts[lod]);

                    ++drawCalls;
                }

                glBindVertexArray(0);
            }

            submissionTiming.add(
                elapsed(submissionStarted, Clock::now()));

            report(
                drawCalls,
                submittedInstances,
                submittedBlades);
        }

    private:
        void report(
            int drawCalls,
            std::uint64_t submittedInstances,
            std::uint64_t submittedBlades)
        {
            const auto now = SDL_GetTicks();

            if (now - lastReport < 5000)
                return;

            lastReport = now;

            const double mib = 1024.0 * 1024.0;

            const double reusePercent =
                renderedFrames == 0
                ? 0.0
                : 100.0 * static_cast<double>(reusedFrames)
                    / static_cast<double>(renderedFrames);

            const bool accounting =
                submittedInstances ==
                packedInstances.size();

            std::cout
                << "[GRASS V3 DIAGNOSTICS]\n"
                << "Cached chunks: "
                << chunks.size() << '\n'
                << "Pending chunks: "
                << pending.size() << '\n'
                << "Cached instances: "
                << cachedInstances << '\n'
                << "LOD0 chunks: "
                << visibleChunks[0] << '\n'
                << "LOD1 chunks: "
                << visibleChunks[1] << '\n'
                << "LOD2 chunks: "
                << visibleChunks[2] << '\n'
                << "Rejected nonempty chunks: "
                << rejectedChunks << '\n'
                << "Submitted instances: "
                << submittedInstances << '\n'
                << "Submitted blades: "
                << submittedBlades << '\n'
                << "Draw calls: "
                << drawCalls << '\n'
                << "Instance accounting: "
                << (accounting ? "PASSED" : "FAILED")
                << '\n'
                << "CPU cached instance payload: "
                << cachedInstances * sizeof(GrassInstance)
                    / mib
                << " MiB\n"
                << "Packed instance payload: "
                << packedInstances.size()
                    * sizeof(GrassInstance) / mib
                << " MiB\n"
                << "Rendered frames: "
                << renderedFrames << '\n'
                << "GPU buffer uploads: "
                << uploadedFrames << '\n'
                << "Reused buffer frames: "
                << reusedFrames << '\n'
                << "Buffer reuse: "
                << reusePercent << " %\n"
                << "Uploaded this interval: "
                << uploadedBytes / mib << " MiB\n"
                << "Average visibility CPU: "
                << visibilityTiming.average() << " ms\n"
                << "Average packing CPU: "
                << packingTiming.average() << " ms\n"
                << "Average upload CPU: "
                << uploadTiming.average() << " ms\n"
                << "Average submission CPU: "
                << submissionTiming.average() << " ms\n"
                << "Peak visibility CPU: "
                << visibilityTiming.peak << " ms\n"
                << "Peak packing CPU: "
                << packingTiming.peak << " ms\n"
                << "Peak upload CPU: "
                << uploadTiming.peak << " ms\n"
                << "Peak submission CPU: "
                << submissionTiming.peak << " ms\n"
                << "Peak queue refresh: "
                << queueTiming.peak << " ms\n"
                << "Peak chunk generation: "
                << generationTiming.peak << " ms\n"
                << "Peak streaming cost since reset: "
                << maximumStreamingMs << " ms\n"
                << "Streaming spikes above 4 ms: "
                << streamingSpikes
                << std::endl;

            clearDrawStatistics();
        }

        Pelagos::Shader shader;

        GLuint vao = 0;
        GLuint instanceBuffer = 0;

        std::map<Key, Chunk> chunks;
        std::vector<Request> pending;

        std::vector<Selection> selection;
        std::vector<Selection> previousSelection;

        std::vector<GrassInstance> packedInstances;

        std::array<GLsizei, 3> groupCounts{};
        std::array<int, 3> visibleChunks{};

        std::size_t cachedInstances = 0;
        int rejectedChunks = 0;

        bool enabled = true;
        bool previousToggle = false;
        bool inRange = false;
        bool initialLoading = true;
        bool uploadValid = false;

        int lastCenterX =
            std::numeric_limits<int>::max();

        int lastCenterZ =
            std::numeric_limits<int>::max();

        std::uint64_t lastGeneration = 0;
        std::uint32_t lastSeed = 0;

        float lastTemperature =
            std::numeric_limits<float>::lowest();

        float lastHumidity =
            std::numeric_limits<float>::lowest();

        double maximumStreamingMs = 0.0;
        double totalStreamingMs = 0.0;

        std::uint64_t totalGenerated = 0;
        std::uint64_t streamingSpikes = 0;
        std::uint64_t lastReport = 0;

        std::uint64_t renderedFrames = 0;
        std::uint64_t uploadedFrames = 0;
        std::uint64_t reusedFrames = 0;
        std::uint64_t uploadedBytes = 0;

        Timing queueTiming;
        Timing generationTiming;
        Timing visibilityTiming;
        Timing packingTiming;
        Timing uploadTiming;
        Timing submissionTiming;
    };
}
