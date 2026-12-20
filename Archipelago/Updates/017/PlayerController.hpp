#pragma once

#include "Engine/Renderer/Camera.hpp"
#include "Game/Player/SpawnFinder.hpp"

#include <SDL3/SDL.h>

#include <glm/glm.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>

namespace Archipelago
{
    class PlayerController
    {
    public:
        using Clock = std::chrono::steady_clock;

        bool active() const
        {
            return enabled;
        }

        void update(
            Pelagos::Camera& camera,
            const TerrainSurface& surface,
            std::uint32_t seed,
            bool allowInput)
        {
            const auto now = Clock::now();

            float delta =
                std::chrono::duration<float>(
                    now - previousTime
                ).count();

            previousTime = now;

            delta = std::clamp(delta, 0.0f, 0.05f);

            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool toggle =
                keys[SDL_SCANCODE_F8];

            const bool respawnKey =
                keys[SDL_SCANCODE_F9];

            if (toggle && !previousToggle)
            {
                enabled = !enabled;

                if (enabled)
                {
                    if (!initialized ||
                        surface.generation() != worldRevision)
                    {
                        spawn(surface, seed);
                    }

                    if (!initialized)
                        enabled = false;
                }

                std::cout
                    << "\n[PLAYER MODE] "
                    << (enabled
                        ? "FIRST PERSON"
                        : "DEVELOPER FREE FLIGHT")
                    << std::endl;
            }

            if (respawnKey && !previousRespawn)
            {
                spawn(surface, seed);

                if (initialized)
                    enabled = true;
            }

            previousToggle = toggle;
            previousRespawn = respawnKey;

            if (!enabled)
                return;

            if (surface.generation() != worldRevision)
            {
                spawn(surface, seed);
            }

            if (!initialized)
            {
                enabled = false;
                return;
            }

            const bool crouching =
                allowInput && keys[SDL_SCANCODE_LCTRL];

            const bool running =
                allowInput &&
                keys[SDL_SCANCODE_LSHIFT] &&
                !crouching;

            const bool jump =
                allowInput && keys[SDL_SCANCODE_SPACE];

            if (jump && !previousJump)
            {
                jumpBuffer = 0.12f;
            }

            previousJump = jump;

            glm::vec3 forward = camera.forward();

            forward.y = 0.0f;

            if (glm::dot(forward, forward) > 0.00001f)
                forward = glm::normalize(forward);
            else
                forward = glm::vec3(0.0f, 0.0f, -1.0f);

            const glm::vec3 right =
                glm::normalize(
                    glm::cross(
                        forward,
                        glm::vec3(0.0f, 1.0f, 0.0f)
                    )
                );

            glm::vec3 input(0.0f);

            if (allowInput)
            {
                if (keys[SDL_SCANCODE_W])
                    input += forward;

                if (keys[SDL_SCANCODE_S])
                    input -= forward;

                if (keys[SDL_SCANCODE_D])
                    input += right;

                if (keys[SDL_SCANCODE_A])
                    input -= right;
            }

            if (glm::dot(input, input) > 0.00001f)
                input = glm::normalize(input);

            const float speed =
                crouching ? 0.95f :
                running ? 5.7f :
                1.8f;

            const glm::vec3 targetVelocity =
                input * speed;

            accumulator += delta;

            constexpr float fixedStep =
                1.0f / 120.0f;

            while (accumulator >= fixedStep)
            {
                simulate(
                    surface,
                    targetVelocity,
                    crouching,
                    fixedStep
                );

                accumulator -= fixedStep;
            }

            const float desiredEyeHeight =
                crouching ? 1.08f : 1.68f;

            eyeHeight +=
                (desiredEyeHeight - eyeHeight)
                * (1.0f - std::exp(-13.0f * delta));

            const float horizontalSpeed =
                std::sqrt(
                    velocity.x * velocity.x +
                    velocity.z * velocity.z
                );

            const bool moving =
                grounded && horizontalSpeed > 0.20f;

            const float bobTarget =
                moving
                ? std::min(horizontalSpeed / 5.7f, 1.0f)
                : 0.0f;

            bobWeight +=
                (bobTarget - bobWeight)
                * (1.0f - std::exp(-10.0f * delta));

            if (moving)
            {
                bobPhase += delta *
                    (7.5f + horizontalSpeed * 1.35f);
            }

            const float bob =
                std::sin(bobPhase)
                * 0.022f * bobWeight;

            landingOffset *=
                std::exp(-12.0f * delta);

            camera.position = position;

            camera.position.y +=
                eyeHeight + bob + landingOffset;
        }

    private:
        void spawn(
            const TerrainSurface& surface,
            std::uint32_t seed)
        {
            const auto begin = Clock::now();

            const auto result =
                SpawnFinder::find(surface, seed);

            worldRevision = surface.generation();

            initialized = result.found;

            if (!result.found)
            {
                std::cout
                    << "[PLAYER SPAWN] No suitable land found."
                    << std::endl;

                return;
            }

            position = result.position;

            velocity = glm::vec3(0.0f);

            eyeHeight = 1.68f;

            grounded = true;

            bobPhase = 0.0f;
            bobWeight = 0.0f;
            landingOffset = 0.0f;

            accumulator = 0.0f;

            jumpBuffer = 0.0f;
            coyoteTime = 0.0f;

            previousTime = Clock::now();

            const double milliseconds =
                std::chrono::duration<double, std::milli>(
                    Clock::now() - begin
                ).count();

            std::cout
                << "\n================================\n"
                << "[PLAYER SPAWN]\n"
                << "Seed: " << seed << "\n"
                << "Terrain revision: "
                << worldRevision << "\n"
                << "Position X: " << position.x << "\n"
                << "Ground Y: " << position.y << "\n"
                << "Position Z: " << position.z << "\n"
                << "Eye height: " << eyeHeight << " m\n"
                << "Spawn score: " << result.score << "\n"
                << "Spawn search: " << milliseconds << " ms\n"
                << "Grounded: YES\n"
                << "================================\n";
        }

