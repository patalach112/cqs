#include "Game/World/Environment/Geology/StoneRenderer.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <set>
#include <tuple>
#include <type_traits>
#include <vector>

struct TestVertex
{
    glm::vec3 position;
};

struct TestRiver
{
    std::vector<TestVertex> vertices;
    std::vector<std::uint32_t> indices;
};

int main()
{
    using namespace Archipelago;

    static_assert(
        std::is_standard_layout_v<StoneInstance>
    );

    static_assert(
        sizeof(StoneInstance) ==
        sizeof(glm::vec4) * 4
    );

    for (int lod = 1; lod <= 3; ++lod)
    {
        const auto vertices =
            StoneMesh::generate(lod);

        const std::size_t expected =
            8u << (lod * 2);

        assert(vertices.size() == expected * 3);

        for (std::size_t i = 0;
             i < vertices.size();
             i += 3)
        {
            const auto& a = vertices[i];
            const auto& b = vertices[i + 1];
            const auto& c = vertices[i + 2];

            const glm::vec3 normal =
                glm::cross(b - a, c - a);

            assert(glm::dot(normal, a + b + c) > 0.0f);

            assert(
                std::abs(glm::length(a) - 1.0f)
                < 0.0001f
            );
        }

        std::cout
            << "[STONE MESH] Subdivisions: "
            << lod
            << " | Triangles: "
            << expected
            << " | PASSED\n";
    }

    constexpr int resolution = 64;
    constexpr int row = resolution + 1;

    std::vector<TestVertex> vertices(row * row);

    for (auto& vertex : vertices)
    {
        vertex.position = glm::vec3(
            0.0f, 4.0f, 0.0f
        );
    }

    TerrainSurface terrain;

    terrain.rebuild(
        vertices,
        resolution,
        256.0f
    );

    TestRiver emptyRiver;

    std::vector<std::uint8_t> mask(
        row * row,
        0
    );

    terrain.rebuildWater(
        mask,
        emptyRiver,
        row,
        4.0f
    );

    std::size_t total = 0;

    std::set<
        std::tuple<int, int, std::uint32_t>
    > identifiers;

    for (int z = -3; z <= 3; ++z)
    {
        for (int x = -3; x <= 3; ++x)
        {
            const auto a = StoneGenerator::generate(
                x, z, 84729521u, terrain
            );

            const auto b = StoneGenerator::generate(
                x, z, 84729521u, terrain
            );

            assert(a.size() == b.size());

            for (std::size_t i = 0; i < a.size(); ++i)
            {
                assert(a[i].id == b[i].id);

                assert(
                    a[i].instance.positionRadius ==
                    b[i].instance.positionRadius
                );

                assert(
                    a[i].instance.appearance ==
                    b[i].instance.appearance
                );

                assert(
                    a[i].instance.proportionsAngle ==
                    b[i].instance.proportionsAngle
                );

                const auto& p =
                    a[i].instance.positionRadius;

                assert(std::isfinite(p.x));
                assert(std::isfinite(p.y));
                assert(std::isfinite(p.z));

                assert(p.w > 0.0f);
                assert(p.y > 4.0f);

                assert(
                    !terrain.waterAt(p.x, p.z).present
                );

                const bool unique =
                    identifiers.emplace(
                        x,
                        z,
                        a[i].id.localIndex
                    ).second;

                assert(unique);

                ++total;
            }
        }
    }

    assert(total > 0);

    TestRiver freshwater;

    freshwater.vertices = {
        {glm::vec3(-110.0f, 6.0f, -110.0f)},
        {glm::vec3(110.0f, 6.0f, -110.0f)},
        {glm::vec3(-110.0f, 6.0f, 110.0f)},
        {glm::vec3(110.0f, 6.0f, 110.0f)}
    };

    freshwater.indices = {
        0, 2, 1,
        1, 2, 3
    };

    terrain.rebuildWater(
        mask,
        freshwater,
        row,
        4.0f
    );

    assert(terrain.waterAt(0.0f, 0.0f).present);

    const auto riverStones =
        StoneGenerator::generate(
            0, 0, 84729521u, terrain
        );

    assert(riverStones.empty());

    for (auto& vertex : vertices)
    {
        vertex.position.y = -12.0f;
    }

    terrain.rebuild(
        vertices,
        resolution,
        256.0f
    );

    std::fill(mask.begin(), mask.end(), 255);

    terrain.rebuildWater(
        mask,
        emptyRiver,
        row,
        4.0f
    );

    const auto oceanStones =
        StoneGenerator::generate(
            0, 0, 84729521u, terrain
        );

    assert(oceanStones.empty());

    std::cout
        << "\n[GEOLOGICAL ENVIRONMENT TEST]\n"
        << "Generated objects: "
        << total << '\n'
        << "Unique identifiers: "
        << identifiers.size() << '\n'
        << "Instance size: "
        << sizeof(StoneInstance)
        << " bytes\n"
        << "Geometry validation: PASSED\n"
        << "Deterministic generation: PASSED\n"
        << "Object identifiers: PASSED\n"
        << "Freshwater exclusion: PASSED\n"
        << "Ocean exclusion: PASSED\n"
        << std::endl;

    return 0;
}
