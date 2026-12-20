#pragma once

#include "Game/World/Environment/EnvironmentObject.hpp"
#include "Game/World/Physics/TerrainSurface.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace Archipelago
{
    struct StoneInstance
    {
        glm::vec4 positionRadius;
        glm::vec4 proportionsAngle;
        glm::vec4 appearance;
        glm::vec4 groundNormal;
    };

    struct StoneObject
    {
        EnvironmentObjectId id;

        StoneInstance instance;
    };

    class StoneGenerator
    {
    public:
        static constexpr float chunkSize = 24.0f;

        static std::vector<StoneObject> generate(
            int chunkX,
            int chunkZ,
            std::uint32_t seed,
            const TerrainSurface& terrain)
        {
            using Random = EnvironmentRandom;

            std::vector<StoneObject> objects;

            if (!terrain.valid())
            {
                return objects;
            }

            objects.reserve(64);

            const float originX =
                static_cast<float>(chunkX) * chunkSize;

            const float originZ =
                static_cast<float>(chunkZ) * chunkSize;

            const std::uint32_t baseSeed =
                Random::chunkSeed(
                    seed,
                    chunkX,
                    chunkZ,
                    0x713B5A92u
                );

            constexpr int clusterCount = 9;

            for (int cluster = 0;
                 cluster < clusterCount;
                 ++cluster)
            {
                std::uint32_t state = Random::hash(
                    baseSeed ^
                    (static_cast<std::uint32_t>(cluster)
                        * 0x9E3779B9u)
                );

                const float centerX =
                    originX +
                    Random::range(state, 0.0f, chunkSize);

                const float centerZ =
                    originZ +
                    Random::range(state, 0.0f, chunkSize);

                if (!terrain.contains(
                    centerX, centerZ, 1.0f))
                {
                    continue;
                }

                const float ground = terrain.heightAt(
                    centerX,
                    centerZ
                );

                if (ground < -0.1f)
                {
                    continue;
                }

                const glm::vec3 normal =
                    terrain.normalAt(centerX, centerZ);

                const float slope = std::clamp(
                    (1.0f - normal.y) * 5.5f,
                    0.0f,
                    1.0f
                );

                const float coast =
                    1.0f - smooth(
                        0.8f,
                        5.0f,
                        ground
                    );

                const float region = regionalNoise(
                    centerX * 0.012f,
                    centerZ * 0.012f,
                    seed
                );

                const float probability =
                    std::clamp(
                        0.19f +
                        region * 0.33f +
                        coast * 0.32f +
                        slope * 0.44f,
                        0.08f,
                        0.96f
                    );

                if (Random::next(state) > probability)
                {
                    continue;
                }

                const int members =
                    4 + static_cast<int>(
                        Random::next(state) * 11.0f
                    );

                const float spread =
                    Random::range(state, 0.8f, 3.8f);

                const float clusterScale =
                    Random::range(state, 0.65f, 1.45f);

                for (int member = 0;
                     member < members;
                     ++member)
                {
                    const std::uint32_t index =
                        static_cast<std::uint32_t>(
                            cluster * 32 + member
                        );

                    std::uint32_t local =
                        Random::hash(
                            baseSeed ^
                            ((index + 1u) * 0xD1B54A35u)
                        );

                    const float angle =
                        Random::range(
                            local,
                            0.0f,
                            6.283185307f
                        );

                    const float distance =
                        std::sqrt(Random::next(local))
                        * spread;

                    const float x =
                        centerX + std::cos(angle) * distance;

                    const float z =
                        centerZ + std::sin(angle) * distance;

                    float diameter;

                    const float type =
                        Random::next(local);

                    if (type < 0.53f)
                    {
                        diameter = Random::range(
                            local, 0.045f, 0.145f
                        );
                    }
                    else if (type < 0.90f)
                    {
                        diameter = Random::range(
                            local, 0.15f, 0.36f
                        );
                    }
                    else
                    {
                        diameter = Random::range(
                            local, 0.36f, 0.72f
                        );
                    }

                    diameter *= clusterScale;

                    addStone(
                        objects,
                        terrain,
                        seed,
                        chunkX,
                        chunkZ,
                        index,
                        x,
                        z,
                        diameter,
                        local
                    );
                }
            }

            for (int i = 0; i < 3; ++i)
            {
                const std::uint32_t index =
                    1000u + static_cast<std::uint32_t>(i);

                std::uint32_t state = Random::hash(
                    baseSeed ^
                    (index * 0x94D049BBu)
                );

                const float x = originX +
                    Random::range(state, 0.0f, chunkSize);

                const float z = originZ +
                    Random::range(state, 0.0f, chunkSize);

                if (!terrain.contains(x, z, 3.0f))
                {
                    continue;
                }

                const float y = terrain.heightAt(x, z);

                if (y < 0.15f)
                {
                    continue;
                }

                const glm::vec3 normal =
                    terrain.normalAt(x, z);

                const float slope = std::clamp(
                    (1.0f - normal.y) * 6.5f,
                    0.0f,
                    1.0f
                );

                const float coast =
                    1.0f - smooth(1.0f, 6.0f, y);

                const float region = regionalNoise(
                    x * 0.008f,
                    z * 0.008f,
                    seed ^ 0xA7913C59u
                );

                const float probability =
                    std::clamp(
                        0.035f +
                        region * 0.075f +
                        slope * 0.42f +
                        coast * 0.11f,
                        0.0f,
                        0.80f
                    );

                if (Random::next(state) > probability)
                {
                    continue;
                }

                const float roll = Random::next(state);

                const float diameter =
                    0.75f +
                    roll * roll * 2.25f;

                addStone(
                    objects,
                    terrain,
                    seed,
                    chunkX,
                    chunkZ,
                    index,
                    x,
                    z,
                    diameter,
                    state
                );
            }

            return objects;
        }

    private:
        static void addStone(
            std::vector<StoneObject>& objects,
            const TerrainSurface& terrain,
            std::uint32_t seed,
            int chunkX,
            int chunkZ,
            std::uint32_t index,
            float x,
            float z,
            float diameter,
            std::uint32_t& state)
        {
            using Random = EnvironmentRandom;

            const float radius = diameter * 0.5f;

            if (!terrain.contains(
                x, z, radius + 0.6f))
            {
                return;
            }

            const float ground =
                terrain.heightAt(x, z);

            if (ground < 0.045f)
            {
                return;
            }

            if (terrain.waterAt(x, z).present)
            {
                return;
            }

            const glm::vec3 normal =
                terrain.normalAt(x, z);

            if (normal.y < 0.50f)
            {
                return;
            }

            const float coast =
                1.0f - smooth(
                    0.8f,
                    5.0f,
                    ground
                );

            const float scaleX = Random::range(
                state, 0.85f, 1.28f
            );

            const float scaleZ = Random::range(
                state, 0.67f, 1.18f
            );

            float scaleY;

            if (diameter < 0.30f)
            {
                scaleY = Random::range(
                    state, 0.30f, 0.72f
                );
            }
            else
            {
                scaleY = Random::range(
                    state, 0.48f, 1.05f
                );
            }

            scaleY *= 1.0f - coast * 0.12f;

            const float yaw = Random::range(
                state, 0.0f, 6.283185307f
            );

            const float burial = Random::range(
                state, 0.25f, 0.64f
            );

            const float height =
                radius * scaleY;

            const float centerY =
                ground + height * (1.0f - burial);

            const float variation =
                Random::next(state);

            const float brightness = Random::range(
                state, 0.67f, 1.25f
            );

            const float warmTint = Random::range(
                state, -0.10f, 0.14f
            );

            const float roughness =
                Random::range(
                    state, 0.55f, 1.0f
                ) * (1.0f - coast * 0.58f);

            for (const auto& other : objects)
            {
                const auto& p =
                    other.instance.positionRadius;

                const float dx = x - p.x;
                const float dz = z - p.z;

                const float separation =
                    (radius + p.w) * 0.72f;

                if (dx * dx + dz * dz <
                    separation * separation)
                {
                    return;
                }
            }

            StoneObject object{};

            object.id.seed = seed;
            object.id.chunkX = chunkX;
            object.id.chunkZ = chunkZ;
            object.id.localIndex = index;

            object.id.kind =
                diameter >= 0.70f
                ? EnvironmentKind::Boulder
                : EnvironmentKind::Stone;

            object.instance.positionRadius =
                glm::vec4(
                    x,
                    centerY,
                    z,
                    radius
                );

            object.instance.proportionsAngle =
                glm::vec4(
                    scaleX,
                    scaleY,
                    scaleZ,
                    yaw
                );

            object.instance.appearance =
                glm::vec4(
                    variation,
                    brightness,
                    warmTint,
                    roughness
                );

            object.instance.groundNormal =
                glm::vec4(
                    normal,
                    ground
                );

            objects.push_back(object);
        }

        static float smooth(
            float a,
            float b,
            float value)
        {
            const float t = std::clamp(
                (value - a) / (b - a),
                0.0f,
                1.0f
            );

            return t * t * (3.0f - 2.0f * t);
        }

        static float regionalNoise(
            float x,
            float z,
            std::uint32_t seed)
        {
            const int ix =
                static_cast<int>(std::floor(x));

            const int iz =
                static_cast<int>(std::floor(z));

            const float fx = smooth(
                0.0f,
                1.0f,
                x - static_cast<float>(ix)
            );

            const float fz = smooth(
                0.0f,
                1.0f,
                z - static_cast<float>(iz)
            );

            auto sample = [seed](int sx, int sz)
            {
                const auto value =
                    EnvironmentRandom::chunkSeed(
                        seed,
                        sx,
                        sz,
                        0x913D529Bu
                    );

                return static_cast<float>(
                    value >> 8
                ) / 16777216.0f;
            };

            const float a = sample(ix, iz);
            const float b = sample(ix + 1, iz);
            const float c = sample(ix, iz + 1);
            const float d = sample(ix + 1, iz + 1);

            const float ab = a + (b - a) * fx;
            const float cd = c + (d - c) * fx;

            return ab + (cd - ab) * fz;
        }
    };
}
