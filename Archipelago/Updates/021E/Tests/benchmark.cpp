#include "Game/World/Vegetation/Meadow/MeadowGenerator.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace Archipelago;

struct TestVertex
{
    glm::vec3 position;
};

struct TestRivers
{
    std::vector<TestVertex> vertices;
    std::vector<std::uint32_t> indices;
};

int main()
{
    using Clock = std::chrono::steady_clock;

    constexpr int resolution = 128;
    constexpr int row = resolution + 1;

    constexpr float size = 512.0f;

    TerrainSurface terrain;
    TestRivers rivers;

    std::vector<TestVertex> vertices;
    std::vector<std::uint8_t> mask(row * row, 0);

    for (int z = 0; z < row; ++z)
    {
        for (int x = 0; x < row; ++x)
        {
            vertices.push_back({
                glm::vec3(
                    x * 4.0f - 256.0f,
                    5.0f,
                    z * 4.0f - 256.0f
                )
            });
        }
    }

    terrain.rebuild(vertices, resolution, size);

    terrain.rebuildWater(
        mask, rivers, row, 4.0f
    );

    const std::vector<BoulderShape> rocks;

    std::vector<double> samples;

    std::size_t plants = 0;

    for (int pass = 0; pass < 20; ++pass)
    {
        for (int z = -7; z <= 7; ++z)
        {
            for (int x = -7; x <= 7; ++x)
            {
                const auto start = Clock::now();

                const auto result =
                    MeadowGenerator::generate(
                        x,
                        z,
                        84729521u +
                            static_cast<std::uint32_t>(pass),
                        25.0f,
                        0.92f,
                        terrain,
                        rocks
                    );

                const double elapsed =
                    std::chrono::duration<double, std::milli>(
                        Clock::now() - start
                    ).count();

                plants += result.size();

                samples.push_back(elapsed);
            }
        }
    }

    std::sort(samples.begin(), samples.end());

    double total = 0.0;

    for (const double t : samples)
        total += t;

    const std::size_t p99 =
        (samples.size() - 1) * 99 / 100;

    std::cout
        << "\n[MEADOW CPU BENCHMARK]\n"
        << "OpenGL: DISABLED\n"
        << "Boulder lookup: DISABLED\n"
        << "Terrain: FLAT SYNTHETIC\n"
        << "Generated chunks: "
        << samples.size() << "\n"
        << "Generated plants: "
        << plants << "\n"
        << "Average CPU: "
        << total /
            static_cast<double>(samples.size())
        << " ms\n"
        << "Median CPU: "
        << samples[samples.size() / 2]
        << " ms\n"
        << "P99 CPU: "
        << samples[p99]
        << " ms\n"
        << "Maximum CPU: "
        << samples.back()
        << " ms\n";

    return plants > 0 ? 0 : 1;
}
