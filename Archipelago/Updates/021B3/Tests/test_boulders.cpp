#include "Game/World/Physics/BoulderCollision.hpp"
#include "Game/Player/SpawnFinder.hpp"

#include <cassert>
#include <cmath>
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
    std::cout << "\n=============================\n";
    std::cout << " BOULDER PHYSICS V1 TESTS\n";
    std::cout << "=============================\n";

    StoneInstance stone{};

    stone.positionRadius =
        glm::vec4(0.0f, 0.5f, 0.0f, 1.0f);

    stone.proportionsAngle =
        glm::vec4(1.2f, 0.9f, 0.7f, 0.0f);

    stone.appearance =
        glm::vec4(0.5f, 1.0f, 0.0f, 0.7f);

    stone.groundNormal =
        glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);

    const auto shape =
        BoulderShape::fromStone(stone);

    assert(shape.contains(glm::vec2(0.0f)));
    assert(shape.contains(glm::vec2(1.0f, 0.0f)));
    assert(!shape.contains(glm::vec2(0.0f, 1.0f)));

    std::cout << "[PASS] Elliptical shape\n";

    {
        glm::vec2 p(1.42f, 0.0f);
        glm::vec2 v(-7.2f, 0.0f);

        assert(shape.pushOutside(p, v, 0.30f));
        assert(p.x >= 1.499f);
        assert(std::abs(v.x) < 0.0001f);

        std::cout << "[PASS] Direct impact\n";
    }

    {
        glm::vec2 p(1.42f, 0.0f);
        glm::vec2 v(-4.0f, 3.0f);

        assert(shape.pushOutside(p, v, 0.30f));
        assert(std::abs(v.x) < 0.0001f);
        assert(std::abs(v.y - 3.0f) < 0.0001f);

        std::cout << "[PASS] Surface sliding\n";
    }

    {
        glm::vec2 p(0.0f);
        glm::vec2 v(0.0f);

        assert(shape.pushOutside(p, v, 0.30f));
        assert(std::isfinite(p.x));
        assert(std::isfinite(p.y));
        assert(!shape.contains(p, 0.30f));

        std::cout << "[PASS] Center recovery\n";
    }

    {
        StoneInstance rotated = stone;

        rotated.proportionsAngle.w =
            1.57079632679f;

        const auto other =
            BoulderShape::fromStone(rotated);

        assert(!other.contains(glm::vec2(1.0f, 0.0f)));
        assert(other.contains(glm::vec2(0.0f, 1.0f)));

        std::cout << "[PASS] Rotated boulder\n";
    }

    {
        glm::vec2 p(-4.0f, 0.0f);

        for (int tick = 0; tick < 240; ++tick)
        {
            glm::vec2 v(7.2f, 0.0f);

            p += v * (1.0f / 120.0f);

            shape.pushOutside(p, v, 0.30f);

            assert(p.x <= -1.499f);
        }

        std::cout << "[PASS] Sprint at 120 Hz\n";
    }

    constexpr int resolution = 64;
    constexpr int row = resolution + 1;
    constexpr float size = 256.0f;

    std::vector<TestVertex> vertices;

    for (int z = 0; z < row; ++z)
    {
        for (int x = 0; x < row; ++x)
        {
            vertices.push_back({
                glm::vec3(
                    x * 4.0f - 128.0f,
                    4.0f,
                    z * 4.0f - 128.0f
                )
            });
        }
    }

    TerrainSurface terrain;
    TestRivers rivers;

    std::vector<std::uint8_t> mask(row * row, 0);

    terrain.rebuild(vertices, resolution, size);
    terrain.rebuildWater(mask, rivers, row, 4.0f);

    constexpr std::uint32_t seed = 84729521u;

    BoulderCollision physics;

    physics.prepare(
        terrain,
        seed,
        glm::vec3(-0.1f, 4.0f, -0.1f)
    );

    assert(physics.chunkCount() == 9);
    assert(physics.seed() == seed);

    std::cout << "[PASS] Negative coordinates\n";

    physics.prepare(
        terrain,
        seed,
        glm::vec3(0.1f, 4.0f, 0.1f)
    );

    assert(physics.chunkCount() == 9);

    std::size_t expectedCount = 0;

    for (int z = -1; z <= 1; ++z)
    {
        for (int x = -1; x <= 1; ++x)
        {
            const auto objects =
                StoneGenerator::generate(
                    x, z, seed, terrain
                );

            for (const auto& object : objects)
            {
                if (object.id.kind ==
                    EnvironmentKind::Boulder)
                {
                    ++expectedCount;
                }
            }
        }
    }

    assert(physics.boulderCount() == expectedCount);

    std::cout << "[PASS] Generator consistency\n";
    std::cout << "[PASS] Chunk boundary refresh\n";

    bool foundBoulder = false;

    for (int z = -3; z <= 3 && !foundBoulder; ++z)
    {
        for (int x = -3; x <= 3 && !foundBoulder; ++x)
        {
            const auto objects =
                StoneGenerator::generate(
                    x, z, seed, terrain
                );

            for (const auto& object : objects)
            {
                if (object.id.kind !=
                    EnvironmentKind::Boulder)
                {
                    continue;
                }

                const auto& p =
                    object.instance.positionRadius;

                const auto boulder =
                    BoulderShape::fromStone(
                        object.instance
                    );

                const glm::vec3 feet(
                    p.x, 4.0f, p.z
                );

                physics.prepare(terrain, seed, feet);

                assert(!physics.canSpawn(feet));

                const glm::vec3 above(
                    p.x,
                    boulder.top + 0.20f,
                    p.z
                );

                const float support =
                    physics.supportHeight(
                        above,
                        above,
                        4.0f
                    );

                assert(support >= boulder.top - 0.001f);

                const float below =
                    physics.supportHeight(
                        feet,
                        feet,
                        4.0f
                    );

                assert(std::abs(below - 4.0f) < 0.001f);

                foundBoulder = true;
                break;
            }
        }
    }

    assert(foundBoulder);

    std::cout << "[PASS] Unsafe spawn rejected\n";
    std::cout << "[PASS] Boulder landing support\n";
    std::cout << "[PASS] No automatic wall climbing\n";

    const auto spawn =
        SpawnFinder::find(terrain, seed);

    assert(spawn.found);

    physics.prepare(terrain, seed, spawn.position);

    assert(physics.canSpawn(spawn.position));

    std::cout << "[PASS] SpawnFinder integration\n";

    physics.prepare(
        terrain,
        seed + 1u,
        spawn.position
    );

    assert(physics.seed() == seed + 1u);

    std::cout << "[PASS] Seed change\n";

    const auto oldRevision = terrain.generation();

    for (auto& vertex : vertices)
        vertex.position.y = -12.0f;

    terrain.rebuild(vertices, resolution, size);

    std::fill(mask.begin(), mask.end(), 255);

    terrain.rebuildWater(
        mask, rivers, row, 4.0f
    );

    physics.prepare(
        terrain,
        seed + 1u,
        spawn.position
    );

    assert(terrain.generation() != oldRevision);

    assert(
        physics.generation() ==
        terrain.generation()
    );

    assert(physics.boulderCount() == 0);

    std::cout << "[PASS] World regeneration cleanup\n";

    physics.clear();

    assert(physics.chunkCount() == 0);
    assert(physics.boulderCount() == 0);

    std::cout << "[PASS] Cache cleanup\n";

    std::cout << "\n[BOULDER PHYSICS] ALL TESTS PASSED\n";

    return 0;
}
