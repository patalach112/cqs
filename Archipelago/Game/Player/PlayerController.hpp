#pragma once
#include "Game/World/Physics/BoulderCollision.hpp"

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

        struct Settings
        {
            float walkSpeed = 3.40f;
            float sprintSpeed = 7.20f;
            float crouchSpeed = 1.65f;
            float slowSpeed = 1.35f;

            float swimmingSpeed = 2.25f;
            float fastSwimmingSpeed = 3.65f;

            float divingSpeed = 2.50f;
            float risingSpeed = 3.00f;

            float groundAcceleration = 24.0f;
            float sprintAcceleration = 21.0f;
            float groundBraking = 32.0f;

            float airAcceleration = 6.0f;

            float gravity = 9.81f;
            float jumpVelocity = 4.20f;

            float standingEyeHeight = 1.68f;
            float crouchingEyeHeight = 1.08f;
            float swimmingEyeHeight = 1.36f;

            float swimmingDepth = 1.32f;
            float walkingDepth = 1.08f;

            float cameraMotion = 0.65f;
        };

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

            delta = std::clamp(delta, 0.0f, 0.10f);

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

                    velocity = glm::vec3(0.0f);
                    previousPosition = position;

                    accumulator = 0.0f;

                    delta = 0.0f;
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

                enabled = initialized;
                delta = 0.0f;
            }

            previousToggle = toggle;
            previousRespawn = respawnKey;

            if (!enabled)
                return;

            if (surface.generation() != worldRevision)
            {
                spawn(surface, seed);
                delta = 0.0f;
            }

            if (!initialized)
            {
                enabled = false;
                return;
            }

            Input input;

            input.sprint =
                allowInput && keys[SDL_SCANCODE_LSHIFT];

            input.crouch =
                allowInput && keys[SDL_SCANCODE_LCTRL];

            input.jump =
                allowInput && keys[SDL_SCANCODE_SPACE];

            input.slow =
                allowInput && keys[SDL_SCANCODE_LALT];

            if (input.jump &&
                !previousJump &&
                !swimming)
            {
                jumpBuffer = 0.135f;
            }

            previousJump = input.jump;

            glm::vec3 forward = camera.forward();

            forward.y = 0.0f;

            if (glm::dot(forward, forward) > 0.000001f)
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

            if (allowInput)
            {
                if (keys[SDL_SCANCODE_W])
                    input.direction += forward;

                if (keys[SDL_SCANCODE_S])
                    input.direction -= forward;

                if (keys[SDL_SCANCODE_D])
                    input.direction += right;

                if (keys[SDL_SCANCODE_A])
                    input.direction -= right;
            }

            if (glm::dot(
                    input.direction,
                    input.direction
                ) > 0.00001f)
            {
                input.direction =
                    glm::normalize(input.direction);
            }

            constexpr float fixedStep = 1.0f / 120.0f;

            accumulator += delta;

            while (accumulator >= fixedStep)
            {
                previousPosition = position;

                simulate(surface, input, fixedStep);

                accumulator -= fixedStep;
            }

            const float alpha =
                std::clamp(
                    accumulator / fixedStep,
                    0.0f,
                    1.0f
                );

            updateCamera(
                camera,
                input,
                delta,
                alpha
            );
        }

    private:
        struct Input
        {
            glm::vec3 direction{0.0f};

            bool sprint = false;
            bool crouch = false;
            bool jump = false;
            bool slow = false;
        };

        static float approach(
            float value,
            float target,
            float amount)
        {
            if (value < target)
                return std::min(value + amount, target);

            return std::max(value - amount, target);
        }

        static void moveTowards(
            glm::vec2& value,
            const glm::vec2& target,
            float maximumDelta)
        {
            const glm::vec2 difference =
                target - value;

            const float length =
                glm::length(difference);

            if (length <= maximumDelta ||
                length < 0.000001f)
            {
                value = target;
                return;
            }

            value += difference
                * (maximumDelta / length);
        }

        void simulate(
            const TerrainSurface& surface,
            const Input& input,
            float dt)
        {
            boulderCollision.prepare(
                surface, physicsSeed, position
            );

            const auto water =
                surface.waterAt(position.x, position.z);

            waterDepth =
                water.present ? water.depth : 0.0f;

            const bool canSwim =
                water.present &&
                water.depth >= settings.swimmingDepth &&
                position.y < water.level - 0.85f;

            if (!swimming && canSwim)
            {
                swimming = true;
                grounded = false;

                jumpBuffer = 0.0f;
                coyoteTime = 0.0f;

                velocity.y =
                    std::max(velocity.y * 0.35f, -4.5f);

                std::cout
                    << "\n[PLAYER WATER] ENTERED "
                    << (water.ocean ? "OCEAN" : "RIVER")
                    << " | Depth: "
                    << water.depth << " m\n";
            }

            if (swimming &&
                (!water.present ||
                 water.depth < settings.walkingDepth))
            {
                swimming = false;

                velocity.y = 0.0f;

                std::cout
                    << "[PLAYER WATER] RETURNED TO LAND\n";
            }

            if (swimming)
            {
                swim(surface, water, input, dt);
                return;
            }

            jumpBuffer =
                std::max(0.0f, jumpBuffer - dt);

            if (grounded)
                coyoteTime = 0.095f;
            else
                coyoteTime =
                    std::max(0.0f, coyoteTime - dt);

            const bool moving =
                glm::dot(
                    input.direction,
                    input.direction
                ) > 0.0001f;

            const bool sprinting =
                input.sprint &&
                !input.crouch &&
                !input.slow;

            float speed =
                input.crouch ? settings.crouchSpeed :
                input.slow ? settings.slowSpeed :
                sprinting ? settings.sprintSpeed :
                settings.walkSpeed;

            if (water.present && grounded)
            {
                const float immersion =
                    std::clamp(
                        water.depth / settings.swimmingDepth,
                        0.0f,
                        1.0f
                    );

                speed *=
                    1.0f - immersion * immersion * 0.52f;
            }

            const glm::vec2 wishDirection(
                input.direction.x,
                input.direction.z
            );

            glm::vec2 horizontal(
                velocity.x,
                velocity.z
            );

            if (grounded)
            {
                float acceleration =
                    sprinting
                    ? settings.sprintAcceleration
                    : settings.groundAcceleration;

                if (!moving)
                    acceleration = settings.groundBraking;

                if (glm::dot(horizontal, wishDirection)
                    < -0.25f)
                {
                    acceleration *= 1.35f;
                }

                moveTowards(
                    horizontal,
                    wishDirection * speed,
                    acceleration * dt
                );
            }
            else if (moving)
            {
                moveTowards(
                    horizontal,
                    wishDirection * speed,
                    settings.airAcceleration * dt
                );
            }

            velocity.x = horizontal.x;
            velocity.z = horizontal.y;

            if (jumpBuffer > 0.0f &&
                coyoteTime > 0.0f &&
                !input.crouch)
            {
                const float waterFactor =
                    std::clamp(
                        waterDepth / 1.4f,
                        0.0f,
                        1.0f
                    );

                velocity.y =
                    settings.jumpVelocity
                    * (1.0f - waterFactor * 0.38f);

                grounded = false;
                jumpBuffer = 0.0f;
                coyoteTime = 0.0f;
            }

            const float oldGround =
                surface.heightAt(position.x, position.z);

            glm::vec3 candidate = position;

            candidate.x += velocity.x * dt;
            candidate.z += velocity.z * dt;

            constrainBoundary(surface, candidate);

            float ground =
                surface.heightAt(candidate.x, candidate.z);

            const glm::vec3 normal =
                surface.normalAt(candidate.x, candidate.z);

            constexpr float maximumSlopeNormal =
                0.68199836f;

            if (normal.y < maximumSlopeNormal &&
                ground > oldGround &&
                position.y < ground + 0.24f)
            {
                glm::vec2 slope(normal.x, normal.z);

                const float length =
                    glm::length(slope);

                if (length > 0.0001f)
                {
                    slope /= length;

                    glm::vec2 movement(
                        velocity.x,
                        velocity.z
                    );

                    const float intoSlope =
                        glm::dot(movement, slope);

                    if (intoSlope < 0.0f)
                    {
                        movement -= slope * intoSlope;
                    }

                    velocity.x = movement.x;
                    velocity.z = movement.y;

                    candidate.x =
                        position.x + velocity.x * dt;

                    candidate.z =
                        position.z + velocity.z * dt;

                    constrainBoundary(surface, candidate);

                    ground =
                        surface.heightAt(
                            candidate.x,
                            candidate.z
                        );
                }
            }

            // PELAGOS BOULDER PHYSICS V1
            const float bodyHeight = input.crouch
                ? BoulderCollision::crouchingHeight
                : BoulderCollision::playerHeight;

            boulderCollision.resolveHorizontal(
                position,
                candidate,
                velocity,
                bodyHeight
            );

            constrainBoundary(surface, candidate);

            ground = surface.heightAt(
                candidate.x, candidate.z
            );

            ground = boulderCollision.supportHeight(
                position,
                candidate,
                ground
            );

            position.x = candidate.x;
            position.z = candidate.z;

            const bool wasGrounded = grounded;

            velocity.y =
                std::max(
                    velocity.y - settings.gravity * dt,
                    -55.0f
                );

            position.y += velocity.y * dt;

            const float snapDistance =
                0.16f;

            if (position.y <= ground ||
                (wasGrounded &&
                 velocity.y <= 0.0f &&
                 position.y - ground < snapDistance))
            {
                if (!wasGrounded && velocity.y < -3.0f)
                {
                    landingOffset =
                        -std::min(
                            0.135f,
                            std::abs(velocity.y) * 0.016f
                        );
                }

                position.y = ground;
                velocity.y = 0.0f;

                grounded = true;
            }
            else
            {
                grounded = false;
            }
        }

        void constrainBoundary(
            const TerrainSurface& surface,
            glm::vec3& candidate)
        {
            const float boundary =
                surface.halfSize() - 1.0f;

            candidate.x =
                std::clamp(
                    candidate.x,
                    -boundary,
                    boundary
                );

            candidate.z =
                std::clamp(
                    candidate.z,
                    -boundary,
                    boundary
                );
        }

        void swim(
            const TerrainSurface& surface,
            const WaterSurface::Sample& water,
            const Input& input,
            float dt)
        {
            grounded = false;

            jumpBuffer = 0.0f;
            coyoteTime = 0.0f;

            const float speed =
                input.sprint
                ? settings.fastSwimmingSpeed
                : settings.swimmingSpeed;

            const glm::vec2 target(
                input.direction.x * speed,
                input.direction.z * speed
            );

            glm::vec2 horizontal(
                velocity.x,
                velocity.z
            );

            const bool moving =
                glm::dot(target, target) > 0.0001f;

            const float acceleration =
                moving ? 6.8f : 4.8f;

            moveTowards(
                horizontal,
                target,
                acceleration * dt
            );

            velocity.x = horizontal.x;
            velocity.z = horizontal.y;

            const float floatingPosition =
                water.level
                - settings.swimmingEyeHeight
                + 0.22f;

            if (input.crouch && !input.jump)
            {
                velocity.y = approach(
                    velocity.y,
                    -settings.divingSpeed,
                    7.0f * dt
                );
            }
            else if (input.jump)
            {
                velocity.y = approach(
                    velocity.y,
                    settings.risingSpeed,
                    9.0f * dt
                );
            }
            else
            {
                const float difference =
                    floatingPosition - position.y;

                const float targetVertical =
                    std::clamp(
                        difference * 2.8f,
                        -1.8f,
                        1.8f
                    );

                velocity.y = approach(
                    velocity.y,
                    targetVertical,
                    6.5f * dt
                );
            }

            glm::vec3 candidate =
                position + velocity * dt;

            constrainBoundary(surface, candidate);

            const float ground =
                surface.heightAt(
                    candidate.x,
                    candidate.z
                );


            const float maximumClimb =
                position.y + 0.35f;

            if (ground > maximumClimb)
            {
                candidate.x = position.x;
                candidate.z = position.z;

                velocity.x = 0.0f;
                velocity.z = 0.0f;
            }

            // PELAGOS SHORELINE BOULDER COLLISION
            boulderCollision.resolveHorizontal(
                position,
                candidate,
                velocity,
                settings.swimmingEyeHeight + 0.14f
            );

            constrainBoundary(surface, candidate);

            const float actualGround =
                boulderCollision.supportHeight(
                    position,
                    candidate,
                    surface.heightAt(
                        candidate.x,
                        candidate.z
                    )
                );


            const auto actualWater =
                surface.waterAt(
                    candidate.x,
                    candidate.z
                );

            if (candidate.y < actualGround)
            {
                candidate.y = actualGround;

                if (velocity.y < 0.0f)
                    velocity.y = 0.0f;
            }

            if (actualWater.present)
            {
                const float maximumFloat =
                    actualWater.level
                    - settings.swimmingEyeHeight
                    + 0.32f;

                if (actualGround <= maximumFloat &&
                    candidate.y > maximumFloat)
                {
                    candidate.y = maximumFloat;

                    if (velocity.y > 0.0f)
                        velocity.y = 0.0f;
                }
            }

            position = candidate;

            if (!actualWater.present ||
                actualWater.depth < settings.walkingDepth)
            {
                swimming = false;
                grounded =
                    position.y <= actualGround + 0.12f;

                velocity.y = 0.0f;

                std::cout
                    << "[PLAYER WATER] SHORE REACHED\n";
            }

        }

        void updateCamera(
            Pelagos::Camera& camera,
            const Input& input,
            float delta,
            float alpha)
        {
            const float targetEye =
                swimming
                ? settings.swimmingEyeHeight
                : input.crouch
                    ? settings.crouchingEyeHeight
                    : settings.standingEyeHeight;

            const float eyeResponse =
                swimming ? 8.0f : 15.0f;

            eyeHeight +=
                (targetEye - eyeHeight)
                * (1.0f - std::exp(-eyeResponse * delta));

            const float horizontalSpeed =
                std::sqrt(
                    velocity.x * velocity.x
                    + velocity.z * velocity.z
                );

            const bool moving =
                horizontalSpeed > 0.12f;

            const float targetBob =
                grounded && moving && !swimming
                ? std::clamp(
                    horizontalSpeed / settings.sprintSpeed,
                    0.0f,
                    1.0f
                )
                : 0.0f;

            bobWeight +=
                (targetBob - bobWeight)
                * (1.0f - std::exp(-12.0f * delta));

            if (grounded && moving)
            {
                bobPhase +=
                    delta * (7.0f + horizontalSpeed * 1.4f);
            }

            const float walkBob =
                std::sin(bobPhase)
                * 0.026f
                * bobWeight
                * settings.cameraMotion;

            if (swimming)
            {
                swimPhase += delta * 2.15f;
            }

            const float targetSwim =
                swimming ? 1.0f : 0.0f;

            swimWeight +=
                (targetSwim - swimWeight)
                * (1.0f - std::exp(-6.0f * delta));

            const float swimBob =
                std::sin(swimPhase)
                * 0.028f
                * swimWeight
                * settings.cameraMotion;

            landingOffset *=
                std::exp(-13.0f * delta);

            camera.position =
                glm::mix(
                    previousPosition,
                    position,
                    alpha
                );

            camera.position.y +=
                eyeHeight
                + walkBob
                + swimBob
                + landingOffset * settings.cameraMotion;
        }

        void spawn(
            const TerrainSurface& surface,
            std::uint32_t seed)
        {
            const auto start = Clock::now();

            physicsSeed = seed;
            boulderCollision.clear();


            const auto result =
                SpawnFinder::find(surface, seed);

            worldRevision = surface.generation();

            initialized = result.found;

            if (!initialized)
            {
                std::cout
                    << "[PLAYER SPAWN] No suitable land found."
                    << std::endl;

                return;
            }

            position = result.position;

            boulderCollision.prepare(
                surface, physicsSeed, position
            );

            std::cout
                << "[BOULDER PHYSICS V1]"
                << " Chunks: "
                << boulderCollision.chunkCount()
                << " | Local boulders: "
                << boulderCollision.boulderCount()
                << " | Player radius: "
                << BoulderCollision::playerRadius
                << " m | 120 Hz"
                << std::endl;

            previousPosition = position;

            velocity = glm::vec3(0.0f);

            eyeHeight = settings.standingEyeHeight;

            grounded = true;
            swimming = false;

            waterDepth = 0.0f;

            accumulator = 0.0f;

            jumpBuffer = 0.0f;
            coyoteTime = 0.0f;

            bobPhase = 0.0f;
            bobWeight = 0.0f;

            swimPhase = 0.0f;
            swimWeight = 0.0f;

            landingOffset = 0.0f;

            previousTime = Clock::now();

            const double milliseconds =
                std::chrono::duration<double, std::milli>(
                    Clock::now() - start
                ).count();

            std::cout
                << "\n================================\n"
                << "[PLAYER SPAWN V2]\n"
                << "Seed: " << seed << "\n"
                << "Terrain revision: "
                << worldRevision << "\n"
                << "Position X: " << position.x << "\n"
                << "Ground Y: " << position.y << "\n"
                << "Position Z: " << position.z << "\n"
                << "Eye height: " << eyeHeight << " m\n"
                << "Spawn search: "
                << milliseconds << " ms\n"
                << "================================\n";
        }

        BoulderCollision boulderCollision;
        std::uint32_t physicsSeed = 0;

        Settings settings;

        bool enabled = false;
        bool initialized = false;

        bool grounded = false;
        bool swimming = false;

        bool previousToggle = false;
        bool previousRespawn = false;
        bool previousJump = false;

        glm::vec3 position{0.0f};
        glm::vec3 previousPosition{0.0f};
        glm::vec3 velocity{0.0f};

        float accumulator = 0.0f;

        float jumpBuffer = 0.0f;
        float coyoteTime = 0.0f;

        float eyeHeight = 1.68f;

        float bobPhase = 0.0f;
        float bobWeight = 0.0f;

        float swimPhase = 0.0f;
        float swimWeight = 0.0f;

        float landingOffset = 0.0f;

        float waterDepth = 0.0f;

        std::uint64_t worldRevision = 0;

        Clock::time_point previousTime = Clock::now();
    };
}
