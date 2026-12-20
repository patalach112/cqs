#pragma once

#include "Game/World/Physics/TerrainSurface.hpp"

#include "Game/World/Rendering/TerrainChunks.hpp"
#include "Game/World/Rendering/ChunkVisibility.hpp"

#include <GL/glew.h>
#include <glm/glm.hpp>

#include <cstdint>

namespace Archipelago
{
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 color;
    };

    class Terrain
    {
    public:
        Terrain() = default;
        ~Terrain();

        Terrain(const Terrain&) = delete;
        Terrain& operator=(const Terrain&) = delete;

        void generate(
            int resolution,
            float size,
            std::uint32_t seed,
            bool ocean = false
        );

        void draw() const;
        void drawRivers() const;

        [[nodiscard]]
        int triangleCount() const
        {
            return indexCount / 3;
        }


        void prepareVisibility(
            const Pelagos::Frustum& frustum,
            bool enabled,
            bool water,
            const glm::vec3& camera,
            float projectionScale,
            bool enableLOD)
        {
            visibility.prepare(
                chunkGrid,
                frustum,
                enabled,
                water,
                camera,
                projectionScale,
                enableLOD
            );
        }

        // PELAGOS SHADOW CASTER VISIBILITY V1
        std::uint32_t drawShadowCasters(
            const Pelagos::Frustum& lightFrustum,
            const glm::vec3& camera)
        {
            shadowVisibility.prepare(
                chunkGrid,
                lightFrustum,
                true,
                false,
                camera,
                1.0f,
                false
            );

            shadowVisibility.draw(vao);

            return shadowVisibility.submittedTriangles();
        }

        void drawVisible() const
        {
            visibility.draw(vao);
        }

        void reportVisibility(const char* name)
        {
            visibility.report(name);
        }

        void resetVisibilityTiming()
        {
            visibility.resetTiming();
        }

        std::uint32_t submittedTriangles() const
        {
            return visibility.submittedTriangles();
        }


        const TerrainSurface& surface() const
        {
            return collisionSurface;
        }

    private:

        TerrainChunkGrid chunkGrid;

        TerrainSurface collisionSurface;
        ChunkVisibility visibility;
        ChunkVisibility shadowVisibility;

        GLuint vao = 0;
        GLuint riverVAO = 0;
        GLuint riverVBO = 0;
        GLuint riverEBO = 0;
        GLsizei riverIndexCount = 0;
        std::uint64_t generationNumber = 0;
        void releaseRiverBuffers();
        GLuint heightTexture = 0;
        GLuint oceanMaskTexture = 0;
        GLuint vbo = 0;
        GLuint ebo = 0;

        GLsizei indexCount = 0;
    };
}