        void simulate(
            const TerrainSurface& surface,
            const glm::vec3& targetVelocity,
            bool crouching,
            float dt)
        {
            constexpr float gravity = 9.81f;

            constexpr float jumpVelocity = 4.35f;

            constexpr float maximumSlopeNormal =
                0.69465837f;

            jumpBuffer =
                std::max(0.0f, jumpBuffer - dt);

            if (grounded)
                coyoteTime = 0.085f;
            else
                coyoteTime =
                    std::max(0.0f, coyoteTime - dt);

            const bool hasInput =
                glm::dot(targetVelocity, targetVelocity)
                > 0.00001f;

            const float response =
                grounded
                ? (hasInput ? 13.0f : 19.0f)
                : (hasInput ? 2.6f : 0.15f);

            const float factor =
                1.0f - std::exp(-response * dt);

            velocity.x +=
                (targetVelocity.x - velocity.x)
                * factor;

            velocity.z +=
                (targetVelocity.z - velocity.z)
                * factor;

            if (jumpBuffer > 0.0f &&
                coyoteTime > 0.0f &&
                !crouching)
            {
                velocity.y = jumpVelocity;

                grounded = false;

                jumpBuffer = 0.0f;
                coyoteTime = 0.0f;
            }

            const float oldGround =
                surface.heightAt(position.x, position.z);

            glm::vec3 candidate = position;

            candidate.x += velocity.x * dt;
            candidate.z += velocity.z * dt;

            const float boundary =
                surface.halfSize() - 1.0f;

            candidate.x = std::clamp(
                candidate.x,
                -boundary,
                boundary
            );

            candidate.z = std::clamp(
                candidate.z,
                -boundary,
                boundary
            );

            float newGround =
                surface.heightAt(candidate.x, candidate.z);

            const glm::vec3 normal =
                surface.normalAt(candidate.x, candidate.z);

            if (normal.y < maximumSlopeNormal &&
                newGround > oldGround &&
                position.y < newGround + 0.30f)
            {
                glm::vec2 horizontalNormal(
                    normal.x,
                    normal.z
                );

                const float length =
                    glm::length(horizontalNormal);

                if (length > 0.0001f)
                {
                    horizontalNormal /= length;

                    glm::vec2 horizontalVelocity(
                        velocity.x,
                        velocity.z
                    );

                    const float intoSlope =
                        glm::dot(
                            horizontalVelocity,
                            horizontalNormal
                        );

                    if (intoSlope < 0.0f)
                    {
                        horizontalVelocity -=
                            horizontalNormal * intoSlope;
                    }

                    velocity.x = horizontalVelocity.x;
                    velocity.z = horizontalVelocity.y;

                    candidate.x =
                        position.x + velocity.x * dt;

                    candidate.z =
                        position.z + velocity.z * dt;

                    candidate.x = std::clamp(
                        candidate.x,
                        -boundary,
                        boundary
                    );

                    candidate.z = std::clamp(
                        candidate.z,
                        -boundary,
                        boundary
                    );

                    newGround =
                        surface.heightAt(
                            candidate.x,
                            candidate.z
                        );
                }
            }

            // Temporary marine boundary until swimming exists.
            if (newGround < -0.65f)
            {
                candidate.x = position.x;
                candidate.z = position.z;

                velocity.x = 0.0f;
                velocity.z = 0.0f;

                newGround = oldGround;
            }

            position.x = candidate.x;
            position.z = candidate.z;

            const bool wasGrounded = grounded;

            velocity.y =
                std::max(
                    velocity.y - gravity * dt,
                    -55.0f
                );

            position.y += velocity.y * dt;

            if (position.y <= newGround ||
                (wasGrounded &&
                 velocity.y <= 0.0f &&
                 position.y - newGround < 0.12f))
            {
                if (!wasGrounded && velocity.y < -3.0f)
                {
                    landingOffset =
                        -std::min(
                            0.16f,
                            std::abs(velocity.y) * 0.018f
                        );
                }

                position.y = newGround;

                velocity.y = 0.0f;

                grounded = true;
            }
            else
            {
                grounded = false;
            }
        }

        bool enabled = false;
        bool initialized = false;
        bool grounded = false;

        bool previousToggle = false;
        bool previousRespawn = false;
        bool previousJump = false;

        glm::vec3 position{0.0f};
        glm::vec3 velocity{0.0f};

        float eyeHeight = 1.68f;

        float accumulator = 0.0f;

        float jumpBuffer = 0.0f;
        float coyoteTime = 0.0f;

        float bobPhase = 0.0f;
        float bobWeight = 0.0f;
        float landingOffset = 0.0f;

        std::uint64_t worldRevision = 0;

        Clock::time_point previousTime = Clock::now();
    };
}
