#pragma once

#include "Game/World/Vegetation/Shoreline/ShorelineEcology.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace Archipelago
{
    enum class ShoreSpecies : std::uint8_t
    {
        Reed = 0,
        Cattail = 1,
        WetGrass = 2,
        DuneGrass = 3
    };

    struct ShoreInstance
    {
        glm::vec4 rootHeight;
        glm::vec4 appearance;
        glm::vec4 variation;
    };

    class ShorelineGenerator
    {
    public:
        static constexpr float chunkSize = 16.0f;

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

        static float random01(std::uint32_t& state)
        {
            state = hash(state + 0x9E3779B9u);

            return static_cast<float>(state >> 8)
                / 16777216.0f;
        }

        static float lattice(
            int x,
            int z,
            std::uint32_t seed)
        {
            const std::uint32_t value = hash(
                seed ^
                (static_cast<std::uint32_t>(x)
                    * 0x9E3779B9u) ^
                (static_cast<std::uint32_t>(z)
                    * 0x85EBCA6Bu));

            return static_cast<float>(value >> 8)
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

            float tx = x - static_cast<float>(ix);
            float tz = z - static_cast<float>(iz);

            tx = tx * tx * (3.0f - 2.0f * tx);
            tz = tz * tz * (3.0f - 2.0f * tz);

            const float a = lattice(ix, iz, seed);
            const float b = lattice(ix + 1, iz, seed);
            const float c = lattice(ix, iz + 1, seed);
            const float d = lattice(ix + 1, iz + 1, seed);

            return std::lerp(
                std::lerp(a, b, tx),
                std::lerp(c, d, tx),
                tz);
        }

    public:
        static float patchDensity(
            float x,
            float z,
            std::uint32_t seed)
        {
            const float broad = noise(
                x * 0.043f,
                z * 0.043f,
                seed ^ 0xDA7A71A3u);

            const float local = noise(
                x * 0.185f,
                z * 0.185f,
                seed ^ 0x5B748AD1u);

            const float value =
                broad * 0.68f +
                local * 0.32f;

            const float t = std::clamp(
                (value - 0.27f) / 0.45f,
                0.0f,
                1.0f);

            return t * t * (3.0f - 2.0f * t);
        }

        static std::vector<ShoreInstance> generate(
            int chunkX,
            int chunkZ,
            std::uint32_t seed,
            float temperature,
            float humidity,
            const TerrainSurface& terrain)
        {
            std::vector<ShoreInstance> result;

            if (!terrain.valid() || temperature <= -5.0f)
                return result;

            constexpr int grid = 16;
            constexpr float cellSize =
                chunkSize / static_cast<float>(grid);

            constexpr float tau = 6.28318530718f;

            for (int z = 0; z < grid; ++z)
            {
                for (int x = 0; x < grid; ++x)
                {
                    const int gridX = chunkX * grid + x;
                    const int gridZ = chunkZ * grid + z;

                    std::uint32_t state = hash(
                        seed ^ 0xE171995Bu ^
                        (static_cast<std::uint32_t>(gridX)
                            * 0x9E3779B9u) ^
                        (static_cast<std::uint32_t>(gridZ)
                            * 0x85EBCA6Bu));

                    const float wx =
                        (static_cast<float>(gridX)
                         + 0.08f + random01(state) * 0.84f)
                        * cellSize;

                    const float wz =
                        (static_cast<float>(gridZ)
                         + 0.08f + random01(state) * 0.84f)
                        * cellSize;

                    if (!terrain.contains(wx, wz, 0.5f))
                        continue;

                    const float patch =
                        patchDensity(wx, wz, seed);

                    if (patch < 0.025f)
                        continue;

                    const auto habitat =
                        ShorelineEcology::sample(
                            terrain,
                            wx,
                            wz,
                            temperature,
                            humidity);

                    if (!habitat.valid ||
                        !habitat.nearWater)
                        continue;

                    const float reeds =
                        habitat.reedSuitability;

                    const float cattails =
                        habitat.cattailSuitability * 0.55f;

                    const float wetGrass =
                        habitat.wetGrassSuitability * 0.80f;

                    const float duneGrass =
                        habitat.duneGrassSuitability;

                    const float total =
                        reeds +
                        cattails +
                        wetGrass +
                        duneGrass;

                    if (total <= 0.0001f)
                        continue;

                    const float probability =
                        std::min(0.97f, total)
                        * patch;

                    if (random01(state) >= probability)
                        continue;

                    float choice =
                        random01(state) * total;

                    ShoreSpecies species;
                    float height;

                    if (choice < reeds)
                    {
                        species = ShoreSpecies::Reed;

                        height =
                            1.15f + random01(state) * 1.45f;
                    }
                    else if ((choice -= reeds) < cattails)
                    {
                        species = ShoreSpecies::Cattail;

                        height =
                            1.10f + random01(state) * 1.15f;
                    }
                    else if ((choice -= cattails) < wetGrass)
                    {
                        species = ShoreSpecies::WetGrass;

                        height =
                            0.35f + random01(state) * 0.65f;
                    }
                    else
                    {
                        species = ShoreSpecies::DuneGrass;

                        height =
                            0.25f + random01(state) * 0.55f;
                    }

                    const float rotation =
                        random01(state) * tau;

                    const float scale =
                        0.76f + random01(state) * 0.48f;

                    const float colorSeed =
                        random01(state);

                    const float phase =
                        random01(state) * tau;

                    const float lean =
                        0.035f + random01(state) * 0.19f;

                    const float thickness =
                        0.78f + random01(state) * 0.45f;

                    ShoreInstance plant;

                    plant.rootHeight = glm::vec4(
                        wx,
                        habitat.ground - 0.035f,
                        wz,
                        height);

                    plant.appearance = glm::vec4(
                        static_cast<float>(species),
                        rotation,
                        scale,
                        colorSeed);

                    plant.variation = glm::vec4(
                        phase,
                        lean,
                        thickness,
                        habitat.moisture);

                    result.push_back(plant);
                }
            }

            return result;
        }
    };

    static_assert(sizeof(ShoreInstance) == 48);
}
