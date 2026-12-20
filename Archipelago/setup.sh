#!/usr/bin/env bash

set -e

echo "======================================"
echo " ARCHIPELAGO - PELAGOS ENGINE"
echo " Project generator v0.0.1-dev.1"
echo "======================================"

mkdir -p Engine/Core
mkdir -p Engine/Renderer
mkdir -p Game/World
mkdir -p Assets/Shaders
mkdir -p Docs

# ==================================================
# CMAKE
# ==================================================

cat > CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.25)

project(
    Archipelago
    VERSION 0.0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(GLEW REQUIRED)

add_executable(Archipelago
    Game/Main.cpp
    Engine/Renderer/Shader.cpp
    Game/World/Terrain.cpp
)

target_include_directories(
    Archipelago
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(
    Archipelago
    PRIVATE
    SDL3::SDL3
    glm::glm
    GLEW::GLEW
    OpenGL::GL
)

if(MINGW)
    target_compile_options(
        Archipelago
        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

set_target_properties(
    Archipelago
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_custom_target(CopyAssets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Assets"
        "${CMAKE_BINARY_DIR}/bin/Assets"
)

add_dependencies(Archipelago CopyAssets)
EOF

# ==================================================
# CAMERA
# ==================================================

cat > Engine/Renderer/Camera.hpp << 'EOF'
#pragma once

#include <algorithm>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Pelagos
{
    class Camera
    {
    public:
        glm::vec3 position{0.0f, 145.0f, 270.0f};

        float yaw = -90.0f;
        float pitch = -23.0f;

        float sensitivity = 0.10f;
        float fov = 75.0f;

        glm::vec3 forward() const
        {
            const float y = glm::radians(yaw);
            const float p = glm::radians(pitch);

            return glm::normalize(glm::vec3(
                std::cos(y) * std::cos(p),
                std::sin(p),
                std::sin(y) * std::cos(p)
            ));
        }

        glm::vec3 right() const
        {
            return glm::normalize(
                glm::cross(
                    forward(),
                    glm::vec3(0.0f, 1.0f, 0.0f)
                )
            );
        }

        void rotate(float dx, float dy)
        {
            yaw += dx * sensitivity;
            pitch -= dy * sensitivity;

            pitch = std::clamp(
                pitch,
                -89.0f,
                89.0f
            );
        }

        glm::mat4 view() const
        {
            return glm::lookAt(
                position,
                position + forward(),
                glm::vec3(0.0f, 1.0f, 0.0f)
            );
        }

        glm::mat4 projection(float aspect) const
        {
            return glm::perspective(
                glm::radians(fov),
                aspect,
                0.15f,
                6000.0f
            );
        }
    };
}
EOF

# ==================================================
# SHADER HEADER
# ==================================================

cat > Engine/Renderer/Shader.hpp << 'EOF'
#pragma once

#include <GL/glew.h>

#include <glm/glm.hpp>

#include <string>

namespace Pelagos
{
    class Shader
    {
    public:
        Shader(
            const std::string& vertexPath,
            const std::string& fragmentPath
        );

        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        void use() const;

        void setMat4(
            const char* name,
            const glm::mat4& value
        ) const;

        void setVec3(
            const char* name,
            const glm::vec3& value
        ) const;

        void setFloat(
            const char* name,
            float value
        ) const;

        void setInt(
            const char* name,
            int value
        ) const;

    private:
        GLuint program = 0;
    };
}
EOF

# ==================================================
# SHADER IMPLEMENTATION
# ==================================================

cat > Engine/Renderer/Shader.cpp << 'EOF'
#include "Engine/Renderer/Shader.hpp"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace
{
    std::string readFile(const std::string& path)
    {
        std::ifstream file(path);

        if (!file)
        {
            throw std::runtime_error(
                "Cannot open shader: " + path
            );
        }

        std::stringstream stream;
        stream << file.rdbuf();

        return stream.str();
    }

    GLuint compileShader(
        GLenum type,
        const std::string& source
    )
    {
        GLuint shader = glCreateShader(type);

        const char* data = source.c_str();

        glShaderSource(shader, 1, &data, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (success != GL_TRUE)
        {
            char log[4096]{};

            glGetShaderInfoLog(
                shader,
                sizeof(log),
                nullptr,
                log
            );

            glDeleteShader(shader);

            throw std::runtime_error(
                std::string("Shader compilation failed:\n")
                + log
            );
        }

        return shader;
    }
}

namespace Pelagos
{
    Shader::Shader(
        const std::string& vertexPath,
        const std::string& fragmentPath
    )
    {
        const auto vertexSource =
            readFile(vertexPath);

        const auto fragmentSource =
            readFile(fragmentPath);

        const GLuint vertex = compileShader(
            GL_VERTEX_SHADER,
            vertexSource
        );

        GLuint fragment = 0;

        try
        {
            fragment = compileShader(
                GL_FRAGMENT_SHADER,
                fragmentSource
            );
        }
        catch (...)
        {
            glDeleteShader(vertex);
            throw;
        }

        program = glCreateProgram();

        glAttachShader(program, vertex);
        glAttachShader(program, fragment);

        glLinkProgram(program);

        glDeleteShader(vertex);
        glDeleteShader(fragment);

        GLint success = GL_FALSE;

        glGetProgramiv(
            program,
            GL_LINK_STATUS,
            &success
        );

        if (success != GL_TRUE)
        {
            char log[4096]{};

            glGetProgramInfoLog(
                program,
                sizeof(log),
                nullptr,
                log
            );

            glDeleteProgram(program);
            program = 0;

            throw std::runtime_error(
                std::string("Shader linking failed:\n")
                + log
            );
        }
    }

    Shader::~Shader()
    {
        if (program != 0)
        {
            glDeleteProgram(program);
        }
    }

    void Shader::use() const
    {
        glUseProgram(program);
    }

    void Shader::setMat4(
        const char* name,
        const glm::mat4& value
    ) const
    {
        glUniformMatrix4fv(
            glGetUniformLocation(program, name),
            1,
            GL_FALSE,
            glm::value_ptr(value)
        );
    }

    void Shader::setVec3(
        const char* name,
        const glm::vec3& value
    ) const
    {
        glUniform3fv(
            glGetUniformLocation(program, name),
            1,
            glm::value_ptr(value)
        );
    }

    void Shader::setFloat(
        const char* name,
        float value
    ) const
    {
        glUniform1f(
            glGetUniformLocation(program, name),
            value
        );
    }

    void Shader::setInt(
        const char* name,
        int value
    ) const
    {
        glUniform1i(
            glGetUniformLocation(program, name),
            value
        );
    }
}
EOF

# ==================================================
# TERRAIN HEADER
# ==================================================

cat > Game/World/Terrain.hpp << 'EOF'
#pragma once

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

        [[nodiscard]]
        int triangleCount() const
        {
            return indexCount / 3;
        }

    private:
        GLuint vao = 0;
        GLuint vbo = 0;
        GLuint ebo = 0;

        GLsizei indexCount = 0;
    };
}
EOF

# ==================================================
# TERRAIN GENERATOR
# ==================================================

cat > Game/World/Terrain.cpp << 'EOF'
#include "Game/World/Terrain.hpp"

#include <glm/gtc/noise.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace
{
    float fbm(glm::vec2 position)
    {
        float result = 0.0f;
        float amplitude = 0.5f;

        for (int i = 0; i < 6; ++i)
        {
            result += glm::simplex(position)
                * amplitude;

            position =
                glm::vec2(
                    0.8f * position.x
                    - 0.6f * position.y,

                    0.6f * position.x
                    + 0.8f * position.y
                ) * 2.03f;

            amplitude *= 0.5f;
        }

        return result;
    }

    float heightAt(
        float x,
        float z,
        const glm::vec2& offset
    )
    {
        const glm::vec2 world(x, z);

        const glm::vec2 p =
            world * 0.006f + offset;

        const float coastline =
            fbm(p * 0.85f) * 38.0f;

        const float distance =
            glm::length(world) + coastline;

        const float island =
            1.0f - glm::smoothstep(
                40.0f,
                250.0f,
                distance
            );

        const float hills =
            fbm(p * 1.35f) * 48.0f;

        const float details =
            fbm(p * 5.0f) * 5.0f;

        const float mountainNoise =
            1.0f - std::abs(
                glm::simplex(p * 1.6f)
            );

        const float mountains =
            mountainNoise
            * mountainNoise
            * 24.0f;

        return -18.0f
            + island * (
                66.0f +
                hills +
                details +
                mountains
            );
    }

    glm::vec3 terrainColor(
        float height,
        float upward
    )
    {
        const glm::vec3 sand(
            0.78f, 0.68f, 0.47f
        );

        const glm::vec3 grass(
            0.20f, 0.37f, 0.105f
        );

        const glm::vec3 rock(
            0.37f, 0.35f, 0.32f
        );

        const glm::vec3 mountain(
            0.49f, 0.48f, 0.45f
        );

        glm::vec3 color = glm::mix(
            sand,
            grass,
            glm::smoothstep(
                1.3f,
                5.5f,
                height
            )
        );

        color = glm::mix(
            color,
            rock,
            1.0f - glm::smoothstep(
                0.45f,
                0.85f,
                upward
            )
        );

        color = glm::mix(
            color,
            mountain,
            glm::smoothstep(
                50.0f,
                90.0f,
                height
            )
        );

        return color;
    }
}

namespace Archipelago
{
    Terrain::~Terrain()
    {
        if (vao != 0)
        {
            glDeleteVertexArrays(1, &vao);
            glDeleteBuffers(1, &vbo);
            glDeleteBuffers(1, &ebo);
        }
    }

    void Terrain::generate(
        int resolution,
        float size,
        std::uint32_t seed,
        bool ocean
    )
    {
        std::vector<Vertex> vertices;
        std::vector<std::uint32_t> indices;

        const int row = resolution + 1;

        vertices.resize(row * row);

        indices.reserve(
            resolution * resolution * 6
        );

        const float step =
            size / static_cast<float>(resolution);

        const glm::vec2 seedOffset(
            static_cast<float>(seed % 65536u)
                * 0.0137f,

            static_cast<float>(seed / 65536u)
                * 0.0173f
        );

        for (int z = 0; z <= resolution; ++z)
        {
            for (int x = 0; x <= resolution; ++x)
            {
                const float wx =
                    x * step - size * 0.5f;

                const float wz =
                    z * step - size * 0.5f;

                const float height =
                    ocean
                    ? 0.0f
                    : heightAt(
                        wx,
                        wz,
                        seedOffset
                    );

                auto& vertex =
                    vertices[z * row + x];

                vertex.position =
                    glm::vec3(wx, height, wz);

                vertex.normal =
                    glm::vec3(0.0f, 1.0f, 0.0f);

                vertex.color =
                    glm::vec3(
                        0.04f,
                        0.29f,
                        0.40f
                    );
            }
        }

        if (!ocean)
        {
            auto getHeight =
                [&](int x, int z)
            {
                x = std::clamp(
                    x, 0, resolution
                );

                z = std::clamp(
                    z, 0, resolution
                );

                return vertices[
                    z * row + x
                ].position.y;
            };

            for (int z = 0;
                 z <= resolution;
                 ++z)
            {
                for (int x = 0;
                     x <= resolution;
                     ++x)
                {
                    auto& vertex =
                        vertices[z * row + x];

                    const float left =
                        getHeight(x - 1, z);

                    const float right =
                        getHeight(x + 1, z);

                    const float down =
                        getHeight(x, z - 1);

                    const float up =
                        getHeight(x, z + 1);

                    vertex.normal =
                        glm::normalize(
                            glm::vec3(
                                left - right,
                                2.0f * step,
                                down - up
                            )
                        );

                    vertex.color =
                        terrainColor(
                            vertex.position.y,
                            vertex.normal.y
                        );
                }
            }
        }

        for (int z = 0; z < resolution; ++z)
        {
            for (int x = 0; x < resolution; ++x)
            {
                const std::uint32_t a =
                    z * row + x;

                const std::uint32_t b = a + 1;
                const std::uint32_t c = a + row;
                const std::uint32_t d = c + 1;

                indices.insert(
                    indices.end(),
                    {a, c, b, b, c, d}
                );
            }
        }

        indexCount =
            static_cast<GLsizei>(indices.size());

        if (vao == 0)
        {
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);
            glGenBuffers(1, &ebo);
        }

        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);

        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(Vertex),
            vertices.data(),
            GL_STATIC_DRAW
        );

        glBindBuffer(
            GL_ELEMENT_ARRAY_BUFFER,
            ebo
        );

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            indices.size()
                * sizeof(std::uint32_t),
            indices.data(),
            GL_STATIC_DRAW
        );

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, position)
            )
        );

        glEnableVertexAttribArray(1);

        glVertexAttribPointer(
            1,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, normal)
            )
        );

        glEnableVertexAttribArray(2);

        glVertexAttribPointer(
            2,
            3,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<void*>(
                offsetof(Vertex, color)
            )
        );

        glBindVertexArray(0);
    }

    void Terrain::draw() const
    {
        glBindVertexArray(vao);

        glDrawElements(
            GL_TRIANGLES,
            indexCount,
            GL_UNSIGNED_INT,
            nullptr
        );

        glBindVertexArray(0);
    }
}
EOF

