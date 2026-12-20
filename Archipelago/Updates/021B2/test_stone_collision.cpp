#include "Game/World/Environment/Geology/StoneCollision.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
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

    constexpr int resolution = 64;
    constexpr int row = resolution + 1;

    std::vector<TestVertex> vertices(row * row);
    for (int z = 0; z < row; ++z)
    {
        for (int x = 0; x < row; ++x)
        {
            vertices[z * row + x].position = glm::vec3(
                static_cast<float>(x) * 4.0f - 128.0f,
                4.0f,
                static_cast<float>(z) * 4.0f - 128.0f
            );
        }
    }

    TerrainSurface terrain;
    terrain.rebuild(vertices, resolution, 256.0f);

    TestRiver emptyRiver;
    std::vector<std::uint8_t> mask(row * row, 0);
    terrain.rebuildWater(mask, emptyRiver, row, 4.0f);

    // 1. Small stones must not block player; boulders must generate colliders.
    std::size_t smallSkipped = 0;
    std::size_t solidFound = 0;

    StoneObject sampleBoulder{};
    bool hasBoulder = false;

    for (int z = -2; z <= 2; ++z)
    {
        for (int x = -2; x <= 2; ++x)
        {
            const auto objs = StoneGenerator::generate(x, z, 84729521u, terrain);
            for (const auto& o : objs)
            {
                const float diameter = o.instance.positionRadius.w * 2.0f;
                if (diameter < StoneCollision::minSolidDiameter)
                {
                    ++smallSkipped;
                }
                else
                {
                    ++solidFound;
                    if (!hasBoulder && diameter >= 1.2f)
                    {
                        sampleBoulder = o;
                        hasBoulder = true;
                    }
                }
            }
        }
    }

    assert(smallSkipped > 0);
    assert(solidFound > 0);
    assert(hasBoulder);

    // 2. Test collision against real generated boulder via StoneCollision cache.
    StoneCollision collision;
    const glm::vec3 bPos = glm::vec3(sampleBoulder.instance.positionRadius);
    const float bRad = sampleBoulder.instance.positionRadius.w;

    assert(collision.isBlocked(terrain, 84729521u, bPos.x, bPos.z, 4.0f));
    assert(!collision.isBlocked(terrain, 84729521u, bPos.x + 12.0f, bPos.z, 4.0f));

    // Player walking diagonally toward boulder must be pushed outside and slide.
    const glm::vec3 startFeet(bPos.x + bRad * 0.4f, 4.0f, bPos.z);
    const glm::vec3 prevFeet(bPos.x + bRad + 0.5f, 4.0f, bPos.z);
    const auto pushed = collision.resolvePlayer(
        terrain, 84729521u, prevFeet, startFeet, glm::vec3(-5.0f, 0.0f, 3.0f)
    );

    assert(pushed.hitSide);
    assert(pushed.feet.x > startFeet.x);
    assert(std::abs(pushed.velocity.z - 3.0f) < 0.001f); // tangent slide preserved!
    assert(pushed.velocity.x >= -0.001f); // inward velocity removed!

    // 3. Standing / landing on top of the boulder.
    const StoneCollision::Collider col = StoneCollision::makeCollider(sampleBoulder);
    const glm::vec3 airPrev(bPos.x, col.topY + 0.35f, bPos.z);
    const glm::vec3 airCurr(bPos.x, col.topY - 0.08f, bPos.z);
    const auto landed = collision.resolvePlayer(
        terrain, 84729521u, airPrev, airCurr, glm::vec3(0.0f, -4.0f, 0.0f)
    );

    assert(landed.groundedOnStone);
    assert(std::abs(landed.feet.y - col.topY) < 0.05f);
    assert(landed.velocity.y == 0.0f);

    // 4. Reset check after terrain rebuild.
    for (auto& v : vertices)
    {
        v.position.y = -12.0f;
    }
    terrain.rebuild(vertices, resolution, 256.0f);
    std::fill(mask.begin(), mask.end(), 255);
    terrain.rebuildWater(mask, emptyRiver, row, 4.0f);

    assert(!collision.isBlocked(terrain, 84729521u, bPos.x, bPos.z, 4.0f));

    std::cout
        << "\n[STONE COLLISION TEST]\n"
        << "Small stones ignored: " << smallSkipped << '\n'
        << "Solid rocks/boulders found: " << solidFound << '\n'
        << "Side blocking & sliding: PASSED\n"
        << "Landing on boulder top: PASSED\n"
        << "Spawn blocking query: PASSED\n"
        << "World regeneration reset: PASSED\n"
        << std::endl;

    return 0;
}
