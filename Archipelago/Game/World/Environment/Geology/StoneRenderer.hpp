#pragma once

#include "Game/World/Environment/Geology/StoneGenerator.hpp"
#include "Game/World/Environment/Geology/StoneMesh.hpp"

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
    class StoneRenderer
    {
    public:
        StoneRenderer()
            : shader(
                "Assets/Shaders/Environment/Stone.vert",
                "Assets/Shaders/Environment/Stone.frag"),
              shadowShader(
                "Assets/Shaders/Environment/StoneShadow.vert",
                "Assets/Shaders/Environment/StoneShadow.frag"),
              shadowDepthShader(
                "Assets/Shaders/Environment/StoneDepth.vert",
                "Assets/Shaders/Shadows/TerrainDepth.frag")
        {
            for (int i = 0; i < 3; ++i)
            {
                auto& mesh = meshes[i];
                const auto vertices = StoneMesh::generate(3 - i);
                mesh.vertexCount = static_cast<GLsizei>(vertices.size());

                glGenVertexArrays(1, &mesh.vao);
                glGenBuffers(1, &mesh.geometry);
                glGenBuffers(1, &mesh.instances);

                glBindVertexArray(mesh.vao);

                glBindBuffer(GL_ARRAY_BUFFER, mesh.geometry);
                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(vertices.size() * sizeof(glm::vec3)),
                    vertices.data(),
                    GL_STATIC_DRAW
                );

                glEnableVertexAttribArray(0);
                glVertexAttribPointer(
                    0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr
                );

                glBindBuffer(GL_ARRAY_BUFFER, mesh.instances);
                configureAttribute(1, offsetof(StoneInstance, positionRadius));
                configureAttribute(2, offsetof(StoneInstance, proportionsAngle));
                configureAttribute(3, offsetof(StoneInstance, appearance));
                configureAttribute(4, offsetof(StoneInstance, groundNormal));

                glBindVertexArray(0);
                glBindBuffer(GL_ARRAY_BUFFER, 0);

                visibleInstances[i].reserve(2048);
            }

            // Instanced contact & cast shadow quad.
            const std::array<glm::vec2, 6> shadowQuad{
                glm::vec2(-1.0f, -1.0f),
                glm::vec2( 1.0f, -1.0f),
                glm::vec2( 1.0f,  1.0f),
                glm::vec2(-1.0f, -1.0f),
                glm::vec2( 1.0f,  1.0f),
                glm::vec2(-1.0f,  1.0f)
            };

            glGenVertexArrays(1, &shadowVao);
            glGenBuffers(1, &shadowQuadBuffer);
            glGenBuffers(1, &shadowInstanceBuffer);

            glBindVertexArray(shadowVao);

            glBindBuffer(GL_ARRAY_BUFFER, shadowQuadBuffer);
            glBufferData(
                GL_ARRAY_BUFFER,
                static_cast<GLsizeiptr>(shadowQuad.size() * sizeof(glm::vec2)),
                shadowQuad.data(),
                GL_STATIC_DRAW
            );

            glEnableVertexAttribArray(0);
            glVertexAttribPointer(
                0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), nullptr
            );

            glBindBuffer(GL_ARRAY_BUFFER, shadowInstanceBuffer);
            configureAttribute(1, offsetof(StoneInstance, positionRadius));
            configureAttribute(2, offsetof(StoneInstance, proportionsAngle));
            configureAttribute(3, offsetof(StoneInstance, appearance));
            configureAttribute(4, offsetof(StoneInstance, groundNormal));

            glBindVertexArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0);

            shadowInstances.reserve(2048);
            shadowDepthInstances.reserve(2048);
            pending.reserve(300);

            std::cout
                << "\n[GEOLOGICAL ENVIRONMENT V2]\n"
                << "Procedural stones: ENABLED\n"
                << "Procedural boulders: ENABLED\n"
                << "Cleavage rock geometry: ENABLED\n"
                << "Contact and sun shadows: ENABLED\n"
                << "Atmospheric rock haze: ENABLED\n"
                << "LOD0/LOD1/LOD2: 512 / 128 / 32 triangles\n"
                << "Maximum distance: 150 m (shadows up to 110 m)\n"
                << "Toggle stones: F12\n"
                << std::endl;
        }

        ~StoneRenderer()
        {
            for (auto& mesh : meshes)
            {
                glDeleteBuffers(1, &mesh.instances);
                glDeleteBuffers(1, &mesh.geometry);
                glDeleteVertexArrays(1, &mesh.vao);
            }

            glDeleteBuffers(1, &shadowInstanceBuffer);
            glDeleteBuffers(1, &shadowQuadBuffer);
            glDeleteVertexArrays(1, &shadowVao);
        }

        StoneRenderer(const StoneRenderer&) = delete;
        StoneRenderer& operator=(const StoneRenderer&) = delete;

        void update(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            const glm::vec3& camera)
        {
            handleInput();

            if (!terrain.valid())
            {
                inRange = false;
                return;
            }

            if (terrain.generation() != lastGeneration || seed != lastSeed)
            {
                chunks.clear();
                pending.clear();

                lastGeneration = terrain.generation();
                lastSeed = seed;

                centerX = invalidCoordinate;
                centerZ = invalidCoordinate;

                peakGenerationMs = 0.0;

                std::cout
                    << "[GEOLOGY] Environment cache reset. Seed: "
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

            inRange = true;

            const int cx = static_cast<int>(
                std::floor(camera.x / StoneGenerator::chunkSize)
            );
            const int cz = static_cast<int>(
                std::floor(camera.z / StoneGenerator::chunkSize)
            );

            const auto begin = Clock::now();

            if (cx != centerX || cz != centerZ)
            {
                centerX = cx;
                centerZ = cz;
                refreshQueue(camera);
            }

            int generated = 0;

            while (!pending.empty() && generated < 10)
            {
                const Request request = pending.back();
                pending.pop_back();

                const auto key = std::make_pair(request.x, request.z);
                if (chunks.contains(key))
                {
                    continue;
                }

                Chunk chunk;
                chunk.objects = StoneGenerator::generate(
                    request.x, request.z, seed, terrain
                );
                calculateBounds(chunk);

                chunks.emplace(key, std::move(chunk));
                ++generated;

                if (elapsedMs(begin) >= 0.65)
                {
                    break;
                }
            }

            const double elapsed = elapsedMs(begin);
            peakGenerationMs = std::max(peakGenerationMs, elapsed);

            if (elapsed > 3.0)
            {
                std::cout
                    << "[GEOLOGY STREAMING SPIKE] "
                    << elapsed << " ms | "
                    << generated << " chunks"
                    << std::endl;
            }
        }

        std::uint64_t drawShadowCasters(
            const glm::mat4& lightViewProjection,
            const Pelagos::Frustum& lightFrustum)
        {
            shadowDepthInstances.clear();

            for (const auto& entry : chunks)
            {
                for (const auto& object : entry.second.objects)
                {
                    const StoneInstance& instance = object.instance;
                    const glm::vec3 center(instance.positionRadius);
                    const float radius = instance.positionRadius.w;

                    if (lightFrustum.intersectsSphere(center, radius * 2.5f))
                    {
                        shadowDepthInstances.push_back(instance);
                    }
                }
            }

            if (shadowDepthInstances.empty())
            {
                return 0;
            }

            const Mesh& mesh = meshes[2];

            shadowDepthShader.use();
            shadowDepthShader.setMat4(
                "uLightViewProjection",
                lightViewProjection
            );

            glBindBuffer(GL_ARRAY_BUFFER, mesh.instances);
            glBufferData(
                GL_ARRAY_BUFFER,
                static_cast<GLsizeiptr>(
                    shadowDepthInstances.size() * sizeof(StoneInstance)
                ),
                shadowDepthInstances.data(),
                GL_STREAM_DRAW
            );

            glBindVertexArray(mesh.vao);
            glDrawArraysInstanced(
                GL_TRIANGLES,
                0,
                mesh.vertexCount,
                static_cast<GLsizei>(shadowDepthInstances.size())
            );
            glBindVertexArray(0);

            return shadowDepthInstances.size()
                * static_cast<std::uint64_t>(mesh.vertexCount / 3);
        }

        void draw(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& camera,
            const Pelagos::Frustum& frustum)
        {
            if (!enabled || !inRange)
            {
                return;
            }

            const auto begin = Clock::now();

            for (auto& group : visibleInstances)
            {
                group.clear();
            }
            shadowInstances.clear();

            std::size_t totalObjects = 0;
            std::size_t rejectedChunks = 0;
            std::size_t visibleBoulders = 0;

            for (const auto& entry : chunks)
            {
                const Chunk& chunk = entry.second;
                totalObjects += chunk.objects.size();

                if (chunk.objects.empty())
                {
                    continue;
                }

                if (!frustum.intersectsBox(chunk.center, chunk.extent, 1.0f))
                {
                    ++rejectedChunks;
                    continue;
                }

                for (const auto& object : chunk.objects)
                {
                    const StoneInstance& instance = object.instance;
                    const glm::vec3 position(instance.positionRadius);
                    const float radius = instance.positionRadius.w;
                    const float diameter = radius * 2.0f;

                    const glm::vec3 delta = position - camera;
                    const float d2 = glm::dot(delta, delta);

                    const float maxDistance = std::clamp(
                        14.0f + diameter * 85.0f,
                        18.0f,
                        150.0f
                    );

                    if (d2 > maxDistance * maxDistance)
                    {
                        continue;
                    }

                    if (!frustum.intersectsSphere(position, radius * 2.5f + 0.02f))
                    {
                        continue;
                    }

                    const float shadowMaxDist = std::clamp(
                        16.0f + diameter * 75.0f,
                        18.0f,
                        110.0f
                    );

                    if (d2 <= shadowMaxDist * shadowMaxDist)
                    {
                        shadowInstances.push_back(instance);
                    }

                    const float distance = std::sqrt(d2);
                    const float relativeDistance =
                        distance / std::max(diameter, 0.01f);

                    int lod = 2;
                    if (relativeDistance < 18.0f)
                    {
                        lod = 0;
                    }
                    else if (relativeDistance < 52.0f)
                    {
                        lod = 1;
                    }

                    if (object.id.kind == EnvironmentKind::Boulder)
                    {
                        ++visibleBoulders;
                    }

                    visibleInstances[lod].push_back(instance);
                }
            }

            std::size_t drawCalls = 0;

            // Grounded contact and sun shadows pass (before opaque rocks).
            if (!shadowInstances.empty())
            {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                glDepthMask(GL_FALSE);
                glDisable(GL_CULL_FACE);
                glEnable(GL_POLYGON_OFFSET_FILL);
                glPolygonOffset(-2.0f, -2.0f);

                shadowShader.use();
                shadowShader.setMat4("uView", view);
                shadowShader.setMat4("uProjection", projection);
                shadowShader.setVec3("uCameraPosition", camera);

                glBindBuffer(GL_ARRAY_BUFFER, shadowInstanceBuffer);
                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(
                        shadowInstances.size() * sizeof(StoneInstance)
                    ),
                    shadowInstances.data(),
                    GL_STREAM_DRAW
                );

                glBindVertexArray(shadowVao);
                glDrawArraysInstanced(
                    GL_TRIANGLES,
                    0,
                    6,
                    static_cast<GLsizei>(shadowInstances.size())
                );

                ++drawCalls;

                glDisable(GL_POLYGON_OFFSET_FILL);
                glEnable(GL_CULL_FACE);
                glDepthMask(GL_TRUE);
                glDisable(GL_BLEND);
            }

            shader.use();
            shader.setMat4("uView", view);
            shader.setMat4("uProjection", projection);
            shader.setVec3("uCameraPosition", camera);
            shader.setInt("uRockTexture", 3);

            std::size_t triangles = 0;
            std::size_t submitted = 0;

            for (int i = 0; i < 3; ++i)
            {
                const auto& data = visibleInstances[i];
                if (data.empty())
                {
                    continue;
                }

                const Mesh& mesh = meshes[i];

                glBindBuffer(GL_ARRAY_BUFFER, mesh.instances);
                glBufferData(
                    GL_ARRAY_BUFFER,
                    static_cast<GLsizeiptr>(data.size() * sizeof(StoneInstance)),
                    data.data(),
                    GL_STREAM_DRAW
                );

                glBindVertexArray(mesh.vao);
                glDrawArraysInstanced(
                    GL_TRIANGLES,
                    0,
                    mesh.vertexCount,
                    static_cast<GLsizei>(data.size())
                );

                ++drawCalls;
                submitted += data.size();
                triangles += data.size() *
                    static_cast<std::size_t>(mesh.vertexCount / 3);
            }

            glBindVertexArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0);

            const double cpu = elapsedMs(begin);
            renderCpuTotal += cpu;
            ++renderSamples;

            const std::uint64_t now = SDL_GetTicks();
            if (now - lastReport >= 5000)
            {
                lastReport = now;

                std::cout
                    << "\n[GEOLOGY DIAGNOSTICS]\n"
                    << "Cached chunks: " << chunks.size() << '\n'
                    << "Pending chunks: " << pending.size() << '\n'
                    << "Cached objects: " << totalObjects << '\n'
                    << "Frustum rejected chunks: " << rejectedChunks << '\n'
                    << "Visible stones and boulders: " << submitted << '\n'
                    << "Visible boulders: " << visibleBoulders << '\n'
                    << "Shadow quads: " << shadowInstances.size() << '\n'
                    << "LOD0/1/2: "
                    << visibleInstances[0].size() << " / "
                    << visibleInstances[1].size() << " / "
                    << visibleInstances[2].size() << '\n'
                    << "Submitted triangles: " << triangles << '\n'
                    << "Draw calls (incl. shadows): " << drawCalls << '\n'
                    << "Average CPU submission: "
                    << renderCpuTotal / static_cast<double>(renderSamples)
                    << " ms\n"
                    << "Peak generation cost: " << peakGenerationMs << " ms\n"
                    << std::endl;

                renderCpuTotal = 0.0;
                renderSamples = 0;
            }
        }

    private:
        using Clock = std::chrono::steady_clock;

        static constexpr int radius = 7;
        static constexpr int invalidCoordinate = std::numeric_limits<int>::max();

        struct Mesh
        {
            GLuint vao = 0;
            GLuint geometry = 0;
            GLuint instances = 0;
            GLsizei vertexCount = 0;
        };

        struct Chunk
        {
            std::vector<StoneObject> objects;
            glm::vec3 center{0.0f};
            glm::vec3 extent{0.0f};
        };

        struct Request
        {
            int x = 0;
            int z = 0;
            float distanceSquared = 0.0f;
        };

        Pelagos::Shader shader;
        Pelagos::Shader shadowShader;
        Pelagos::Shader shadowDepthShader;

        std::array<Mesh, 3> meshes{};
        std::array<std::vector<StoneInstance>, 3> visibleInstances;

        GLuint shadowVao = 0;
        GLuint shadowQuadBuffer = 0;
        GLuint shadowInstanceBuffer = 0;
        std::vector<StoneInstance> shadowInstances;
        std::vector<StoneInstance> shadowDepthInstances;

        std::map<std::pair<int, int>, Chunk> chunks;
        std::vector<Request> pending;

        bool enabled = true;
        bool previousToggle = false;
        bool inRange = false;

        int centerX = invalidCoordinate;
        int centerZ = invalidCoordinate;

        std::uint32_t lastSeed = 0;
        std::uint64_t lastGeneration = std::numeric_limits<std::uint64_t>::max();
        std::uint64_t lastReport = 0;

        double peakGenerationMs = 0.0;
        double renderCpuTotal = 0.0;
        std::uint64_t renderSamples = 0;

        static double elapsedMs(Clock::time_point begin)
        {
            return std::chrono::duration<double, std::milli>(
                Clock::now() - begin
            ).count();
        }

        static void configureAttribute(GLuint location, std::size_t offset)
        {
            glEnableVertexAttribArray(location);
            glVertexAttribPointer(
                location,
                4,
                GL_FLOAT,
                GL_FALSE,
                sizeof(StoneInstance),
                reinterpret_cast<const void*>(offset)
            );
            glVertexAttribDivisor(location, 1);
        }

        static void calculateBounds(Chunk& chunk)
        {
            if (chunk.objects.empty())
            {
                return;
            }

            glm::vec3 minimum(std::numeric_limits<float>::max());
            glm::vec3 maximum(std::numeric_limits<float>::lowest());

            for (const auto& object : chunk.objects)
            {
                const auto& data = object.instance.positionRadius;
                const glm::vec3 position(data);
                const glm::vec3 extent(data.w * 2.5f + 0.02f);

                minimum = glm::min(minimum, position - extent);
                maximum = glm::max(maximum, position + extent);
            }

            chunk.center = (minimum + maximum) * 0.5f;
            chunk.extent = (maximum - minimum) * 0.5f;
        }

        static bool required(int dx, int dz)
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
                static_cast<float>(gapX * gapX + gapZ * gapZ) *
                StoneGenerator::chunkSize * StoneGenerator::chunkSize;

            return d2 <= 156.0f * 156.0f;
        }

        void refreshQueue(const glm::vec3& camera)
        {
            for (auto it = chunks.begin(); it != chunks.end();)
            {
                if (!required(
                    it->first.first - centerX,
                    it->first.second - centerZ))
                {
                    it = chunks.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            pending.clear();

            for (int z = centerZ - radius; z <= centerZ + radius; ++z)
            {
                for (int x = centerX - radius; x <= centerX + radius; ++x)
                {
                    if (!required(x - centerX, z - centerZ))
                    {
                        continue;
                    }

                    const auto key = std::make_pair(x, z);
                    if (chunks.contains(key))
                    {
                        continue;
                    }

                    const float dx =
                        (static_cast<float>(x) + 0.5f) *
                        StoneGenerator::chunkSize - camera.x;
                    const float dz =
                        (static_cast<float>(z) + 0.5f) *
                        StoneGenerator::chunkSize - camera.z;

                    pending.push_back({x, z, dx * dx + dz * dz});
                }
            }

            std::sort(
                pending.begin(),
                pending.end(),
                [](const Request& a, const Request& b)
                {
                    return a.distanceSquared > b.distanceSquared;
                }
            );
        }

        void handleInput()
        {
            const bool* keys = SDL_GetKeyboardState(nullptr);
            const bool pressed = keys[SDL_SCANCODE_F12];

            if (pressed && !previousToggle)
            {
                enabled = !enabled;
                std::cout
                    << "[GEOLOGY] Stones: "
                    << (enabled ? "ON" : "OFF")
                    << std::endl;
            }

            previousToggle = pressed;
        }
    };
}
