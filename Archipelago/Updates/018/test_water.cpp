#include "WaterSurface-final.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

struct Vertex
{
    glm::vec3 position;
};

struct RiverMesh
{
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
};

int main()
{
    Archipelago::WaterSurface surface;

    RiverMesh rivers;

    std::vector<std::uint8_t> oceanMask(
        9,
        static_cast<std::uint8_t>(255)
    );

    surface.rebuild(oceanMask, rivers, 3, 1.0f);

    const auto ocean =
        surface.sample(0.0f, 0.0f, -15.0f);

    assert(ocean.present);
    assert(ocean.ocean);
    assert(std::abs(ocean.depth - 15.0f) < 0.001f);

    const auto land =
        surface.sample(0.0f, 0.0f, 5.0f);

    assert(!land.present);

    std::fill(
        oceanMask.begin(),
        oceanMask.end(),
        0
    );

    rivers.vertices =
    {
        {{-1.0f, 5.0f, -1.0f}},
        {{ 1.0f, 5.0f, -1.0f}},
        {{-1.0f, 5.0f,  1.0f}}
    };

    rivers.indices = {0, 1, 2};

    surface.rebuild(oceanMask, rivers, 3, 1.0f);

    const auto freshwater =
        surface.sample(-0.5f, -0.5f, 2.0f);

    assert(freshwater.present);
    assert(!freshwater.ocean);

    assert(
        std::abs(freshwater.level - 5.0f)
        < 0.001f
    );

    assert(
        std::abs(freshwater.depth - 3.0f)
        < 0.001f
    );

    const auto outside =
        surface.sample(0.8f, 0.8f, -8.0f);

    assert(!outside.present);

    rivers.vertices.clear();
    rivers.indices.clear();

    surface.rebuild(oceanMask, rivers, 3, 1.0f);

    const auto cleared =
        surface.sample(-0.5f, -0.5f, 2.0f);

    assert(!cleared.present);

    std::cout
        << "\n[TEST] Ocean detection: PASSED\n"
        << "[TEST] Land detection: PASSED\n"
        << "[TEST] Freshwater detection: PASSED\n"
        << "[TEST] Water depth: PASSED\n"
        << "[TEST] Isolated depression: PASSED\n"
        << "[TEST] Previous river cleanup: PASSED\n"
        << "[TEST] ALL WATER TESTS PASSED\n";

    return 0;
}