# ==================================================
# VERTEX SHADER
# ==================================================

cat > Assets/Shaders/World.vert << 'EOF'
#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aColor;

uniform mat4 uView;
uniform mat4 uProjection;

uniform float uTime;
uniform int uOcean;

out vec3 vWorldPosition;
out vec3 vNormal;
out vec3 vColor;

void main()
{
    vec3 position = aPosition;
    vec3 normal = aNormal;

    if (uOcean == 1)
    {
        float waveA =
            position.x * 0.11
            + position.z * 0.055
            + uTime * 1.35;

        float waveB =
            position.z * 0.17
            - position.x * 0.042
            + uTime * 1.8;

        float waveC =
            position.x * 0.043
            + position.z * 0.029
            + uTime * 0.75;

        position.y =
            sin(waveA) * 0.32
            + sin(waveB) * 0.17
            + sin(waveC) * 0.45;

        float dx =
            cos(waveA) * 0.32 * 0.11
            - cos(waveB) * 0.17 * 0.042
            + cos(waveC) * 0.45 * 0.043;

        float dz =
            cos(waveA) * 0.32 * 0.055
            + cos(waveB) * 0.17 * 0.17
            + cos(waveC) * 0.45 * 0.029;

        normal = normalize(
            vec3(-dx, 1.0, -dz)
        );
    }

    vWorldPosition = position;
    vNormal = normal;
    vColor = aColor;

    gl_Position =
        uProjection
        * uView
        * vec4(position, 1.0);
}
EOF

