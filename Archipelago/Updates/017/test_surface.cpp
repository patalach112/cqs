#include "TerrainSurface.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

struct TestVertex
{
    glm::vec3 position;
};

int main()
{
    Archipelago::TerrainSurface surface;

    assert(!surface.valid());

    std::vector<TestVertex> vertices =
    {
        {{-1.0f, 0.0f, -1.0f}},
        {{ 1.0f, 2.0f, -1.0f}},
        {{-1.0f, 4.0f,  1.0f}},
        {{ 1.0f, 8.0f,  1.0f}}
    };

    surface.rebuild(vertices, 1, 2.0f);

    auto close =
        [](float a, float b)
    {
        return std::abs(a - b) < 0.0001f;
    };

    assert(surface.valid());

    assert(close(surface.heightAt(-1.0f, -1.0f), 0.0f));

    assert(close(surface.heightAt(1.0f, -1.0f), 2.0f));

    assert(close(surface.heightAt(-1.0f, 1.0f), 4.0f));

    assert(close(surface.heightAt(1.0f, 1.0f), 8.0f));

    assert(close(surface.heightAt(0.0f, 0.0f), 3.0f));

    assert(close(surface.heightAt(-0.5f, -0.5f), 1.5f));

    assert(close(surface.heightAt(0.5f, 0.5f), 5.5f));

    assert(surface.contains(0.0f, 0.0f));

    assert(!surface.contains(5.0f, 0.0f));

    const auto revision = surface.generation();

    for (auto& v : vertices)
        v.position.y = 10.0f;

    surface.rebuild(vertices, 1, 2.0f);

    assert(surface.generation() == revision + 1);

    assert(close(surface.heightAt(0.5f, 0.5f), 10.0f));

    assert(close(surface.normalAt(0.0f, 0.0f).y, 1.0f));

    std::cout
        << "\n[TEST] Surface vertices: PASSED\n"
        << "[TEST] First triangle: PASSED\n"
        << "[TEST] Second triangle: PASSED\n"
        << "[TEST] Diagonal interpolation: PASSED\n"
        << "[TEST] Boundary detection: PASSED\n"
        << "[TEST] Surface regeneration: PASSED\n"
        << "[TEST] Surface normals: PASSED\n"
        << "[TEST] ALL SURFACE TESTS PASSED\n";

    return 0;
}
