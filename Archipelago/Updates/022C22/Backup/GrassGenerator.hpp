#pragma once

#include "Game/World/Physics/TerrainSurface.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace Archipelago
{
    struct GrassInstance
    {
        glm::vec4 rootHeight;
        glm::vec4 appearance;
        glm::vec4 surface;
    };

    class GrassGenerator
    {
    public:
        static constexpr float chunkSize = 8.0f;
        static constexpr int gridResolution = 20;

        static std::vector<GrassInstance> generate(
            int chunkX,
            int chunkZ,
            std::uint32_t seed,
            float temperature,
            float humidity,
            const TerrainSurface& terrain)
        {
            std::vector<GrassInstance> instances;

            if (!terrain.valid())
            {
                return instances;
            }

            instances.reserve(
                gridResolution * gridResolution
            );

            humidity = std::clamp(
                humidity,
                0.0f,
                1.0f
            );

            const float originX =
                static_cast<float>(chunkX) * chunkSize;

            const float originZ =
                static_cast<float>(chunkZ) * chunkSize;

            const float spacing =
                chunkSize /
                static_cast<float>(gridResolution);

            for (int z = 0; z < gridResolution; ++z)
            {
                for (int x = 0; x < gridResolution; ++x)
                {
                    const int cellX =
                        chunkX * gridResolution + x;

                    const int cellZ =
                        chunkZ * gridResolution + z;

                    std::uint32_t state = hash(
                        seed ^
                        (static_cast<std::uint32_t>(cellX)
                            * 0x9E3779B9u) ^
                        (static_cast<std::uint32_t>(cellZ)
                            * 0x85EBCA6Bu)
                    );

                    const float wx =
                        originX +
                        (static_cast<float>(x)
                            + random(state)) * spacing;

                    const float wz =
                        originZ +
                        (static_cast<float>(z)
                            + random(state)) * spacing;

                    if (!terrain.contains(wx, wz, 1.0f))
                    {
                        continue;
                    }

                    const float ground =
                        terrain.heightAt(wx, wz);

                    if (ground < 1.15f)
                    {
                        continue;
                    }

                    if (terrain.waterAt(wx, wz).present)
                    {
                        continue;
                    }

                    const glm::vec3 normal =
                        terrain.normalAt(wx, wz);

                    if (normal.y < 0.78f)
                    {
                        continue;
                    }

                    const float localTemperature =
                        temperature - ground * 0.0065f;

                    const float temperatureFactor =
                        smooth(
                            -8.0f,
                            5.0f,
                            localTemperature
                        );

                    const float beachFactor =
                        smooth(
                            1.15f,
                            3.40f,
                            ground
                        );

                    const float slopeFactor =
                        smooth(
                            0.78f,
                            0.965f,
                            normal.y
                        );

                    const float broadPatch = noise(
                        wx * 0.046f,
                        wz * 0.046f,
                        seed ^ 0x21BE83A9u
                    );

                    const float smallPatch = noise(
                        wx * 0.235f,
                        wz * 0.235f,
                        seed ^ 0x8AC37521u
                    );

                    const float patch =
                        broadPatch * 0.68f +
                        smallPatch * 0.32f;

                    const float localMoisture =
                        std::clamp(
                            humidity +
                            (patch - 0.5f) * 0.42f,
                            0.0f,
                            1.0f
                        );

                    // PELAGOS GRASS DISTRIBUTION V2
                    const float wetCoverage =
                        smooth(0.35f, 0.85f, localMoisture);

                    const float naturalCoverage =
                        (0.08f + localMoisture * 0.98f) *
                        (0.50f + patch * 0.96f);

                    const float denseCoverage =
                        0.90f + patch * 0.18f;

                    const float coverage =
                        naturalCoverage +
                        (denseCoverage - naturalCoverage) *
                        wetCoverage;

                    const float density =
                        coverage *
                        beachFactor *
                        slopeFactor *
                        temperatureFactor;

                    if (random(state) >=
                        std::clamp(density, 0.0f, 0.995f))
                    {
                        continue;
                    }

                    const float dryness =
                        std::clamp(
                            0.92f -
                            localMoisture * 1.10f +
                            random(state) * 0.16f +
                            std::max(
                                localTemperature - 25.0f,
                                0.0f
                            ) * 0.009f,
                            0.0f,
                            1.0f
                        );

                    float height =
                        0.085f +
                        localMoisture * 0.19f +
                        patch * 0.115f;

                    height *=
                        0.62f + random(state) * 0.78f;

                    height *=
                        0.65f + temperatureFactor * 0.35f;

                    if (random(state) < 0.035f)
                    {
                        height *= 1.35f;
                    }

                    height = std::clamp(
                        height,
                        0.055f,
                        0.62f
                    );

                    GrassInstance instance{};

                    instance.rootHeight = glm::vec4(
                        wx,
                        ground,
                        wz,
                        height
                    );

                    const float bladeVariation =
                        random(state);

                    const float bladeRotation =
                        random(state) * 6.283185307f;

                    const float bladeColor =
                        random(state);

                    instance.appearance = glm::vec4(
                        bladeVariation,
                        bladeRotation,
                        dryness,
                        bladeColor
                    );

                    instance.surface = glm::vec4(
                        normal,
                        1.0f
                    );

                    instances.push_back(instance);
                }
            }

            return instances;
        }

    private:
        static std::uint32_t hash(std::uint32_t value)
        {
            value ^= value >> 16;
            value *= 0x7feb352du;
            value ^= value >> 15;
            value *= 0x846ca68bu;
            value ^= value >> 16;

            return value;
        }

        static float random(std::uint32_t& state)
        {
            state = hash(state + 0x9E3779B9u);

            return static_cast<float>(state >> 8)
                / 16777216.0f;
        }

        static float smooth(
            float low,
            float high,
            float value)
        {
            const float t = std::clamp(
                (value - low) / (high - low),
                0.0f,
                1.0f
            );

            return t * t * (3.0f - 2.0f * t);
        }

        static float lattice(
            int x,
            int z,
            std::uint32_t seed)
        {
            const std::uint32_t h = hash(
                seed ^
                (static_cast<std::uint32_t>(x)
                    * 0xB5297A4Du) ^
                (static_cast<std::uint32_t>(z)
                    * 0x68E31DA4u)
            );

            return static_cast<float>(h >> 8)
                / 16777216.0f;
        }

        static float noise(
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

            const float a = lattice(
                ix, iz, seed
            );

            const float b = lattice(
                ix + 1, iz, seed
            );

            const float c = lattice(
                ix, iz + 1, seed
            );

            const float d = lattice(
                ix + 1, iz + 1, seed
            );

            const float ab = a + (b - a) * fx;
            const float cd = c + (d - c) * fx;

            return ab + (cd - ab) * fz;
        }
    };
}
