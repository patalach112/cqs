#pragma once

#include "Engine/Renderer/Shader.hpp"

#include "Engine/Renderer/Shadows/ShadowSettings.hpp"
#include "Engine/Renderer/Shadows/ShadowCascades.hpp"
#include "Engine/Renderer/Shadows/ShadowGpuTimer.hpp"

#include "Engine/Renderer/Visibility/Frustum.hpp"

#include <GL/glew.h>
#include <SDL3/SDL.h>

#include <glm/glm.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>

namespace Pelagos
{
    class ShadowRenderer
    {
    public:
        ShadowRenderer()
            : settings(ShadowSettings::fromEnvironment()),
              depthShader(
                "Assets/Shaders/Shadows/TerrainDepth.vert",
                "Assets/Shaders/Shadows/TerrainDepth.frag")
        {
            glCreateBuffers(
                1,
                &uniformBuffer
            );

            glNamedBufferData(
                uniformBuffer,
                sizeof(ShadowData),
                nullptr,
                GL_DYNAMIC_DRAW
            );

            uploadDisabled();

            std::cout
                << "\n[DYNAMIC SHADOW RENDERER V1]"
                << "\nProfile: " << settings.name()
                << "\nCascades: " << settings.cascadeCount
                << "\nResolution: " << settings.resolution
                << "\nMaximum distance: "
                << settings.maximumDistance()
                << " m"
                << "\nDepth allocation: "
                << settings.depthMemoryMiB()
                << " MiB"
                << "\nDepth format: D32F"
                << "\nTexture unit: 11"
                << "\nUniform binding: 6"
                << "\nUniform payload: "
                << sizeof(ShadowData)
                << " bytes"
                << "\nControls: J"
                << std::endl;

            if (!settings.enabled())
            {
                mode = 0;
                return;
            }

            GLint maximumSize = 0;

            glGetIntegerv(
                GL_MAX_TEXTURE_SIZE,
                &maximumSize
            );

            if (settings.resolution > maximumSize)
            {
                std::cerr
                    << "[SHADOW ERROR] "
                    << "Unsupported texture resolution."
                    << std::endl;

                mode = 0;
                return;
            }

            createResources();

            if (!ready)
            {
                mode = 0;
                return;
            }

            std::cout
                << "[SHADOW RENDERER] "
                << "Framebuffer: COMPLETE"
                << std::endl;

            printMode();
        }

        ~ShadowRenderer()
        {
            glDeleteTextures(
                1,
                &depthTexture
            );

            glDeleteFramebuffers(
                1,
                &framebuffer
            );

            glDeleteBuffers(
                1,
                &uniformBuffer
            );
        }

        ShadowRenderer(const ShadowRenderer&) = delete;

        ShadowRenderer& operator=(
            const ShadowRenderer&
        ) = delete;

        void updateInput()
        {
            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool pressed =
                keys[SDL_SCANCODE_J];

            if (pressed &&
                !previousKey &&
                ready)
            {
                mode = (mode + 1) % 3;

                printMode();
            }

            previousKey = pressed;
        }

        bool active() const
        {
            return ready && mode != 0;
        }


