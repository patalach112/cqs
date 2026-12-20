#pragma once

#include <GL/glew.h>
#include <string>

namespace Pelagos
{
    class Texture
    {
    public:
        Texture() = default;
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        bool load(
            const std::string& path,
            bool srgb = true
        );

        void bind(unsigned int unit) const;

        bool valid() const
        {
            return textureID != 0;
        }

        int getWidth() const
        {
            return width;
        }

        int getHeight() const
        {
            return height;
        }

    private:
        GLuint textureID = 0;

        int width = 0;
        int height = 0;
    };
}
