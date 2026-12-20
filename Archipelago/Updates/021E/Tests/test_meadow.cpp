#include "Game/World/Vegetation/Meadow/MeadowGenerator.hpp"

#include <algorithm>
#include <array>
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
                    5.0f,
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

    const std::vector<BoulderShape> noRocks;

    constexpr std::uint32_t seed = 84729521u;

    std::array<std::size_t, 9> species{};

    std::size_t wet = 0;
    std::size_t dry = 0;
    std::size_t frozen = 0;

    for (int z = -3; z <= 3; ++z)
    {
        for (int x = -3; x <= 3; ++x)
        {
            const auto plants =
                MeadowGenerator::generate(
                    x, z, seed, 25.0f, 0.92f,
                    terrain, noRocks
                );

            const auto repeat =
                MeadowGenerator::generate(
                    x, z, seed, 25.0f, 0.92f,
                    terrain, noRocks
                );

            const auto desert =
                MeadowGenerator::generate(
                    x, z, seed, 32.0f, 0.10f,
                    terrain, noRocks
                );

            const auto ice =
                MeadowGenerator::generate(
                    x, z, seed, -12.0f, 0.90f,
                    terrain, noRocks
                );

            assert(plants.size() == repeat.size());

            wet += plants.size();
            dry += desert.size();
            frozen += ice.size();

            for (std::size_t i = 0;
                 i < plants.size();
                 ++i)
            {
                const auto& p = plants[i];

                assert(
                    p.rootHeight ==
                    repeat[i].rootHeight
                );

                assert(
                    p.appearance ==
                    repeat[i].appearance
                );

                assert(
                    p.variation ==
                    repeat[i].variation
                );

                assert(p.rootHeight.w > 0.0f);
                assert(p.rootHeight.w < 1.50f);

                assert(std::isfinite(p.rootHeight.x));
                assert(std::isfinite(p.rootHeight.y));
                assert(std::isfinite(p.rootHeight.z));

                const int type =
                    static_cast<int>(p.appearance.x);

                assert(type >= 0 && type < 9);

                ++species[type];
            }

            if (!plants.empty())
            {
                BoulderShape rock;

                rock.center = glm::vec2(
                    plants[0].rootHeight.x,
                    plants[0].rootHeight.z
                );

                rock.radiusX = 2.0f;
                rock.radiusZ = 1.5f;
                rock.broadRadius = 2.0f;

                const auto filtered =
                    MeadowGenerator::generate(
                        x, z, seed, 25.0f, 0.92f,
                        terrain,
                        std::vector<BoulderShape>{rock}
                    );

                for (const auto& p : filtered)
                {
                    assert(
                        !rock.contains(
                            glm::vec2(
                                p.rootHeight.x,
                                p.rootHeight.z
                            ),
                            p.appearance.x < 4.5f ? 0.085f : p.rootHeight.w * (p.appearance.x > 7.5f ? 0.47f : 0.18f)
                        )
                    );
                }
            }
        }
    }

    assert(wet > 0);
    assert(wet > dry);
    assert(frozen == 0);

    for (const auto count : species)
        assert(count > 0);

    std::cout << "\n[MEADOW GENERATOR TESTS]\n";

    std::cout << "Wet climate: " << wet << "\n";
    std::cout << "Dry climate: " << dry << "\n";
    std::cout << "Frozen climate: " << frozen << "\n";

    std::cout << "White flowers: " << species[0] << "\n";
    std::cout << "Yellow flowers: " << species[1] << "\n";
    std::cout << "Purple flowers: " << species[2] << "\n";
    std::cout << "Broadleaf plants: " << species[3] << "\n";
    std::cout << "Clover plants: " << species[4] << std::endl;
    std::cout << "Ferns: " << species[5] << std::endl;
    std::cout << "Wild herbs: " << species[6] << std::endl;
    std::cout << "Seed grasses: " << species[7] << std::endl;
    std::cout << "Low shrubs: " << species[8] << std::endl;

    for (auto& v : vertices)
        v.position.y = -3.0f;

    std::fill(mask.begin(), mask.end(), 255);

    terrain.rebuild(vertices, resolution, size);

    terrain.rebuildWater(
        mask, rivers, row, 4.0f
    );

    const auto underwater =
        MeadowGenerator::generate(
            0, 0, seed, 25.0f, 0.92f,
            terrain, noRocks
        );

    assert(underwater.empty());

    std::cout << "[PASS] Deterministic generation\n";
    std::cout << "[PASS] Climate distribution\n";
    std::cout << "[PASS] Nine plant variants\n";
    std::cout << "[PASS] Boulder exclusion\n";
    std::cout << "[PASS] Underwater exclusion\n";

    std::cout << "[MEADOW] ALL TESTS PASSED\n";

    return 0;
}
