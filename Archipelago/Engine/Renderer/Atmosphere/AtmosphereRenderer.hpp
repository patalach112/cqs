#pragma once

#include "Engine/Renderer/Atmosphere/AtmosphereNoise.hpp"

#include <GL/glew.h>
#include <SDL3/SDL.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_inverse.hpp>

#include <cstdlib>
#include <iostream>

namespace Pelagos
{
    class AtmosphereRenderer
    {
    public:
        AtmosphereRenderer()
        {
            const auto pixels =
                AtmosphereNoise::generate();

            glCreateTextures(
                GL_TEXTURE_2D,
                1,
                &noiseTexture
            );

            glTextureStorage2D(
                noiseTexture,
                10,
                GL_R8,
                AtmosphereNoise::resolution,
                AtmosphereNoise::resolution
            );

            glTextureSubImage2D(
                noiseTexture,
                0,
                0,
                0,
                AtmosphereNoise::resolution,
                AtmosphereNoise::resolution,
                GL_RED,
                GL_UNSIGNED_BYTE,
                pixels.data()
            );

            glTextureParameteri(
                noiseTexture,
                GL_TEXTURE_MIN_FILTER,
                GL_LINEAR_MIPMAP_LINEAR
            );

            glTextureParameteri(
                noiseTexture,
                GL_TEXTURE_MAG_FILTER,
                GL_LINEAR
            );

            glTextureParameteri(
                noiseTexture,
                GL_TEXTURE_WRAP_S,
                GL_REPEAT
            );

            glTextureParameteri(
                noiseTexture,
                GL_TEXTURE_WRAP_T,
                GL_REPEAT
            );

            glGenerateTextureMipmap(
                noiseTexture
            );

            glCreateBuffers(
                1,
                &uniformBuffer
            );

            glNamedBufferData(
                uniformBuffer,
                sizeof(AtmosphereData),
                nullptr,
                GL_DYNAMIC_DRAW
            );

            if (const char* value =
                    std::getenv("ARCH_ATMOSPHERE"))
            {
                if (value[0] == '0')
                    enabled = false;
            }

            std::cout
                << "\n[ATMOSPHERIC RENDERER V1]"
                << "\nNoise resolution: 512 x 512"
                << "\nNoise octaves: 6"
                << "\nNoise format: R8"
                << "\nMip levels: 10"
                << "\nTexture unit: 10"
                << "\nUniform binding: 7"
                << "\nCloud shadows: "
                << (enabled ? "ENABLED" : "DISABLED")
                << "\nControls: H"
                << std::endl;
        }

        ~AtmosphereRenderer()
        {
            glDeleteTextures(
                1,
                &noiseTexture
            );

            glDeleteBuffers(
                1,
                &uniformBuffer
            );
        }

        AtmosphereRenderer(
            const AtmosphereRenderer&
        ) = delete;

        AtmosphereRenderer& operator=(
            const AtmosphereRenderer&
        ) = delete;

        void update(
            const glm::mat4& view,
            const glm::mat4& projection,
            const glm::vec3& cameraPosition)
        {
            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool key =
                keys[SDL_SCANCODE_H];

            if (key && !previousKey)
            {
                enabled = !enabled;

                std::cout
                    << "[ATMOSPHERE] "
                    << (enabled ? "ENABLED" : "DISABLED")
                    << std::endl;
            }

            previousKey = key;

            GLint viewport[4]{};

            glGetIntegerv(
                GL_VIEWPORT,
                viewport
            );

            const glm::mat4 rotationView =
                glm::mat4(glm::mat3(view));

            AtmosphereData data{};

            data.inverseRotationProjection =
                glm::inverse(
                    projection * rotationView
                );

            data.cameraTime = glm::vec4(
                cameraPosition,
                static_cast<float>(
                    SDL_GetTicks() % 10000000ULL
                ) * 0.001f
            );

            data.viewport = glm::vec4(
                static_cast<float>(viewport[0]),
                static_cast<float>(viewport[1]),
                static_cast<float>(viewport[2]),
                static_cast<float>(viewport[3])
            );

            data.settings = glm::vec4(
                enabled ? 1.0f : 0.0f,
                850.0f,
                0.52f,
                1.0f
            );

            glNamedBufferSubData(
                uniformBuffer,
                0,
                sizeof(AtmosphereData),
                &data
            );

            glBindBufferBase(
                GL_UNIFORM_BUFFER,
                7,
                uniformBuffer
            );

            glBindTextureUnit(
                10,
                noiseTexture
            );

            if (firstFrame)
            {
                firstFrame = false;

                std::cout
                    << "[ATMOSPHERE] First frame ready."
                    << "\nViewport: "
                    << viewport[2]
                    << " x "
                    << viewport[3]
                    << "\nUniform payload: "
                    << sizeof(AtmosphereData)
                    << " bytes"
                    << std::endl;
            }
        }

    private:
        struct alignas(16) AtmosphereData
        {
            glm::mat4 inverseRotationProjection{1.0f};
            glm::vec4 cameraTime{};
            glm::vec4 viewport{};
            glm::vec4 settings{};
        };

        static_assert(sizeof(AtmosphereData) == 112);

        GLuint noiseTexture = 0;
        GLuint uniformBuffer = 0;

        bool enabled = true;
        bool previousKey = false;
        bool firstFrame = true;
    };
}