# ==================================================
# FRAGMENT SHADER
# ==================================================

cat > Assets/Shaders/World.frag << 'EOF'
#version 450 core

in vec3 vWorldPosition;
in vec3 vNormal;
in vec3 vColor;

uniform vec3 uCameraPosition;
uniform vec3 uSkyColor;

uniform int uOcean;

out vec4 FragColor;

void main()
{
    vec3 normal = normalize(vNormal);

    vec3 sunDirection = normalize(
        vec3(0.55, 0.85, 0.30)
    );

    vec3 viewDirection = normalize(
        uCameraPosition - vWorldPosition
    );

    float diffuse = max(
        dot(normal, sunDirection),
        0.0
    );

    vec3 color;

    if (uOcean == 1)
    {
        float fresnel = pow(
            1.0 - clamp(
                dot(normal, viewDirection),
                0.0,
                1.0
            ),
            4.0
        );

        vec3 deepWater =
            vec3(0.012, 0.145, 0.235);

        vec3 shallowWater =
            vec3(0.025, 0.33, 0.38);

        vec3 waterColor = mix(
            deepWater,
            shallowWater,
            normal.y * 0.45
        );

        color = mix(
            waterColor,
            uSkyColor,
            0.15 + fresnel * 0.65
        );

        vec3 reflected = reflect(
            -sunDirection,
            normal
        );

        float specular = pow(
            max(
                dot(reflected, viewDirection),
                0.0
            ),
            180.0
        );

        color += vec3(
            1.0, 0.93, 0.78
        ) * specular;
    }
    else
    {
        vec3 ambient =
            vec3(0.32, 0.36, 0.40);

        vec3 sunlight =
            vec3(1.0, 0.95, 0.82);

        color = vColor * (
            ambient
            + sunlight * diffuse * 0.95
        );
    }

    float distanceToCamera = length(
        uCameraPosition - vWorldPosition
    );

    float fog = 1.0 - exp(
        -distanceToCamera
        * distanceToCamera
        * 0.00000115
    );

    color = mix(
        color,
        uSkyColor,
        clamp(fog, 0.0, 1.0)
    );

    FragColor = vec4(color, 1.0);
}
EOF

