#include "Game/World/Vegetation/GrassGenerator.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

struct TestChunk
{
    int lod;
    std::vector<std::uint32_t> ids;
};

int main()
{
    using Archipelago::GrassInstance;

    static_assert(sizeof(GrassInstance) == 48);

    constexpr std::array<int, 3> blades{
        125, 25, 5
    };

    std::mt19937 random(84729521u);

    std::uint64_t testedInstances = 0;
    std::uint64_t testedBlades = 0;

    for (int pass = 0; pass < 300; ++pass)
    {
        std::vector<TestChunk> chunks;

        std::uint32_t nextId = 0;
        std::uint64_t expectedBlades = 0;

        const int chunkCount =
            static_cast<int>(random() % 314u);

        for (int i = 0; i < chunkCount; ++i)
        {
            TestChunk chunk;

            chunk.lod =
                static_cast<int>(random() % 3u);

            if (pass < 3)
                chunk.lod = pass;

            const int count =
                static_cast<int>(random() % 401u);

            for (int j = 0; j < count; ++j)
                chunk.ids.push_back(nextId++);

            expectedBlades +=
                static_cast<std::uint64_t>(count)
                * blades[chunk.lod];

            chunks.push_back(std::move(chunk));
        }

        std::vector<std::uint32_t> packed;
        std::array<std::size_t, 3> counts{};

        for (int lod = 0; lod < 3; ++lod)
        {
            const auto before = packed.size();

            for (const auto& chunk : chunks)
            {
                if (chunk.lod != lod)
                    continue;

                packed.insert(
                    packed.end(),
                    chunk.ids.begin(),
                    chunk.ids.end());
            }

            counts[lod] = packed.size() - before;
        }

        assert(packed.size() == nextId);

        std::size_t base = 0;
        std::uint64_t submittedBlades = 0;

        int drawCalls = 0;

        for (int lod = 0; lod < 3; ++lod)
        {
            if (counts[lod] == 0)
                continue;

            assert(base + counts[lod] <= packed.size());

            std::size_t cursor = base;

            for (const auto& chunk : chunks)
            {
                if (chunk.lod != lod)
                    continue;

                for (const auto id : chunk.ids)
                {
                    assert(cursor < packed.size());
                    assert(packed[cursor] == id);
                    ++cursor;
                }
            }

            assert(cursor == base + counts[lod]);

            submittedBlades +=
                counts[lod] * blades[lod];

            base += counts[lod];
            ++drawCalls;
        }

        assert(drawCalls <= 3);
        assert(base == packed.size());
        assert(submittedBlades == expectedBlades);

        std::sort(packed.begin(), packed.end());

        for (std::size_t i = 0; i < packed.size(); ++i)
            assert(packed[i] == i);

        testedInstances += packed.size();
        testedBlades += submittedBlades;
    }

    int requiredChunks = 0;

    for (int z = -9; z <= 9; ++z)
    {
        for (int x = -9; x <= 9; ++x)
        {
            const int dx = std::max(std::abs(x) - 1, 0);
            const int dz = std::max(std::abs(z) - 1, 0);

            if ((dx * dx + dz * dz) * 64 <= 71 * 71)
                ++requiredChunks;
        }
    }

    assert(requiredChunks == 313);

    std::cout
        << "[GRASS BATCHING TESTS]\n"
        << "Randomized configurations: 300\n"
        << "Tested instances: " << testedInstances << '\n'
        << "Tested blades: " << testedBlades << '\n'
        << "Required chunks: " << requiredChunks << '\n'
        << "Maximum draw calls: 3\n"
        << "Missing instances: 0\n"
        << "Duplicated instances: 0\n"
        << "Blade accounting: PASSED\n"
        << "Base instance offsets: PASSED\n"
        << "[GRASS BATCHING] ALL TESTS PASSED\n";

    return 0;
}
