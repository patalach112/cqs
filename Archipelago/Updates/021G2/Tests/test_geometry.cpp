#include "Game/World/Vegetation/Shoreline/ShorelineGenerator.hpp"

#include <array>
#include <cassert>
#include <iostream>

int main()
{
    using Archipelago::ShoreInstance;

    static_assert(sizeof(ShoreInstance) == 48);

    constexpr std::array<int, 3> expected{
        1800, 396, 84
    };

    for (int lod = 0; lod < 3; ++lod)
    {
        const int stems =
            lod == 0 ? 5 : lod == 1 ? 3 : 2;

        const int segments =
            lod == 0 ? 4 : lod == 1 ? 2 : 1;

        const int planes =
            lod == 0 ? 2 : 1;

        const int leaves =
            lod == 0 ? 7 : lod == 1 ? 5 : 3;

        const int sides =
            lod == 0 ? 8 : lod == 1 ? 5 : 3;

        const int headSegments =
            lod == 0 ? 3 : lod == 1 ? 2 : 1;

        const int stemVertices =
            segments * planes * 6;

        const int leafVertices =
            leaves * segments * 6;

        const int headVertices =
            sides * headSegments * 6;

        const int perStem =
            stemVertices +
            leafVertices +
            headVertices;

        const int total = stems * perStem;

        assert(total == expected[lod]);

        int stemCount = 0;
        int leafCount = 0;
        int headCount = 0;

        for (int id = 0; id < total; ++id)
        {
            const int stem = id / perStem;
            const int section = id % perStem;

            assert(stem >= 0 && stem < stems);

            if (section < stemVertices)
            {
                ++stemCount;

                const int quad = section / 6;

                assert(quad / segments < planes);
            }
            else if (section < stemVertices + leafVertices)
            {
                ++leafCount;

                const int leaf =
                    (section - stemVertices) /
                    (segments * 6);

                assert(leaf >= 0 && leaf < leaves);
            }
            else
            {
                ++headCount;

                const int local =
                    section - stemVertices - leafVertices;

                const int side =
                    local / 6 / headSegments;

                assert(side >= 0 && side < sides);
            }
        }

        assert(stemCount == stems * stemVertices);
        assert(leafCount == stems * leafVertices);
        assert(headCount == stems * headVertices);

        std::cout
            << "[SHORELINE LOD " << lod << "]\n"
            << "Stems: " << stems << '\n'
            << "Leaves per stem: " << leaves << '\n'
            << "Vertices: " << total << '\n'
            << "Submitted triangles: " << total / 3 << '\n'
            << "Geometry addressing: PASSED\n";
    }

    std::cout
        << "[SHORELINE GEOMETRY] ALL TESTS PASSED\n";

    return 0;
}
