#include "Engine/Renderer/Shadows/ShadowRenderer.hpp"
#include "Engine/Renderer/Atmosphere/AtmosphereRenderer.hpp"
#include "Engine/Renderer/PostProcessing/NaturalColor.hpp"
#include "Game/World/Vegetation/Shoreline/ShorelineRenderer.hpp"
#include <cstdlib>
#include <algorithm>
#include <cmath>
#include "Game/World/Vegetation/Shoreline/ShorelineGenerator.hpp"
#include <cstdlib>
#include <string>

#include "Game/Player/PlayerController.hpp"
#include "Game/World/Vegetation/GrassRenderer.hpp"
#include "Game/World/Environment/Geology/StoneRenderer.hpp"
#include "Game/World/Vegetation/Meadow/MeadowRenderer.hpp"

#include "Engine/Diagnostics/PerformanceMonitor.hpp"

#include "Game/World/Generation/WorldSeed.hpp"
#include "Game/World/Climate/Climate.hpp"
#include "Engine/Resources/Texture.hpp"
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

        Pelagos::PerformanceMonitor performance;

        Archipelago::PlayerController player;

        std::cout
            << "\n[ARCHIPELAGO GRASS REALISM V3]\n"
            << "Version: 2.0\n"
            << "Physics frequency: 120 Hz\n"
            << "Gravity: 9.81 m/s2\n"
            << "Walking speed: 3.40 m/s\n"
            << "Running speed: 7.20 m/s\n"
            << "Swimming speed: 2.25 m/s\n"
            << "Fast swimming: 3.65 m/s\n"
            << "Water movement: ENABLED\n"
            << "Diving: ENABLED\n"
            << "Movement interpolation: ENABLED\n"
            << "Eye height: 1.68 m\n"
            << "F8: Player / Free flight\n"
            << "F9: Respawn on island\n"
            << std::endl;


        Pelagos::Frustum cameraFrustum;

        glm::mat4 visibilityView(1.0f);
        glm::mat4 visibilityProjection(1.0f);

        bool frustumCulling = true;
        bool previousCullingKey = false;

        bool geometryLOD = true;
        bool previousLODKey = false;

        std::cout
            << "[GEOMETRY LOD] Adaptive terrain LOD enabled.\n"
            << "[GEOMETRY LOD] F7: Toggle geometry LOD.\n";

        std::uint64_t lastVisibilityReport = 0;

        std::cout
            << "\n[PELAGOS VISIBILITY SYSTEM]\n"
            << "Version: 1.0\n"
            << "Terrain frustum culling: ENABLED\n"
            << "Ocean frustum culling: ENABLED\n"
            << "Multi-draw elements: ENABLED\n"
            << "Index range merging: ENABLED\n"
            << "F4: Toggle frustum culling\n"
            << std::endl;


        Pelagos::Shader worldShader(
            "Assets/Shaders/World.vert",
            "Assets/Shaders/World.frag"
        );

        Archipelago::Terrain terrain;


        // PELAGOS MSAA RUNTIME VERIFICATION V1

        GLint actualSamples = 0;
        GLint sampleBuffers = 0;

        glGetIntegerv(
            GL_SAMPLES,
            &actualSamples
        );

        glGetIntegerv(
            GL_SAMPLE_BUFFERS,
            &sampleBuffers
        );

        if (actualSamples > 1 && sampleBuffers > 0)
        {
            glEnable(GL_MULTISAMPLE);
        }

        std::cout
            << "\n[ANTI-ALIASING SYSTEM V1]\n"
            << "Multisample buffers: "
            << sampleBuffers << '\n'
            << "Actual samples: "
            << actualSamples << '\n'
            << "MSAA: "
            << ((actualSamples > 1 && sampleBuffers > 0)
                ? "ENABLED"
                : "DISABLED")
            << std::endl;

        Archipelago::GrassRenderer grassRenderer;

        Archipelago::StoneRenderer stoneRenderer;
        Archipelago::MeadowRenderer meadowRenderer;
        Archipelago::ShorelineRenderer shorelineRenderer;
    Pelagos::NaturalColor naturalColor;
        Pelagos::AtmosphereRenderer atmosphereRenderer;
        Pelagos::ShadowRenderer shadowRenderer;

        Archipelago::Terrain ocean;

        std::uint32_t seed =
            Archipelago::WorldSeed::initial();

        Archipelago::Climate climate =
            Archipelago::Climate::generate(seed);

        climate.print();

        Pelagos::Texture meadowTexture;
        Pelagos::Texture wildTexture;
        Pelagos::Texture dryTexture;


        std::cout
            << "\n[PELAGOS] Loading terrain materials...\n";

        Pelagos::Texture grassTexture;
        Pelagos::Texture sandTexture;
        Pelagos::Texture rockTexture;
        Pelagos::Texture soilTexture;

        const bool grassLoaded = grassTexture.load(
            "Assets/Textures/Terrain/Grass.jpg",
            true
        );

        const bool sandLoaded = sandTexture.load(
            "Assets/Textures/Terrain/Sand.jpg",
            true
        );

        const bool rockLoaded = rockTexture.load(
            "Assets/Textures/Terrain/Rock.jpg",
            true
        );

        const bool soilLoaded = soilTexture.load(
            "Assets/Textures/Terrain/Soil.jpg",
            true
        );

        if (
            !grassLoaded ||
            !sandLoaded ||
            !rockLoaded ||
            !soilLoaded
        )
        {
            std::cerr
                << "[PELAGOS] Terrain material loading failed.\n";

            return 1;
        }

        worldShader.use();

        worldShader.setInt("uGrassTexture", 1);
        worldShader.setInt("uSandTexture", 2);
        worldShader.setInt("uRockTexture", 3);
        worldShader.setInt("uSoilTexture", 4);

        grassTexture.bind(1);
        sandTexture.bind(2);
        rockTexture.bind(3);
        soilTexture.bind(4);

        const bool meadowLoaded =
            meadowTexture.load(
                "Assets/Textures/Terrain/Grass/Meadow.jpg",
                true
            );

        const bool wildLoaded =
            wildTexture.load(
                "Assets/Textures/Terrain/Grass/Wild.jpg",
                true
            );

        const bool dryLoaded =
            dryTexture.load(
                "Assets/Textures/Terrain/Grass/Dry.jpg",
                true
            );

        if (meadowLoaded)
            meadowTexture.bind(5);
        else
            grassTexture.bind(5);

        if (wildLoaded)
            wildTexture.bind(6);
        else if (meadowLoaded)
            meadowTexture.bind(6);
        else
            grassTexture.bind(6);

        if (dryLoaded)
            dryTexture.bind(7);
        else
            grassTexture.bind(7);

        worldShader.setInt("uMeadowTexture", 5);
        worldShader.setInt("uWildTexture", 6);
        worldShader.setInt("uDryTexture", 7);

        glActiveTexture(GL_TEXTURE0);

        std::cout
            << "[CLIMATE] Meadow: "
            << (meadowLoaded ? "OK" : "FALLBACK")
            << '\n'
            << "[CLIMATE] Wild: "
            << (wildLoaded ? "OK" : "FALLBACK")
            << '\n'
            << "[CLIMATE] Dry: "
            << (dryLoaded ? "OK" : "FALLBACK")
            << '\n';


        glActiveTexture(GL_TEXTURE0);

        std::cout
            << "[PELAGOS] Terrain materials ready.\n\n";


        std::cout
            << "[World] Generating island...\n";

        terrain.generate(
            768,
            3456.0f,
            seed
        );

        ocean.generate(
            512,
            6400.0f,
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
        bool fpsLimit = true;
        GLuint skyVAO = 0;
        GLuint skyVBO = 0;
        glGenVertexArrays(1, &skyVAO);
        glGenBuffers(1, &skyVBO);

        glBindVertexArray(skyVAO);
        glBindBuffer(GL_ARRAY_BUFFER, skyVBO);

        const float skyQuad[] = {
            -1.0f, -1.0f, 0.0f,
             3.0f, -1.0f, 0.0f,
            -1.0f,  3.0f, 0.0f,
        };

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(skyQuad),
            skyQuad,
            GL_STATIC_DRAW
        );

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE, 0, nullptr
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        bool wireframe = false;
        bool fullscreen = false;
        bool mouseCaptured = false;

        // SDL3 returns true on success (unlike SDL2's zero-on-success API).
        bool vsync = SDL_GL_SetSwapInterval(1);

        if (!vsync)
        {
            std::cerr
                << "[Engine] Could not enable VSync: "
                << SDL_GetError() << '\n';
        }

        mouseCaptured = SDL_SetWindowRelativeMouseMode(
            window,
            true
        );

        if (!mouseCaptured)
        {
            std::cerr
                << "[Input] Could not capture the mouse: "
                << SDL_GetError() << '\n';
        }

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
                            seed =
                                Archipelago::WorldSeed::next(seed);
                            climate =
                                Archipelago::Climate::generate(seed);
                            climate.print();

                            terrain.generate(
                                768,
                                3456.0f,
                                seed
                            );

                            ocean.generate(
                                512,
                                6400.0f,
                                seed,
                                true
                            );

                            std::cout
                                << "[World] New seed: "
                                << seed << '\n';

                            break;

                        case SDL_SCANCODE_F6:
                            fpsLimit = !fpsLimit;
                            std::cout
                                << "[Engine] FPS limit: "
                                << (fpsLimit ? "144" : "OFF")
                                << std::endl;
                            break;

                        case SDL_SCANCODE_F11:
                        {
                            const bool desired = !fullscreen;

                            if (
                                SDL_SetWindowFullscreen(
                                    window,
                                    desired
                                )
                            )
                            {
                                fullscreen = desired;
                            }
                            else
                            {
                                std::cerr
                                    << "[Window] Could not change fullscreen mode: "
                                    << SDL_GetError() << '\n';
                            }

                            break;
                        }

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
                            else
                            {
                                std::cerr
                                    << "[Engine] Could not change VSync: "
                                    << SDL_GetError() << '\n';
                            }

                            break;
                        }

                        case SDL_SCANCODE_TAB:
                        {
                            const bool desired = !mouseCaptured;

                            if (
                                SDL_SetWindowRelativeMouseMode(
                                    window,
                                    desired
                                )
                            )
                            {
                                mouseCaptured = desired;
                            }
                            else
                            {
                                std::cerr
                                    << "[Input] Could not change mouse capture: "
                                    << SDL_GetError() << '\n';
                            }

                            break;
                        }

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
                speed = 360.0f;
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



            // PELAGOS SHORELINE DEVELOPER PREVIEW
            {
                static bool shorelinePreviewChecked = false;

                if (!shorelinePreviewChecked)
                {
                    shorelinePreviewChecked = true;

                    const char* preview =
                        std::getenv("ARCH_SHORE_PREVIEW");

                    if (preview != nullptr &&
                        preview[0] == '1' &&
                        seed == 84729521u &&
                        terrain.surface().valid())
                    {
                        std::size_t bestCount = 0;

                        glm::vec3 target{0.0f};
                        bool found = false;

                        for (int z = 10; z <= 47; ++z)
                        {
                            for (int x = -8; x <= 5; ++x)
                            {
                                const auto plants =
                                    Archipelago::ShorelineGenerator::generate(
                                        x,
                                        z,
                                        seed,
                                        climate.temperature,
                                        climate.humidity,
                                        terrain.surface());

                                std::size_t freshwater = 0;

                                glm::vec3 candidate{0.0f};

                                bool hasCattail = false;

                                for (const auto& plant : plants)
                                {
                                    const int species =
                                        static_cast<int>(
                                            plant.appearance.x);

                                    if (species == 0 ||
                                        species == 1)
                                    {
                                        ++freshwater;

                                        if (!hasCattail ||
                                            species == 1)
                                        {
                                            candidate = glm::vec3(
                                                plant.rootHeight);

                                            if (species == 1)
                                                hasCattail = true;
                                        }
                                    }
                                }

                                if (freshwater > bestCount)
                                {
                                    bestCount = freshwater;
                                    target = candidate;
                                    found = true;
                                }
                            }

                            if (bestCount >= 12)
                                break;
                        }

                        if (found)
                        {
                            glm::vec3 eye =
                                target + glm::vec3(
                                    3.8f,
                                    2.1f,
                                    4.6f);

                            const float ground =
                                terrain.surface().heightAt(
                                    eye.x, eye.z);

                            eye.y = std::max(
                                eye.y,
                                ground + 1.8f);

                            const glm::vec3 look =
                                glm::normalize(
                                    target +
                                    glm::vec3(0.0f, 0.85f, 0.0f)
                                    - eye);

                            camera.position = eye;

                            camera.yaw =
                                std::atan2(look.z, look.x)
                                * 57.2957795f;

                            camera.pitch =
                                std::asin(
                                    std::clamp(
                                        look.y,
                                        -1.0f,
                                        1.0f))
                                * 57.2957795f;

                            std::cout
                                << "[SHORELINE PREVIEW]\n"
                                << "Freshwater clusters in chunk: "
                                << bestCount << '\n'
                                << "Target X: " << target.x
                                << " Y: " << target.y
                                << " Z: " << target.z
                                << std::endl;
                        }
                        else
                        {
                            std::cout
                                << "[SHORELINE PREVIEW] "
                                << "No freshwater reeds found.\n";
                        }
                    }
                }
            }
            player.update(
                camera,
                terrain.surface(),
                seed,
                mouseCaptured &&
                SDL_GetKeyboardFocus() == window
            );

            grassRenderer.update(
                terrain.surface(),
                seed,
                climate.temperature,
                climate.humidity,
                camera.position
            );

            stoneRenderer.update(
                terrain.surface(),
                seed,
                camera.position
            );

            meadowRenderer.update(
                terrain.surface(),
                seed,
                climate.temperature,
                climate.humidity,
                camera.position
            );


            shorelineRenderer.update(
                terrain.surface(),
                seed,
                climate.temperature,
                climate.humidity,
                camera.position);

        naturalColor.update();

            performance.beginFrame();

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
                (visibilityView = camera.view())
            );

            worldShader.setMat4(
                "uProjection",
                (visibilityProjection = camera.projection(aspect))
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

            worldShader.setInt("uHeightMap", 0);
            worldShader.setInt("uOceanMask", 8);

            worldShader.setFloat(
                "uTemperature",
                climate.temperature
            );

            worldShader.setFloat(
                "uHumidity",
                climate.humidity
            );

            worldShader.setFloat(
                "uClimateVariation",
                climate.variation
            );

            worldShader.setVec3(
                "uClimateOffset",
                glm::vec3(
                    climate.offsetX,
                    0.0f,
                    climate.offsetZ
                )
            );


            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            glDepthMask(GL_FALSE);
            glDisable(GL_DEPTH_TEST);


            // PELAGOS ATMOSPHERIC WORLD V1
            atmosphereRenderer.update(
                visibilityView,
                visibilityProjection,
                camera.position
            );

            worldShader.setInt("uOcean", 2);
            glBindVertexArray(skyVAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            glBindVertexArray(0);

            glEnable(GL_DEPTH_TEST);
            glDepthMask(GL_TRUE);

            glPolygonMode(
                GL_FRONT_AND_BACK,
                wireframe ? GL_LINE : GL_FILL
            );

            worldShader.setInt("uOcean", 0);

            if (!wireframe)
            {
                glEnable(GL_CULL_FACE);
                glCullFace(GL_BACK);
                glFrontFace(GL_CCW);
            }


            const bool cullingKey =
                SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_F4];

            if (cullingKey && !previousCullingKey)
            {
                frustumCulling = !frustumCulling;

                terrain.resetVisibilityTiming();
                ocean.resetVisibilityTiming();

                std::cout
                    << "\n[VISIBILITY] Frustum culling: "
                    << (frustumCulling ? "ON" : "OFF")
                    << std::endl;
            }

            previousCullingKey = cullingKey;

            cameraFrustum.update(
                visibilityProjection * visibilityView
            );


            const bool lodKey =
                SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_F7];

            if (lodKey && !previousLODKey)
            {
                geometryLOD = !geometryLOD;

                terrain.resetVisibilityTiming();
                ocean.resetVisibilityTiming();

                std::cout
                    << "\n[GEOMETRY LOD] "
                    << (geometryLOD ? "ON" : "OFF")
                    << std::endl;
            }

            previousLODKey = lodKey;

            GLint lodViewport[4]{};

            glGetIntegerv(GL_VIEWPORT, lodViewport);

            const float lodProjectionScale =
                0.5f
                * static_cast<float>(lodViewport[3])
                * std::abs(visibilityProjection[1][1]);

            terrain.prepareVisibility(
                cameraFrustum,
                frustumCulling,
                false,
                camera.position,
                lodProjectionScale,
                geometryLOD
            );

            ocean.prepareVisibility(
                cameraFrustum,
                frustumCulling,
                true,
                camera.position,
                lodProjectionScale,
                false
            );

            performance.skyFinished();

            // PELAGOS DYNAMIC SHADOW RENDERER V1
            shadowRenderer.render(
                terrain,
                stoneRenderer,
                visibilityView,
                visibilityProjection,
                camera.position,
                wireframe
            );

            worldShader.use();

            // PELAGOS GRASS GROUND MATERIAL V2
            worldShader.setInt(
                "uGrassGroundEnabled",
                grassRenderer.active() && !wireframe ? 1 : 0
            );

            terrain.drawVisible();
            performance.terrainFinished();

            // PELAGOS GEOLOGICAL ENVIRONMENT V1
            if (!wireframe)
            {
                stoneRenderer.draw(
                    visibilityView,
                    visibilityProjection,
                    camera.position,
                    cameraFrustum
                );
                performance.geologyFinished();

                worldShader.use();
            }


            // PELAGOS PROCEDURAL VEGETATION V1
            if (!wireframe)
            {
                glDisable(GL_CULL_FACE);

                grassRenderer.draw(
                    visibilityView,
                    visibilityProjection,
                    camera.position
                );
                performance.grassFinished();


                // PELAGOS LIVING MEADOWS V1
                glDisable(GL_CULL_FACE);

                meadowRenderer.draw(
                    visibilityView,
                    visibilityProjection,
                    camera.position,
                    cameraFrustum
                );

                worldShader.use();
                glEnable(GL_CULL_FACE);
            }


            // PELAGOS SHORELINE VEGETATION V1
            if (!wireframe)
            {
                glDisable(GL_CULL_FACE);

                shorelineRenderer.draw(
                    visibilityView,
                    visibilityProjection,
                    camera.position,
                    cameraFrustum);

                worldShader.use();
                glEnable(GL_CULL_FACE);
            }

            performance.meadowFinished();

            glDisable(GL_CULL_FACE);


            worldShader.setInt("uOcean", 1);
            ocean.drawVisible();
            performance.oceanFinished();

            // Independent freshwater rendering.
            worldShader.setInt("uOcean", 3);
            terrain.drawRivers();
            performance.riversFinished();



        // PELAGOS NATURAL COLOR PIPELINE V1
        if (!wireframe)
        {
            naturalColor.draw();
        }

            performance.beforeSwap();
            SDL_GL_SwapWindow(window);
            performance.afterSwap(seed);

            if (performance.reportNumber() != lastVisibilityReport)
            {
                lastVisibilityReport =
                    performance.reportNumber();

                terrain.reportVisibility("TERRAIN");
                ocean.reportVisibility("OCEAN");

                const std::uint32_t submitted =
                    terrain.submittedTriangles()
                    + ocean.submittedTriangles();

                const std::uint32_t original =
                    static_cast<std::uint32_t>(
                        terrain.triangleCount()
                        + ocean.triangleCount()
                    );

                std::cout
                    << "\n[COMBINED SURFACE VISIBILITY]\n"
                    << "Original triangles: "
                    << original << "\n"
                    << "Submitted triangles: "
                    << submitted << "\n"
                    << "Skipped triangles: "
                    << original - submitted << "\n"
                    << "Frustum valid: "
                    << (cameraFrustum.isValid() ? "YES" : "NO")
                    << "\n"
                    << "========================================\n"
                    << std::flush;
            }


            const bool focused =
                (SDL_GetWindowFlags(window)
                & SDL_WINDOW_INPUT_FOCUS) != 0;

            const double targetFPS =
                !focused ? 30.0 :
                (fpsLimit ? 144.0 : 0.0);

            if (targetFPS > 0.0)
            {
                const double frameSeconds =
                    std::chrono::duration<double>(
                        Clock::now() - now
                    ).count();

                const double remaining =
                    (1.0 / targetFPS) - frameSeconds;

                if (remaining > 0.0)
                {
                    SDL_DelayNS(
                        static_cast<Uint64>(
                            remaining * 1000000000.0
                        )
                    );
                }
            }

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

                    "ARCHIPELAGO | v0.0.3-dev.7C.2"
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

        glDeleteBuffers(1, &skyVBO);
        glDeleteVertexArrays(1, &skyVAO);
        return 0;
    }
}