        template<typename TerrainType, typename StoneRendererType>
        void render(
            TerrainType& terrain,
            StoneRendererType& stones,
            const glm::mat4& cameraView,
            const glm::mat4& cameraProjection,
            const glm::vec3& cameraPosition,
            bool wireframe)
        {
            updateInput();

            timer.poll();

            if (!active() || wireframe)
            {
                uploadDisabled();
                return;
            }

            const glm::vec3 sun =
                glm::normalize(
                    glm::vec3(
                        0.394f,
                        0.359f,
                        -0.846f
                    )
                );

            cascades.calculate(
                cameraView,
                cameraProjection,
                sun,
                0.15f,
                settings
            );

            if (cascades.count() !=
                settings.cascadeCount)
            {
                uploadDisabled();
                return;
            }

            GLint previousViewport[4]{};
            GLint previousFramebuffer = 0;
            GLint previousProgram = 0;
            GLint previousVao = 0;
            GLint previousDepthFunc = 0;

            GLboolean previousDepthMask = GL_TRUE;

            glGetIntegerv(
                GL_VIEWPORT,
                previousViewport
            );

            glGetIntegerv(
                GL_DRAW_FRAMEBUFFER_BINDING,
                &previousFramebuffer
            );

            glGetIntegerv(
                GL_CURRENT_PROGRAM,
                &previousProgram
            );

            glGetIntegerv(
                GL_VERTEX_ARRAY_BINDING,
                &previousVao
            );

            glGetIntegerv(
                GL_DEPTH_FUNC,
                &previousDepthFunc
            );

            glGetBooleanv(
                GL_DEPTH_WRITEMASK,
                &previousDepthMask
            );

            const GLboolean previousCull =
                glIsEnabled(GL_CULL_FACE);

            const GLboolean previousDepth =
                glIsEnabled(GL_DEPTH_TEST);

            const GLboolean previousScissor =
                glIsEnabled(GL_SCISSOR_TEST);

            const GLboolean previousPolygonOffset =
                glIsEnabled(GL_POLYGON_OFFSET_FILL);

            GLfloat previousPolygonOffsetFactor = 0.0f;
            GLfloat previousPolygonOffsetUnits = 0.0f;

            glGetFloatv(
                GL_POLYGON_OFFSET_FACTOR,
                &previousPolygonOffsetFactor
            );

            glGetFloatv(
                GL_POLYGON_OFFSET_UNITS,
                &previousPolygonOffsetUnits
            );

            timer.begin();

            glBindFramebuffer(
                GL_DRAW_FRAMEBUFFER,
                framebuffer
            );

            glViewport(
                0,
                0,
                settings.resolution,
                settings.resolution
            );

            glEnable(GL_DEPTH_TEST);
            glDepthMask(GL_TRUE);
            glDepthFunc(GL_LESS);

            glDisable(GL_CULL_FACE);
            glDisable(GL_SCISSOR_TEST);
            glEnable(GL_POLYGON_OFFSET_FILL);
            glPolygonOffset(1.1f, 2.0f);

            depthShader.use();

            ShadowData data{};

            data.settings =
                glm::vec4(
                    static_cast<float>(mode),
                    static_cast<float>(settings.cascadeCount),
                    1.0f /
                        static_cast<float>(settings.resolution),
                    settings.maximumDistance()
                );

            std::uint64_t triangles = 0;

            const GLfloat clearDepth = 1.0f;

            for (int i = 0;
                 i < settings.cascadeCount;
                 ++i)
            {
                const auto& cascade =
                    cascades[i];

                glNamedFramebufferTextureLayer(
                    framebuffer,
                    GL_DEPTH_ATTACHMENT,
                    depthTexture,
                    0,
                    i
                );

                glClearBufferfv(
                    GL_DEPTH,
                    0,
                    &clearDepth
                );

                // The stone caster binds its own program. Rebind the terrain
                // depth program for each cascade before updating its uniform.
                depthShader.use();
                depthShader.setMat4(
                    "uLightViewProjection",
                    cascade.lightViewProjection
                );

                Frustum lightFrustum;

                lightFrustum.update(
                    cascade.lightViewProjection
                );

                const std::uint32_t terrainTriangles =
                    terrain.drawShadowCasters(
                        lightFrustum,
                        cameraPosition
                    );

                const std::uint64_t stoneTriangles =
                    stones.drawShadowCasters(
                        cascade.lightViewProjection,
                        lightFrustum
                    );

                cascadeTriangles[i] = static_cast<std::uint32_t>(
                    terrainTriangles + stoneTriangles
                );

                triangles += terrainTriangles + stoneTriangles;

                data.lightMatrices[i] =
                    cascade.lightViewProjection;

                data.distances[i] =
                    cascade.farDistance;

                data.blendStarts[i] =
                    cascade.blendStart;

                data.texelSizes[i] =
                    cascade.worldUnitsPerTexel;

                data.depthRanges[i] =
                    2.0f * cascade.radius +
                    settings.casterMargin +
                    2.9f;
            }

            glPolygonOffset(
                previousPolygonOffsetFactor,
                previousPolygonOffsetUnits
            );

            restoreCapability(
                GL_POLYGON_OFFSET_FILL,
                previousPolygonOffset
            );

            glBindFramebuffer(
                GL_DRAW_FRAMEBUFFER,
                static_cast<GLuint>(
                    previousFramebuffer
                )
            );

            glViewport(
                previousViewport[0],
                previousViewport[1],
                previousViewport[2],
                previousViewport[3]
            );

            glDepthFunc(
                static_cast<GLenum>(
                    previousDepthFunc
                )
            );

            glDepthMask(previousDepthMask);

            restoreCapability(
                GL_CULL_FACE,
                previousCull
            );

            restoreCapability(
                GL_DEPTH_TEST,
                previousDepth
            );

            restoreCapability(
                GL_SCISSOR_TEST,
                previousScissor
            );

            glUseProgram(
                static_cast<GLuint>(previousProgram)
            );

            glBindVertexArray(
                static_cast<GLuint>(previousVao)
            );

            timer.end();

            glNamedBufferSubData(
                uniformBuffer,
                0,
                sizeof(ShadowData),
                &data
            );

            glBindBufferBase(
                GL_UNIFORM_BUFFER,
                6,
                uniformBuffer
            );

            glBindTextureUnit(
                11,
                depthTexture
            );

            lastTriangleCount = triangles;

            ++renderedFrames;

            if (renderedFrames == 1)
            {
                std::cout
                    << "\n[SHADOW RENDERER] "
                    << "First depth frame submitted."
                    << std::endl;

                reportCascades();
            }

            const std::uint64_t now =
                SDL_GetTicks();

            if (now - previousReport >= 5000)
            {
                previousReport = now;

                report();

                timer.resetStatistics();
            }
        }


