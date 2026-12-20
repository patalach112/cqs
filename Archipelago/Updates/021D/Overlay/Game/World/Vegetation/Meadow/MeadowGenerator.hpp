#pragma once

#include "Game/World/Physics/TerrainSurface.hpp"
#include "Game/World/Physics/BoulderShape.hpp"
#include "Game/World/Environment/EnvironmentObject.hpp"
#include "Game/World/Environment/Geology/StoneGenerator.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace Archipelago
{
    struct MeadowInstance
    {
        glm::vec4 rootHeight;
        glm::vec4 appearance;
        glm::vec4 variation;
    };

    class MeadowGenerator
    {
    public:
        static constexpr float chunkSize = 24.0f;

        static std::vector<MeadowInstance> generate(
            int chunkX,
            int chunkZ,
            std::uint32_t seed,
            float temperature,
            float humidity,
            const TerrainSurface& terrain,
            const std::vector<BoulderShape>& rocks)
        {
            using Random = EnvironmentRandom;

            std::vector<MeadowInstance> plants;

            if (!terrain.valid())
                return plants;

            const float warm =
                smooth(-5.0f, 9.0f, temperature);

            const float moisture =
                smooth(0.12f, 0.78f, humidity);

            const float climateDensity =
                warm * (0.12f + moisture * 0.88f);

            if (climateDensity < 0.025f)
                return plants;

            plants.reserve(72);

            const float originX =
                static_cast<float>(chunkX) * chunkSize;

            const float originZ =
                static_cast<float>(chunkZ) * chunkSize;

            const std::uint32_t baseSeed =
                Random::chunkSeed(
                    seed,
                    chunkX,
                    chunkZ,
                    0xBF84CA17u
                );

            constexpr int patchAttempts = 10;

            for (int patch = 0;
                 patch < patchAttempts;
                 ++patch)
            {
                std::uint32_t state =
                    Random::hash(
                        baseSeed ^
                        (static_cast<std::uint32_t>(patch + 1)
                            * 0x9E3779B9u)
                    );

                const float centerX =
                    originX +
                    Random::range(state, 0.0f, chunkSize);

                const float centerZ =
                    originZ +
                    Random::range(state, 0.0f, chunkSize);

                if (!terrain.contains(centerX, centerZ, 5.0f))
                    continue;

                const float regional =
                    region(
                        centerX * 0.014f,
                        centerZ * 0.014f,
                        seed
                    );

                const float patchProbability =
                    climateDensity *
                    (0.22f + regional * 0.88f);

                if (Random::next(state) >
                    patchProbability)
                {
                    continue;
                }

                const float centralGround =
                    terrain.heightAt(centerX, centerZ);

                if (centralGround < 1.35f)
                    continue;

                const float localTemperature =
                    temperature - centralGround * 0.0065f;

                if (localTemperature < -4.0f)
                    continue;

                const float speciesRoll =
                    Random::next(state);

                int species = 0;

                if (speciesRoll < 0.27f)
                    species = 0;
                else if (speciesRoll < 0.50f)
                    species = 1;
                else if (speciesRoll < 0.63f)
                    species = 2;
                else if (speciesRoll < 0.81f)
                    species = 3;
                else
                    species = 4;

                if (species == 4 &&
                    (humidity < 0.40f ||
                     localTemperature > 31.0f))
                {
                    species = 3;
                }

                if (humidity < 0.32f && species == 2)
                    species = 1;

                const float spread =
                    Random::range(state, 0.65f, 3.65f);

                const float patchScale =
                    Random::range(state, 0.78f, 1.22f);

                const int members =
                    5 + static_cast<int>(
                        Random::next(state) * 15.0f
                    );

                for (int member = 0;
                     member < members;
                     ++member)
                {
                    const float angle =
                        Random::range(
                            state,
                            0.0f,
                            6.283185307f
                        );

                    const float distance =
                        std::sqrt(Random::next(state))
                        * spread;

                    const float x =
                        centerX + std::cos(angle) * distance;

                    const float z =
                        centerZ + std::sin(angle) * distance;

                    if (!terrain.contains(x, z, 0.5f))
                        continue;

                    const float ground =
                        terrain.heightAt(x, z);

                    if (ground < 1.25f)
                        continue;

                    if (terrain.waterAt(x, z).present)
                        continue;

                    const glm::vec3 normal =
                        terrain.normalAt(x, z);

                    if (normal.y < 0.80f)
                        continue;

                    const float soil =
                        smooth(1.25f, 3.40f, ground)
                        * smooth(0.80f, 0.96f, normal.y);

                    if (Random::next(state) > soil)
                        continue;

                    const glm::vec2 flat(x, z);

                    bool blocked = false;

                    for (const auto& rock : rocks)
                    {
                        if (rock.contains(flat, 0.085f))
                        {
                            blocked = true;
                            break;
                        }
                    }

                    if (blocked)
                        continue;

                    int plantSpecies = species;

                    if (Random::next(state) < 0.075f)
                    {
                        plantSpecies =
                            static_cast<int>(
                                Random::next(state) * 4.0f
                            );
                    }

                    const float randomHeight =
                        Random::range(state, 0.76f, 1.24f);

                    float height = 0.35f;

                    if (plantSpecies == 0)
                        height = 0.37f;
                    else if (plantSpecies == 1)
                        height = 0.285f;
                    else if (plantSpecies == 2)
                        height = 0.46f;
                    else
                        height = 0.215f;

                    if (plantSpecies == 4)
                        height = 0.155f;

                    height *= patchScale * randomHeight;

                    height *=
                        0.80f + moisture * 0.20f;

                    const float rotation =
                        Random::range(
                            state,
                            0.0f,
                            6.283185307f
                        );

                    const float flowerScale =
                        Random::range(state, 0.78f, 1.24f);

                    const float color =
                        Random::next(state);

                    const float windPhase =
                        Random::range(
                            state,
                            0.0f,
                            6.283185307f
                        );

                    const float lean =
                        Random::range(state, 0.04f, 0.29f);

                    const float leafSize =
                        Random::range(state, 0.80f, 1.30f);

                    const float tint =
                        Random::next(state);

                    MeadowInstance plant;

                    plant.rootHeight =
                        glm::vec4(
                            x,
                            ground - 0.015f,
                            z,
                            height
                        );

                    plant.appearance =
                        glm::vec4(
                            static_cast<float>(plantSpecies),
                            rotation,
                            flowerScale,
                            color
                        );

                    plant.variation =
                        glm::vec4(
                            windPhase,
                            lean,
                            leafSize,
                            tint
                        );

                    plants.push_back(plant);
                }
            }

            return plants;
        }

    private:
        static float smooth(float a, float b, float x)
        {
            const float t =
                std::clamp(
                    (x - a) / (b - a),
                    0.0f,
                    1.0f
                );

            return t * t * (3.0f - 2.0f * t);
        }

        static float region(
            float x,
            float z,
            std::uint32_t seed)
        {
            const int ix =
                static_cast<int>(std::floor(x));

            const int iz =
                static_cast<int>(std::floor(z));

            const float u =
                smooth(
                    0.0f,
                    1.0f,
                    x - static_cast<float>(ix)
                );

            const float v =
                smooth(
                    0.0f,
                    1.0f,
                    z - static_cast<float>(iz)
                );

            auto sample = [seed](int sx, int sz)
            {
                const auto h =
                    EnvironmentRandom::chunkSeed(
                        seed,
                        sx,
                        sz,
                        0x7184A93Bu
                    );

                return static_cast<float>(h >> 8)
                    / 16777216.0f;
            };

            const float a = sample(ix, iz);
            const float b = sample(ix + 1, iz);
            const float c = sample(ix, iz + 1);
            const float d = sample(ix + 1, iz + 1);

            const float ab = a + (b - a) * u;
            const float cd = c + (d - c) * u;

            return ab + (cd - ab) * v;
        }
    };
}
