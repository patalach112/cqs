#pragma once

#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <iostream>

namespace Archipelago
{
    class OceanConnectivity
    {
    public:
        static std::vector<std::uint8_t> generate(
            const std::vector<float>& heights,
            int width,
            int height,
            float seaLevel = 0.0f
        )
        {
            const std::size_t count =
                static_cast<std::size_t>(width)
                * static_cast<std::size_t>(height);

            std::vector<std::uint8_t> mask(
                count,
                0
            );

            if (
                width < 2 ||
                height < 2 ||
                heights.size() != count
            )
            {
                return mask;
            }

            std::vector<int> queue;

            queue.reserve(count / 2);

            auto visit = [&](int x, int z)
            {
                if (
                    x < 0 ||
                    z < 0 ||
                    x >= width ||
                    z >= height
                )
                {
                    return;
                }

                const int index =
                    z * width + x;

                if (mask[index] != 0)
                    return;

                if (heights[index] > seaLevel)
                    return;

                mask[index] = 255;

                queue.push_back(index);
            };

            for (int x = 0; x < width; ++x)
            {
                visit(x, 0);
                visit(x, height - 1);
            }

            for (int z = 0; z < height; ++z)
            {
                visit(0, z);
                visit(width - 1, z);
            }

            std::size_t cursor = 0;

            while (cursor < queue.size())
            {
                const int index =
                    queue[cursor++];

                const int x = index % width;
                const int z = index / width;

                visit(x - 1, z);
                visit(x + 1, z);
                visit(x, z - 1);
                visit(x, z + 1);
            }

            std::size_t isolated = 0;

            for (std::size_t i = 0; i < count; ++i)
            {
                if (
                    heights[i] <= seaLevel &&
                    mask[i] == 0
                )
                {
                    ++isolated;
                }
            }

            std::cout
                << "\n[HYDROLOGY]\n"
                << "Ocean connected samples: "
                << queue.size()
                << '\n'
                << "Isolated low samples: "
                << isolated
                << '\n'
                << "Ocean connectivity complete.\n";

            return mask;
        }
    };
}