    private:
        struct alignas(16) ShadowData
        {
            std::array<glm::mat4, 4> lightMatrices{
                glm::mat4(1.0f),
                glm::mat4(1.0f),
                glm::mat4(1.0f),
                glm::mat4(1.0f)
            };

            glm::vec4 distances{0.0f};
            glm::vec4 blendStarts{0.0f};
            glm::vec4 texelSizes{0.0f};
            glm::vec4 depthRanges{1.0f};

            glm::vec4 settings{0.0f};
        };

        static_assert(
            sizeof(ShadowData) == 336
        );

        ShadowSettings settings;

        Shader depthShader;

        ShadowCascades cascades;

        ShadowGpuTimer timer;

        GLuint framebuffer = 0;
        GLuint depthTexture = 0;
        GLuint uniformBuffer = 0;

        bool ready = false;
        bool previousKey = false;

        int mode = 1;

        std::array<std::uint32_t, 4>
            cascadeTriangles{};

        std::uint64_t renderedFrames = 0;
        std::uint64_t lastTriangleCount = 0;
        std::uint64_t previousReport = 0;

        static void restoreCapability(
            GLenum capability,
            GLboolean enabled)
        {
            if (enabled)
                glEnable(capability);
            else
                glDisable(capability);
        }

        void createResources()
        {
            glCreateTextures(
                GL_TEXTURE_2D_ARRAY,
                1,
                &depthTexture
            );

            glTextureStorage3D(
                depthTexture,
                1,
                GL_DEPTH_COMPONENT32F,
                settings.resolution,
                settings.resolution,
                settings.cascadeCount
            );

            glTextureParameteri(
                depthTexture,
                GL_TEXTURE_MIN_FILTER,
                GL_LINEAR
            );

            glTextureParameteri(
                depthTexture,
                GL_TEXTURE_MAG_FILTER,
                GL_LINEAR
            );

            glTextureParameteri(
                depthTexture,
                GL_TEXTURE_WRAP_S,
                GL_CLAMP_TO_BORDER
            );

            glTextureParameteri(
                depthTexture,
                GL_TEXTURE_WRAP_T,
                GL_CLAMP_TO_BORDER
            );

            const GLfloat border[] = {
                1.0f, 1.0f, 1.0f, 1.0f
            };

            glTextureParameterfv(
                depthTexture,
                GL_TEXTURE_BORDER_COLOR,
                border
            );

            glTextureParameteri(
                depthTexture,
                GL_TEXTURE_COMPARE_MODE,
                GL_COMPARE_REF_TO_TEXTURE
            );

            glTextureParameteri(
                depthTexture,
                GL_TEXTURE_COMPARE_FUNC,
                GL_LEQUAL
            );

            glCreateFramebuffers(
                1,
                &framebuffer
            );

            glNamedFramebufferDrawBuffer(
                framebuffer,
                GL_NONE
            );

            glNamedFramebufferReadBuffer(
                framebuffer,
                GL_NONE
            );

            for (int i = 0;
                 i < settings.cascadeCount;
                 ++i)
            {
                glNamedFramebufferTextureLayer(
                    framebuffer,
                    GL_DEPTH_ATTACHMENT,
                    depthTexture,
                    0,
                    i
                );

                const GLenum status =
                    glCheckNamedFramebufferStatus(
                        framebuffer,
                        GL_FRAMEBUFFER
                    );

                if (status != GL_FRAMEBUFFER_COMPLETE)
                {
                    std::cerr
                        << "[SHADOW ERROR] Layer "
                        << i
                        << " incomplete. Status: "
                        << status
                        << std::endl;

                    ready = false;
                    return;
                }
            }

            glBindTextureUnit(
                11,
                depthTexture
            );

            ready = true;
        }

