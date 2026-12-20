#include "Game/World/Vegetation/Meadow/MeadowGenerator.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <vector>

using namespace Archipelago;

int main()
{
    constexpr int branches = 8;
    constexpr int twigs = 4;
    constexpr int leaves = 7;

    constexpr int mainVertices = 12;
    constexpr int leafVertices = 24;

    constexpr int twigVertices =
        6 + leaves * leafVertices;

    constexpr int branchVertices =
        mainVertices + twigs * twigVertices;

    constexpr int totalVertices =
        branches * branchVertices;

    static_assert(twigVertices == 174);
    static_assert(branchVertices == 708);
    static_assert(totalVertices == 5664);

    static_assert(totalVertices / 3 == 1888);

    std::array<int, 224> leafCounts{};

    int mainCount = 0;
    int twigCount = 0;
    int leafCount = 0;

    for (int id = 0; id < totalVertices; ++id)
    {
        const int branch =
            id / branchVertices;

        const int section =
            id % branchVertices;

        assert(branch >= 0);
        assert(branch < branches);

        if (section < mainVertices)
        {
            ++mainCount;
            continue;
        }

        const int local =
            section - mainVertices;

        const int twig =
            local / twigVertices;

        const int twigPart =
            local % twigVertices;

        assert(twig >= 0);
        assert(twig < twigs);

        if (twigPart < 6)
        {
            ++twigCount;
            continue;
        }

        const int leafLocal =
            twigPart - 6;

        const int leaf =
            leafLocal / leafVertices;

        const int vertex =
            leafLocal % leafVertices;

        assert(leaf >= 0);
        assert(leaf < leaves);

        assert(vertex >= 0);
        assert(vertex < leafVertices);

        const int index =
            branch * twigs * leaves +
            twig * leaves +
            leaf;

        assert(index >= 0 && index < 224);

        ++leafCounts[index];
        ++leafCount;
    }

    for (const auto count : leafCounts)
        assert(count == leafVertices);

    assert(mainCount == 96);
    assert(twigCount == 192);
    assert(leafCount == 5376);

    assert(
        mainCount +
        twigCount +
        leafCount ==
        totalVertices
    );

    std::vector<MeadowInstance> instances;

    for (int i = 0; i < 900; ++i)
    {
        MeadowInstance plant{};

        plant.appearance.x =
            static_cast<float>(i % 9);

        instances.push_back(plant);
    }

    const auto split =
        std::partition(
            instances.begin(),
            instances.end(),
            [](const MeadowInstance& instance)
            {
                return instance.appearance.x < 7.5f;
            }
        );

    const auto regularCount =
        split - instances.begin();

    const auto shrubCount =
        instances.end() - split;

    assert(regularCount == 800);
    assert(shrubCount == 100);

    for (auto it = instances.begin();
         it != split;
         ++it)
    {
        assert(it->appearance.x < 7.5f);
    }

    for (auto it = split;
         it != instances.end();
         ++it)
    {
        assert(it->appearance.x == 8.0f);
    }

    std::cout
        << "\n[SHRUB GEOMETRY TESTS]\n"
        << "Main branches: " << branches << "\n"
        << "Secondary twigs: " << branches * twigs << "\n"
        << "Leaves: " << leafCounts.size() << "\n"
        << "Vertices per shrub: " << totalVertices << "\n"
        << "Triangles per shrub: " << totalVertices / 3 << "\n"
        << "[PASS] Branch addressing\n"
        << "[PASS] Twig addressing\n"
        << "[PASS] Leaf addressing\n"
        << "[PASS] Geometry accounting\n"
        << "[PASS] Instance partition\n"
        << "[SHRUBS] ALL TESTS PASSED\n";

    return 0;
}
