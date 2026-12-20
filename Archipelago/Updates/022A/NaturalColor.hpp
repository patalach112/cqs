#pragma once

#include "Engine/Renderer/Shader.hpp"

#include <GL/glew.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace Pelagos
{
    class NaturalColor
    {
    public:
        NaturalColor()
            : shader(
                "Assets/Shaders/PostProcessing/NaturalColor.vert",
                "Assets/Shaders/PostProcessing/NaturalColor.frag")
        {
            glGenVertexArrays(1, &vao);
            glGenFramebuffers(1, &framebuffer);
            glGenTextures(1, &sceneTexture);

            GLint oldTexture = 0;

            glGetIntegerv(
                GL_TEXTURE_BINDING_2D,
                &oldTexture
            );

            glBindTexture(
                GL_TEXTURE_2D,
                sceneTexture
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

            glBindTexture(
                GL_TEXTURE_2D,
                static_cast<GLuint>(oldTexture)
            );

            if (const char* value =
                    std::getenv("ARCH_POST"))
            {
                if (value[0] >= '0' &&
                    value[0] <= '3' &&
                    value[1] == '\0')
                {
                    mode = value[0] - '0';
                }
            }

            std::cout
                << "\n[NATURAL COLOR PIPELINE V1]"
                << "\nFullscreen post-processing initialized."
                << "\nTexture format: RGBA8"
                << "\nMSAA resolve: framebuffer blit"
                << "\nControls: B"
                << std::endl;

            printMode();
        }

        ~NaturalColor()
        {
            glDeleteTextures(1, &sceneTexture);

            glDeleteFramebuffers(
                1,
                &framebuffer
            );

            glDeleteVertexArrays(
                1,
                &vao
            );
        }

        NaturalColor(const NaturalColor&) = delete;

        NaturalColor& operator=(
            const NaturalColor&
        ) = delete;

        void update()
        {
            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool pressed =
                keys[SDL_SCANCODE_B];

            if (pressed && !previousKey)
            {
                mode = (mode + 1) % 4;
                printMode();
            }

            previousKey = pressed;
        }

        int currentMode() const
        {
            return mode;
        }


        void draw()
        {
            if (mode == 0 || failed)
                return;

            GLint viewport[4]{};

            glGetIntegerv(
                GL_VIEWPORT,
                viewport
            );

            const int width = viewport[2];
            const int height = viewport[3];

            if (width <= 0 || height <= 0)
                return;

            GLint previousRead = 0;
            GLint previousDraw = 0;
            GLint previousProgram = 0;
            GLint previousVAO = 0;
            GLint previousActive = 0;
            GLint previousTexture = 0;

            glGetIntegerv(
                GL_READ_FRAMEBUFFER_BINDING,
                &previousRead
            );

            glGetIntegerv(
                GL_DRAW_FRAMEBUFFER_BINDING,
                &previousDraw
            );

            glGetIntegerv(
                GL_CURRENT_PROGRAM,
                &previousProgram
            );

            glGetIntegerv(
                GL_VERTEX_ARRAY_BINDING,
                &previousVAO
            );

            glGetIntegerv(
                GL_ACTIVE_TEXTURE,
                &previousActive
            );

            const GLboolean depth =
                glIsEnabled(GL_DEPTH_TEST);

            const GLboolean cull =
                glIsEnabled(GL_CULL_FACE);

            const GLboolean blend =
                glIsEnabled(GL_BLEND);

            const GLboolean scissor =
                glIsEnabled(GL_SCISSOR_TEST);

            const GLboolean srgb =
                glIsEnabled(GL_FRAMEBUFFER_SRGB);

            glActiveTexture(GL_TEXTURE9);

            glGetIntegerv(
                GL_TEXTURE_BINDING_2D,
                &previousTexture
            );

            glDisable(GL_DEPTH_TEST);
            glDisable(GL_CULL_FACE);
            glDisable(GL_BLEND);
            glDisable(GL_SCISSOR_TEST);
            glDisable(GL_FRAMEBUFFER_SRGB);

            const bool ready =
                ensureSize(width, height);

            if (ready)
            {
                glBindFramebuffer(
                    GL_READ_FRAMEBUFFER,
                    static_cast<GLuint>(previousDraw)
                );

                glBindFramebuffer(
                    GL_DRAW_FRAMEBUFFER,
                    framebuffer
                );

                glBlitFramebuffer(
                    viewport[0],
                    viewport[1],
                    viewport[0] + width,
                    viewport[1] + height,
                    0,
                    0,
                    width,
                    height,
                    GL_COLOR_BUFFER_BIT,
                    GL_NEAREST
                );

                glBindFramebuffer(
                    GL_DRAW_FRAMEBUFFER,
                    static_cast<GLuint>(previousDraw)
                );

                glBindFramebuffer(
                    GL_READ_FRAMEBUFFER,
                    static_cast<GLuint>(previousRead)
                );

                glBindTexture(
                    GL_TEXTURE_2D,
                    sceneTexture
                );

                shader.use();

                shader.setInt(
                    "uScene",
                    9
                );

                shader.setInt(
                    "uMode",
                    mode
                );

                glBindVertexArray(vao);

                glDrawArrays(
                    GL_TRIANGLES,
                    0,
                    3
                );

                ++renderedFrames;

                if (renderedFrames == 1)
                {
                    std::cout
                        << "[NATURAL COLOR] "
                        << "First fullscreen pass submitted."
                        << std::endl;
                }
            }

            glBindFramebuffer(
                GL_READ_FRAMEBUFFER,
                static_cast<GLuint>(previousRead)
            );

            glBindFramebuffer(
                GL_DRAW_FRAMEBUFFER,
                static_cast<GLuint>(previousDraw)
            );

            glBindVertexArray(
                static_cast<GLuint>(previousVAO)
            );

            glUseProgram(
                static_cast<GLuint>(previousProgram)
            );

            glBindTexture(
                GL_TEXTURE_2D,
                static_cast<GLuint>(previousTexture)
            );

            glActiveTexture(
                static_cast<GLenum>(previousActive)
            );

            restoreCapability(
                GL_DEPTH_TEST,
                depth
            );

            restoreCapability(
                GL_CULL_FACE,
                cull
            );

            restoreCapability(
                GL_BLEND,
                blend
            );

            restoreCapability(
                GL_SCISSOR_TEST,
                scissor
            );

            restoreCapability(
                GL_FRAMEBUFFER_SRGB,
                srgb
            );
        }


    private:
        Shader shader;

        GLuint vao = 0;
        GLuint framebuffer = 0;
        GLuint sceneTexture = 0;

        int allocatedWidth = 0;
        int allocatedHeight = 0;

        int mode = 2;

        bool previousKey = false;
        bool failed = false;

        unsigned long long renderedFrames = 0;

        static void restoreCapability(
            GLenum capability,
            GLboolean enabled)
        {
            if (enabled)
                glEnable(capability);
            else
                glDisable(capability);
        }

        bool ensureSize(
            int width,
            int height)
        {
            if (width == allocatedWidth &&
                height == allocatedHeight)
            {
                return true;
            }

            glBindTexture(
                GL_TEXTURE_2D,
                sceneTexture
            );

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RGBA8,
                width,
                height,
                0,
                GL_RGBA,
                GL_UNSIGNED_BYTE,
                nullptr
            );

            glBindFramebuffer(
                GL_DRAW_FRAMEBUFFER,
                framebuffer
            );

            glFramebufferTexture2D(
                GL_DRAW_FRAMEBUFFER,
                GL_COLOR_ATTACHMENT0,
                GL_TEXTURE_2D,
                sceneTexture,
                0
            );

            glDrawBuffer(
                GL_COLOR_ATTACHMENT0
            );

            const GLenum status =
                glCheckFramebufferStatus(
                    GL_DRAW_FRAMEBUFFER
                );

            if (status != GL_FRAMEBUFFER_COMPLETE)
            {
                std::cerr
                    << "[NATURAL COLOR ERROR] "
                    << "Framebuffer incomplete: "
                    << status
                    << std::endl;

                failed = true;
                return false;
            }

            allocatedWidth = width;
            allocatedHeight = height;

            const double memoryMiB =
                static_cast<double>(width) *
                static_cast<double>(height) *
                4.0 /
                (1024.0 * 1024.0);

            std::cout
                << "\n[NATURAL COLOR RESOURCES]"
                << "\nResolution: "
                << allocatedWidth
                << " x "
                << allocatedHeight
                << "\nColor texture: "
                << memoryMiB
                << " MiB"
                << "\nFramebuffer: COMPLETE"
                << "\nFullscreen triangles: 1"
                << std::endl;

            return true;
        }

        void printMode() const
        {
            std::cout
                << "[NATURAL COLOR] Mode "
                << mode
                << ": ";

            switch (mode)
            {
                case 0:
                    std::cout
                        << "OFF - Original image";
                    break;

                case 1:
                    std::cout
                        << "Natural color";
                    break;

                case 2:
                    std::cout
                        << "Natural color + adaptive sharpening";
                    break;

                case 3:
                    std::cout
                        << "Split comparison";
                    break;

                default:
                    break;
            }

            std::cout << std::endl;
        }
    };
}
