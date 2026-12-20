#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

int main()
{
    constexpr std::array<int, 3> vertices{
        1800, 396, 84
    };

    constexpr std::array<int, 3> expected{
        30, 22, 14
    };

    constexpr std::array<int, 3> segments{
        5, 3, 1
    };

    constexpr std::array<int, 6> corners{
        0, 1, 2, 2, 1, 3
    };

    for (int lod = 0; lod < 3; ++lod)
    {
        const int strips = lod == 0 ? 2 : 1;

        const int perBlade =
            segments[lod] * strips * 6;

        assert(vertices[lod] % perBlade == 0);

        const int bladeCount =
            vertices[lod] / perBlade;

        assert(bladeCount == expected[lod]);

        std::vector<int> counts(bladeCount, 0);

        int roots = 0;
        int tips = 0;
        int centers = 0;

        for (int id = 0; id < vertices[lod]; ++id)
        {
            const int blade = id / perBlade;
            const int local = id % perBlade;

            const int strip =
                local / (segments[lod] * 6);

            const int segment =
                (local / 6) % segments[lod];

            const int corner =
                corners[local % 6];

            const float t =
                static_cast<float>(
                    segment + corner / 2
                ) / static_cast<float>(segments[lod]);

            const float edge =
                static_cast<float>(corner % 2);

            const float side =
                strips == 2 ?
                strip + edge - 1.0f :
                edge * 2.0f - 1.0f;

            assert(blade >= 0);
            assert(blade < bladeCount);

            assert(strip >= 0);
            assert(strip < strips);

            assert(segment >= 0);
            assert(segment < segments[lod]);

            assert(t >= 0.0f && t <= 1.0f);
            assert(side >= -1.0f && side <= 1.0f);

            ++counts[blade];

            if (t == 0.0f)
                ++roots;

            if (t == 1.0f)
                ++tips;

            if (side == 0.0f)
                ++centers;

            const float width =
                (1.0f - std::pow(t, 2.15f)) *
                (0.73f +
                 0.27f * std::sin(t * 3.14159265f));

            assert(std::isfinite(width));
            assert(width >= -0.00001f);

            if (t == 1.0f)
                assert(std::abs(width) < 0.00001f);
        }

        for (int count : counts)
            assert(count == perBlade);

        assert(roots > 0);
        assert(tips > 0);

        if (lod == 0)
            assert(centers > 0);
        else
            assert(centers == 0);

        std::cout
            << "[DUNE GEOMETRY] LOD " << lod
            << " | Blades: " << bladeCount
            << " | Segments: " << segments[lod]
            << " | Triangles: " << vertices[lod] / 3
            << " | PASSED\n";
    }

    std::cout
        << "[DUNE GEOMETRY] ALL TESTS PASSED\n";

    return 0;
}