        void uploadDisabled()
        {
            ShadowData data{};

            glNamedBufferSubData(
                uniformBuffer,
                0,
                sizeof(ShadowData),
                &data
            );

            glBindBufferBase(
                GL_UNIFORM_BUFFER,
                6,
                uniformBuffer
            );
        }

        void printMode() const
        {
            std::cout
                << "[SHADOW MODE] ";

            if (mode == 0)
                std::cout << "OFF";

            if (mode == 1)
                std::cout << "DYNAMIC SHADOWS";

            if (mode == 2)
                std::cout << "CASCADE VISUALIZATION";

            std::cout << std::endl;
        }


        void reportCascades() const
        {
            for (int i = 0;
                 i < cascades.count();
                 ++i)
            {
                const auto& cascade =
                    cascades[i];

                std::cout
                    << "[SHADOW CASCADE " << i << "]"
                    << " Near: "
                    << cascade.nearDistance
                    << " Far: "
                    << cascade.farDistance
                    << " Radius: "
                    << cascade.radius
                    << " Texel: "
                    << cascade.worldUnitsPerTexel
                    << " m"
                    << " Triangles: "
                    << cascadeTriangles[i]
                    << std::endl;
            }
        }

        void report() const
        {
            std::cout
                << "\n[SHADOW DIAGNOSTICS V1]"
                << "\nProfile: "
                << settings.name()
                << "\nMode: "
                << mode
                << "\nCascades: "
                << settings.cascadeCount
                << "\nResolution: "
                << settings.resolution
                << "\nRendered shadow frames: "
                << renderedFrames
                << "\nSubmitted caster triangles: "
                << lastTriangleCount
                << "\nCascade triangles: "
                << cascadeTriangles[0]
                << " / "
                << cascadeTriangles[1]
                << " / "
                << cascadeTriangles[2]
                << " / "
                << cascadeTriangles[3]
                << "\nDepth texture memory: "
                << settings.depthMemoryMiB()
                << " MiB"
                << "\nGPU samples: "
                << timer.sampleCount()
                << "\nAverage depth GPU: "
                << timer.averageMs()
                << " ms"
                << "\nPeak depth GPU: "
                << timer.peakMs()
                << " ms"
                << std::endl;
        }
    };
}