# ==================================================
# MAIN
# ==================================================

cat > Game/Main.cpp << 'EOF'
#include <GL/glew.h>

#include <SDL3/SDL.h>

#include <glm/glm.hpp>

#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Game/World/Terrain.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <stdexcept>

namespace
{
    constexpr int WINDOW_WIDTH = 1280;
    constexpr int WINDOW_HEIGHT = 720;

    using Clock = std::chrono::steady_clock;

    int runGame(SDL_Window* window)
    {
        Pelagos::Camera camera;

        Pelagos::Shader worldShader(
            "Assets/Shaders/World.vert",
            "Assets/Shaders/World.frag"
        );

        Archipelago::Terrain terrain;
        Archipelago::Terrain ocean;

        std::uint32_t seed = 84729513u;

        std::cout
            << "[World] Generating island...\n";

        terrain.generate(
            384,
            640.0f,
            seed
        );

        ocean.generate(
            512,
            3200.0f,
            seed,
            true
        );

        std::cout
            << "[World] Seed: "
            << seed << '\n';

        std::cout
            << "[World] Terrain triangles: "
            << terrain.triangleCount()
            << '\n';

        std::cout
            << "[World] Ocean triangles: "
            << ocean.triangleCount()
            << '\n';

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        glDisable(GL_CULL_FACE);

        bool running = true;
        bool wireframe = false;
        bool fullscreen = false;
        bool mouseCaptured = true;

        bool vsync =
            SDL_GL_SetSwapInterval(1);

        SDL_SetWindowRelativeMouseMode(
            window,
            true
        );

        const glm::vec3 skyColor(
            0.52f,
            0.72f,
            0.91f
        );

        auto previous = Clock::now();
        const auto start = previous;

        float fpsTimer = 0.0f;
        int frameCounter = 0;

        std::cout
            << "[Engine] Starting main loop.\n";

        while (running)
        {
            const auto now = Clock::now();

            const float rawDelta =
                std::chrono::duration<float>(
                    now - previous
                ).count();

            previous = now;

            const float deltaTime =
                std::min(rawDelta, 0.1f);

            const float elapsedTime =
                std::chrono::duration<float>(
                    now - start
                ).count();

            SDL_Event event{};

            while (SDL_PollEvent(&event))
            {
                if (event.type ==
                    SDL_EVENT_QUIT)
                {
                    running = false;
                }

                if (event.type ==
                    SDL_EVENT_MOUSE_MOTION
                    && mouseCaptured)
                {
                    camera.rotate(
                        event.motion.xrel,
                        event.motion.yrel
                    );
                }

                if (event.type ==
                    SDL_EVENT_KEY_DOWN
                    && !event.key.repeat)
                {
                    switch (event.key.scancode)
                    {
                        case SDL_SCANCODE_ESCAPE:
                            running = false;
                            break;

                        case SDL_SCANCODE_F1:
                            wireframe = !wireframe;
                            break;

                        case SDL_SCANCODE_F2:
                            camera =
                                Pelagos::Camera{};
                            break;

                        case SDL_SCANCODE_F5:
                            ++seed;

                            terrain.generate(
                                384,
                                640.0f,
                                seed
                            );

                            std::cout
                                << "[World] New seed: "
                                << seed << '\n';

                            break;

                        case SDL_SCANCODE_F11:
                            fullscreen =
                                !fullscreen;

                            SDL_SetWindowFullscreen(
                                window,
                                fullscreen
                            );

                            break;

                        case SDL_SCANCODE_V:
                        {
                            const bool desired =
                                !vsync;

                            if (
                                SDL_GL_SetSwapInterval(
                                    desired ? 1 : 0
                                )
                            )
                            {
                                vsync = desired;
                            }

                            break;
                        }

                        case SDL_SCANCODE_TAB:
                            mouseCaptured =
                                !mouseCaptured;

                            SDL_SetWindowRelativeMouseMode(
                                window,
                                mouseCaptured
                            );

                            break;

                        default:
                            break;
                    }
                }
            }

            if (!running)
            {
                break;
            }

            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            float speed = 42.0f;

            if (keys[SDL_SCANCODE_LSHIFT])
            {
                speed = 140.0f;
            }

            if (keys[SDL_SCANCODE_LALT])
            {
                speed = 8.0f;
            }

            glm::vec3 movement(0.0f);

            if (keys[SDL_SCANCODE_W])
                movement += camera.forward();

            if (keys[SDL_SCANCODE_S])
                movement -= camera.forward();

            if (keys[SDL_SCANCODE_A])
                movement -= camera.right();

            if (keys[SDL_SCANCODE_D])
                movement += camera.right();

            if (keys[SDL_SCANCODE_SPACE])
                movement.y += 1.0f;

            if (keys[SDL_SCANCODE_LCTRL])
                movement.y -= 1.0f;

            if (glm::length(movement) > 0.0001f)
            {
                camera.position +=
                    glm::normalize(movement)
                    * speed
                    * deltaTime;
            }

            int width = 0;
            int height = 0;

            SDL_GetWindowSizeInPixels(
                window,
                &width,
                &height
            );

            if (width <= 0 || height <= 0)
            {
                SDL_Delay(20);
                continue;
            }

            glViewport(0, 0, width, height);

            glClearColor(
                skyColor.r,
                skyColor.g,
                skyColor.b,
                1.0f
            );

            glClear(
                GL_COLOR_BUFFER_BIT
                | GL_DEPTH_BUFFER_BIT
            );

            glPolygonMode(
                GL_FRONT_AND_BACK,
                wireframe ? GL_LINE : GL_FILL
            );

            const float aspect =
                static_cast<float>(width)
                / static_cast<float>(height);

            worldShader.use();

            worldShader.setMat4(
                "uView",
                camera.view()
            );

            worldShader.setMat4(
                "uProjection",
                camera.projection(aspect)
            );

            worldShader.setVec3(
                "uCameraPosition",
                camera.position
            );

            worldShader.setVec3(
                "uSkyColor",
                skyColor
            );

            worldShader.setFloat(
                "uTime",
                elapsedTime
            );

            worldShader.setInt("uOcean", 0);
            terrain.draw();

            worldShader.setInt("uOcean", 1);
            ocean.draw();

            SDL_GL_SwapWindow(window);

            ++frameCounter;
            fpsTimer += rawDelta;

            if (fpsTimer >= 0.5f)
            {
                const float fps =
                    static_cast<float>(
                        frameCounter
                    ) / fpsTimer;

                char title[512]{};

                std::snprintf(
                    title,
                    sizeof(title),

                    "ARCHIPELAGO | v0.0.1-dev.1"
                    " | %.0f FPS | %.2f ms"
                    " | Seed: %u"
                    " | XYZ: %.1f %.1f %.1f"
                    " | VSync: %s",

                    fps,
                    1000.0f / std::max(fps, 0.01f),

                    static_cast<unsigned>(seed),

                    camera.position.x,
                    camera.position.y,
                    camera.position.z,

                    vsync ? "ON" : "OFF"
                );

                SDL_SetWindowTitle(
                    window,
                    title
                );

                frameCounter = 0;
                fpsTimer = 0.0f;
            }
        }

        return 0;
    }
}

int main()
{
    std::cout
        << "====================================\n"
        << " ARCHIPELAGO\n"
        << " PELAGOS ENGINE v0.0.1-dev.1\n"
        << " SINGLEPLAYER DEVELOPMENT BUILD\n"
        << "====================================\n";

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr
            << "[SDL] "
            << SDL_GetError()
            << '\n';

        return 1;
    }

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_MAJOR_VERSION,
        4
    );

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_MINOR_VERSION,
        5
    );

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_PROFILE_MASK,
        SDL_GL_CONTEXT_PROFILE_CORE
    );

    SDL_GL_SetAttribute(
        SDL_GL_DOUBLEBUFFER,
        1
    );

    SDL_GL_SetAttribute(
        SDL_GL_DEPTH_SIZE,
        24
    );

    SDL_Window* window =