int main()
{
    std::cout
        << "====================================\n"
        << " ARCHIPELAGO\n"
        << " PELAGOS ENGINE v0.0.3-dev.7C.2\n"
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

    // PELAGOS MULTISAMPLE ANTI-ALIASING V1

    int requestedMSAA = 0;

    if (const char* msaaSetting = std::getenv("ARCH_MSAA"))
    {
        const std::string value(msaaSetting);

        if (value == "2")
        {
            requestedMSAA = 2;
        }
        else if (value == "4")
        {
            requestedMSAA = 4;
        }
    }

    SDL_GL_SetAttribute(
        SDL_GL_MULTISAMPLEBUFFERS,
        requestedMSAA > 0 ? 1 : 0
    );

    SDL_GL_SetAttribute(
        SDL_GL_MULTISAMPLESAMPLES,
        requestedMSAA
    );

    std::cout
        << "[ANTI-ALIASING] Requested MSAA: "
        << requestedMSAA
        << "x"
        << std::endl;

    SDL_Window* window =
        SDL_CreateWindow(
            "ARCHIPELAGO - Loading...",
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            SDL_WINDOW_OPENGL
                | SDL_WINDOW_RESIZABLE
                | SDL_WINDOW_HIGH_PIXEL_DENSITY
        );

    if (!window)
    {
        std::cerr
            << "[Window] "
            << SDL_GetError()
            << '\n';

        SDL_Quit();
        return 1;
    }

    SDL_GLContext context =
        SDL_GL_CreateContext(window);

    if (!context)
    {
        std::cerr
            << "[OpenGL] "
            << SDL_GetError()
            << '\n';

        SDL_DestroyWindow(window);
        SDL_Quit();

        return 1;
    }

    glewExperimental = GL_TRUE;

    const GLenum glewResult = glewInit();

    if (glewResult != GLEW_OK)
    {
        std::cerr
            << "[GLEW] "
            << glewGetErrorString(glewResult)
            << '\n';

        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();

        return 1;
    }

    glGetError();

    std::cout
        << "[GPU] "
        << glGetString(GL_RENDERER)
        << '\n';

    std::cout
        << "[OpenGL] "
        << glGetString(GL_VERSION)
        << '\n';

    std::cout
        << "[GLSL] "
        << glGetString(
            GL_SHADING_LANGUAGE_VERSION
        )
        << '\n';

    int exitCode = 0;

    try
    {
        exitCode = runGame(window);
    }
    catch (const std::exception& error)
    {
        std::cerr
            << "[FATAL] "
            << error.what()
            << '\n';

        exitCode = 1;
    }

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);

    SDL_Quit();

    std::cout
        << "[Engine] Shutdown complete.\n";

    return exitCode;
}
