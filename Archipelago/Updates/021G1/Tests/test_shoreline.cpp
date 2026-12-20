#include "Game/World/Vegetation/Shoreline/ShorelineGenerator.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace Archipelago;

struct Vertex
{
    glm::vec3 position;
};

struct River
{
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
};

int main()
{
    constexpr int resolution = 128;
    constexpr int row = resolution + 1;

    constexpr float size = 128.0f;
    constexpr float step = size / resolution;

    constexpr std::uint32_t seed = 84729521u;

    std::vector<Vertex> vertices;
    std::vector<std::uint8_t> mask;

    vertices.reserve(row * row);
    mask.resize(row * row, 0);

    TerrainSurface terrain;

    River river;

    river.vertices = {
        {glm::vec3(-5.0f, 5.0f, -63.0f)},
        {glm::vec3( 5.0f, 5.0f, -63.0f)},
        {glm::vec3(-5.0f, 5.0f,  63.0f)},
        {glm::vec3( 5.0f, 5.0f,  63.0f)}
    };

    river.indices = {
        0, 2, 1,
        1, 2, 3
    };

    for (int z = 0; z < row; ++z)
    {
        for (int x = 0; x < row; ++x)
        {
            const float wx = x * step - size * 0.5f;
            const float wz = z * step - size * 0.5f;

            const float height =
                4.0f + std::abs(wx) * 0.20f;

            vertices.push_back({
                glm::vec3(wx, height, wz)
            });
        }
    }

    terrain.rebuild(vertices, resolution, size);
    terrain.rebuildWater(mask, river, row, step);

    const auto shallow =
        ShorelineEcology::sample(
            terrain, 4.0f, 0.0f, 24.0f, 0.85f);

    assert(shallow.valid);
    assert(shallow.nearWater);
    assert(shallow.submerged);
    assert(!shallow.marine);

    assert(std::abs(shallow.waterLevel - 5.0f) < 0.01f);
    assert(std::abs(shallow.waterDepth - 0.2f) < 0.02f);

    assert(shallow.habitat ==
           ShoreHabitat::FreshwaterShallows);

    assert(shallow.reedSuitability > 0.0f);
    assert(shallow.cattailSuitability > 0.0f);

    const auto deep =
        ShorelineEcology::sample(
            terrain, 0.0f, 0.0f, 24.0f, 0.85f);

    assert(deep.habitat == ShoreHabitat::DeepWater);
    assert(deep.reedSuitability == 0.0f);

    const auto bank =
        ShorelineEcology::sample(
            terrain, 5.5f, 0.0f, 24.0f, 0.85f);

    assert(bank.nearWater);
    assert(!bank.submerged);
    assert(!bank.marine);

    assert(bank.habitat ==
           ShoreHabitat::FreshwaterBank);

    assert(bank.wetGrassSuitability > 0.0f);

    const auto inland =
        ShorelineEcology::sample(
            terrain, 35.0f, 0.0f, 24.0f, 0.85f);

    assert(inland.valid);
    assert(!inland.nearWater);
    assert(inland.habitat == ShoreHabitat::Inland);
    assert(inland.reedSuitability == 0.0f);

    const auto frozen =
        ShorelineEcology::sample(
            terrain, 4.0f, 0.0f, -15.0f, 0.85f);

    assert(frozen.reedSuitability == 0.0f);
    assert(frozen.cattailSuitability == 0.0f);

    std::array<std::size_t, 4> species{};
    std::size_t freshwaterPlants = 0;

    for (int z = -3; z <= 2; ++z)
    {
        for (int x = -2; x <= 1; ++x)
        {
            const auto first =
                ShorelineGenerator::generate(
                    x, z, seed, 24.0f, 0.85f, terrain);

            const auto second =
                ShorelineGenerator::generate(
                    x, z, seed, 24.0f, 0.85f, terrain);

            assert(first.size() == second.size());

            for (std::size_t i = 0; i < first.size(); ++i)
            {
                assert(first[i].rootHeight ==
                       second[i].rootHeight);

                assert(first[i].appearance ==
                       second[i].appearance);

                assert(first[i].variation ==
                       second[i].variation);

                const int type =
                    static_cast<int>(first[i].appearance.x);

                assert(type >= 0 && type <= 2);

                ++species[type];
                ++freshwaterPlants;
            }
        }
    }

    assert(freshwaterPlants > 0);
    assert(species[0] > 0);
    assert(species[1] > 0);
    assert(species[2] > 0);

    const auto coldPlants =
        ShorelineGenerator::generate(
            0, 0, seed, -15.0f, 0.85f, terrain);

    assert(coldPlants.empty());

    std::cout
        << "[SHORELINE FRESHWATER TEST]\n"
        << "Local river elevation: "
        << shallow.waterLevel << " m\n"
        << "Shallow depth: "
        << shallow.waterDepth << " m\n"
        << "Freshwater plants: "
        << freshwaterPlants << '\n'
        << "Reed clusters: " << species[0] << '\n'
        << "Cattail clusters: " << species[1] << '\n'
        << "Wet grass clusters: " << species[2] << '\n'
        << "Frozen plants: " << coldPlants.size() << '\n'
        << "Deterministic generation: PASSED\n";

    River emptyRiver;

    for (int z = 0; z < row; ++z)
    {
        for (int x = 0; x < row; ++x)
        {
            const std::size_t index =
                static_cast<std::size_t>(z * row + x);

            const float wx = vertices[index].position.x;

            vertices[index].position.y = wx * 0.22f;

            mask[index] = wx <= 0.0f ? 255 : 0;
        }
    }

    terrain.rebuild(vertices, resolution, size);

    terrain.rebuildWater(
        mask, emptyRiver, row, step);

    const auto sea =
        ShorelineEcology::sample(
            terrain, -1.0f, 0.0f, 24.0f, 0.55f);

    assert(sea.nearWater);
    assert(sea.marine);
    assert(sea.submerged);
    assert(sea.reedSuitability == 0.0f);

    const auto dune =
        ShorelineEcology::sample(
            terrain, 6.0f, 0.0f, 24.0f, 0.55f);

    assert(dune.nearWater);
    assert(dune.marine);
    assert(!dune.submerged);

    assert(dune.habitat == ShoreHabitat::CoastalDunes);

    assert(dune.duneGrassSuitability > 0.0f);
    assert(dune.reedSuitability == 0.0f);

    std::size_t dunePlants = 0;

    for (int z = -3; z <= 2; ++z)
    {
        const auto plants =
            ShorelineGenerator::generate(
                0, z, seed, 24.0f, 0.55f, terrain);

        for (const auto& plant : plants)
        {
            assert(static_cast<int>(plant.appearance.x) == 3);
            ++dunePlants;
        }
    }

    assert(dunePlants > 0);

    std::cout
        << "[SHORELINE MARINE TEST]\n"
        << "Ocean detection: PASSED\n"
        << "Dune grass clusters: " << dunePlants << '\n'
        << "Freshwater species exclusion: PASSED\n";

    constexpr int iterations = 20;

    std::vector<double> costs;

    std::size_t generatedPlants = 0;

    using Clock = std::chrono::steady_clock;

    for (int pass = 0; pass < iterations; ++pass)
    {
        for (int z = -3; z <= 2; ++z)
        {
            for (int x = -3; x <= 2; ++x)
            {
                const auto start = Clock::now();

                const auto plants =
                    ShorelineGenerator::generate(
                        x,
                        z,
                        seed + static_cast<std::uint32_t>(pass),
                        24.0f,
                        0.55f,
                        terrain);

                const auto end = Clock::now();

                costs.push_back(
                    std::chrono::duration<double, std::milli>(
                        end - start).count());

                generatedPlants += plants.size();
            }
        }
    }

    std::sort(costs.begin(), costs.end());

    double total = 0.0;

    for (const auto cost : costs)
        total += cost;

    std::cout
        << "[SHORELINE GENERATOR BENCHMARK]\n"
        << "Synthetic coastal terrain: YES\n"
        << "Chunks: " << costs.size() << '\n'
        << "Generated clusters: " << generatedPlants << '\n'
        << "Average CPU: "
        << total / costs.size() << " ms\n"
        << "Median CPU: "
        << costs[costs.size() / 2] << " ms\n"
        << "P99 CPU: "
        << costs[costs.size() * 99 / 100] << " ms\n"
        << "Maximum CPU: "
        << costs.back() << " ms\n"
        << "[SHORELINE ECOLOGY] ALL TESTS PASSED\n";

    return 0;
}
