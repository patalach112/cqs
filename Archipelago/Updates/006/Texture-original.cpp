#include "Engine/Resources/Texture.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "ThirdParty/stb/stb_image.h"

#include <algorithm>
#include <iostream>

namespace Pelagos
{
    Texture::~Texture()
    {
        if (textureID != 0)
        {
            glDeleteTextures(1, &textureID);
        }
    }

    bool Texture::load(
        const std::string& path,
        bool srgb
    )
    {
        int newWidth = 0;
        int newHeight = 0;
        int channels = 0;

        stbi_uc* pixels = stbi_load(
            path.c_str(),
            &newWidth,
            &newHeight,
            &channels,
            STBI_rgb_alpha
        );

        if (!pixels)
        {
            std::cerr
                << "[TEXTURE ERROR] "
                << path
                << " : "
                << stbi_failure_reason()
                << '\n';

            return false;
        }

        GLint previousBinding = 0;

        glGetIntegerv(
            GL_TEXTURE_BINDING_2D,
            &previousBinding
        );

        GLuint newTexture = 0;

        glGenTextures(1, &newTexture);

        glBindTexture(
            GL_TEXTURE_2D,
            newTexture
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_S,
            GL_REPEAT
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_T,
            GL_REPEAT
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MIN_FILTER,
            GL_LINEAR_MIPMAP_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MAG_FILTER,
            GL_LINEAR
        );

        if (GLEW_EXT_texture_filter_anisotropic)
        {
            GLfloat maximum = 1.0f;

            glGetFloatv(
                GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT,
                &maximum
            );

            glTexParameterf(
                GL_TEXTURE_2D,
                GL_TEXTURE_MAX_ANISOTROPY_EXT,
                std::min(16.0f, maximum)
            );
        }

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            srgb ? GL_SRGB8_ALPHA8 : GL_RGBA8,
            newWidth,
            newHeight,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            pixels
        );

        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(pixels);

        if (textureID != 0 &&
            previousBinding == static_cast<GLint>(textureID))
        {
            previousBinding = 0;
        }

        glBindTexture(
            GL_TEXTURE_2D,
            static_cast<GLuint>(previousBinding)
        );

        if (textureID != 0)
        {
            glDeleteTextures(1, &textureID);
        }

        textureID = newTexture;
        width = newWidth;
        height = newHeight;

        std::cout
            << "[TEXTURE] "
            << path
            << " | "
            << width
            << "x"
            << height
            << '\n';

        return true;
    }

    void Texture::bind(unsigned int unit) const
    {
        glActiveTexture(GL_TEXTURE0 + unit);

        glBindTexture(
            GL_TEXTURE_2D,
            textureID
        );
    }
}
