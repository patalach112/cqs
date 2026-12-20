#pragma once
#include "Game/World/Physics/BoulderCollision.hpp"

#include "Game/World/Physics/TerrainSurface.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace Archipelago
{
    class SpawnFinder
    {
    public:
        struct Result
        {
            glm::vec3 position{0.0f};
            float score = 0.0f;
            bool found = false;
        };

        static Result find(
            const TerrainSurface& surface,
            std::uint32_t seed)
        {
            Result best;
            BoulderCollision spawnCollision;

            if (!surface.valid())
                return best;

            float bestScore =
                -std::numeric_limits<float>::infinity();

            std::uint32_t state =
                seed ^ 0xA8F31291u;

            auto random01 = [&]()
            {
                state = state * 1664525u + 1013904223u;

                return static_cast<float>(state >> 8)
                    / 16777216.0f;
            };

            const float range =
                surface.halfSize() * 0.92f;

            for (int i = 0; i < 12000; ++i)
            {
                const float x =
                    (random01() * 2.0f - 1.0f) * range;

                const float z =
                    (random01() * 2.0f - 1.0f) * range;

                const float h =
                    surface.heightAt(x, z);

                if (surface.waterAt(x, z).present)
                {
                    continue;
                }

                if (h < 1.8f || h > 55.0f)
                    continue;

                const glm::vec3 normal =
                    surface.normalAt(x, z);

                if (normal.y < 0.965f)
                    continue;

                float minimum = h;
                float maximum = h;

                for (int dz = -1; dz <= 1; ++dz)
                {
                    for (int dx = -1; dx <= 1; ++dx)
                    {
                        const float sample =
                            surface.heightAt(
                                x + dx * 6.0f,
                                z + dz * 6.0f
                            );

                        minimum = std::min(minimum, sample);
                        maximum = std::max(maximum, sample);
                    }
                }

                const float variation = maximum - minimum;

                if (minimum < 1.0f || variation > 2.8f)
                    continue;

                float coastScore = 0.0f;

                for (int direction = 0;
                     direction < 8;
                     ++direction)
                {
                    const float angle =
                        direction * 0.78539816339f;

                    const float dx = std::cos(angle);
                    const float dz = std::sin(angle);

                    for (int distance = 30;
                         distance <= 180;
                         distance += 30)
                    {
                        const float sample =
                            surface.heightAt(
                                x + dx * distance,
                                z + dz * distance
                            );

                        if (sample < -0.4f)
                        {
                            coastScore = std::max(
                                coastScore,
                                1.0f -
                                std::abs(distance - 90.0f)
                                    / 180.0f
                            );

                            break;
                        }
                    }
                }

                const float score =
                    normal.y * 28.0f
                    - variation * 2.5f
                    - std::abs(h - 5.0f) * 0.22f
                    + coastScore * 6.0f
                    + random01() * 2.5f;

                if (score > bestScore)
                {
                    const glm::vec3 spawnFeet(x, h, z);

                    spawnCollision.prepare(
                        surface, seed, spawnFeet
                    );

                    if (!spawnCollision.canSpawn(spawnFeet))
                        continue;

                    bestScore = score;

                    best.position =
                        glm::vec3(x, h, z);

                    best.score = score;
                    best.found = true;
                }
            }

            if (best.found)
                return best;

            for (float z = -range; z < range; z += 9.0f)
            {
                for (float x = -range; x < range; x += 9.0f)
                {
                    const float h = surface.heightAt(x, z);

                    if (surface.waterAt(x, z).present)
                    {
                        continue;
                    }

                    if (h < 1.2f)
                        continue;

                    const auto normal =
                        surface.normalAt(x, z);

                    if (normal.y > 0.90f)
                    {
                        const glm::vec3 fallbackFeet(x, h, z);

                        spawnCollision.prepare(
                            surface, seed, fallbackFeet
                        );

                        if (!spawnCollision.canSpawn(fallbackFeet))
                            continue;

                        best.position = glm::vec3(x, h, z);
                        best.found = true;
                        return best;
                    }
                }
            }

            return best;
        }
    };
}
