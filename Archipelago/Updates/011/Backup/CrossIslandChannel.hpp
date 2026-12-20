#pragma once

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace Archipelago
{
    class CrossIslandChannel
    {
    public:
        static std::vector<glm::vec2> find(
            const std::vector<float>& elevation,
            const std::vector<std::uint8_t>& ocean,
            int width,
            float cell,
            float half,
            std::uint32_t seed
        )
        {
            const int count = width * width;

            if (
                width < 8 ||
                static_cast<int>(elevation.size()) != count ||
                static_cast<int>(ocean.size()) != count
            )
            {
                return {};
            }

            auto position = [&](int i)
            {
                return glm::vec2(
                    (i % width) * cell - half,
                    (i / width) * cell - half
                );
            };

            constexpr int dx[8] =
                {-1, 1, 0, 0, -1, 1, -1, 1};

            constexpr int dz[8] =
                {0, 0, -1, 1, -1, -1, 1, 1};

            std::vector<int> coast(count, -1);

            float minX = 100000.0f;
            float maxX = -100000.0f;
            float minZ = 100000.0f;
            float maxZ = -100000.0f;

            for (int i = 0; i < count; ++i)
            {
                if (ocean[i] || elevation[i] <= 0.0f)
                    continue;

                const auto p = position(i);

                minX = std::min(minX, p.x);
                maxX = std::max(maxX, p.x);
                minZ = std::min(minZ, p.y);
                maxZ = std::max(maxZ, p.y);

                const int x = i % width;
                const int z = i / width;

                for (int k = 0; k < 4; ++k)
                {
                    const int nx = x + dx[k];
                    const int nz = z + dz[k];

                    if (
                        nx < 0 || nz < 0 ||
                        nx >= width || nz >= width
                    )
                    {
                        continue;
                    }

                    const int n = nz * width + nx;

                    if (ocean[n])
                    {
                        coast[i] = n;
                        break;
                    }
                }
            }

            if (maxX <= minX || maxZ <= minZ)
                return {};

            const float extentX = maxX - minX;
            const float extentZ = maxZ - minZ;

            const float centerX = (minX + maxX) * 0.5f;
            const float centerZ = (minZ + maxZ) * 0.5f;

            for (int attempt = 0; attempt < 2; ++attempt)
            {
                const bool horizontal =
                    ((seed & 1u) != 0u) != (attempt != 0);

                const float minimum =
                    horizontal ? minX : minZ;

                const float extent =
                    horizontal ? extentX : extentZ;

                const float transverseExtent =
                    horizontal ? extentZ : extentX;

                const float transverseCenter =
                    horizontal ? centerZ : centerX;

                if (extent < 550.0f)
                    continue;

                const float infinity =
                    std::numeric_limits<float>::max();

                std::vector<float> cost(count, infinity);
                std::vector<int> previous(count, -1);
                std::vector<std::uint8_t> goal(count, 0);

                using Node = std::pair<float, int>;

                std::priority_queue<
                    Node,
                    std::vector<Node>,
                    std::greater<Node>
                > queue;

                for (int i = 0; i < count; ++i)
                {
                    if (coast[i] < 0)
                        continue;

                    const glm::vec2 p = position(i);

                    const float axis =
                        horizontal ? p.x : p.y;

                    const float lateral =
                        horizontal ? p.y : p.x;

                    const float progress =
                        (axis - minimum) / extent;

                    if (
                        std::abs(lateral - transverseCenter)
                        > transverseExtent * 0.39f
                    )
                    {
                        continue;
                    }

                    if (progress < 0.18f)
                    {
                        cost[i] = 0.0f;
                        queue.emplace(0.0f, i);
                    }
                    else if (progress > 0.82f)
                    {
                        goal[i] = 1;
                    }
                }

                int destination = -1;

                while (!queue.empty())
                {
                    const auto [distance, i] = queue.top();

                    queue.pop();

                    if (distance > cost[i])
                        continue;

                    if (goal[i])
                    {
                        destination = i;
                        break;
                    }

                    const int x = i % width;
                    const int z = i / width;

                    for (int k = 0; k < 8; ++k)
                    {
                        const int nx = x + dx[k];
                        const int nz = z + dz[k];

                        if (
                            nx < 0 || nz < 0 ||
                            nx >= width || nz >= width
                        )
                        {
                            continue;
                        }

                        const int n = nz * width + nx;

                        if (
                            ocean[n] ||
                            elevation[n] <= 0.0f ||
                            elevation[n] > 22.0f
                        )
                        {
                            continue;
                        }

                        if (
                            k >= 4 &&
                            (
                                ocean[z * width + nx] ||
                                ocean[nz * width + x]
                            )
                        )
                        {
                            continue;
                        }

                        const auto p = position(n);

                        const float axis =
                            horizontal ? p.x : p.y;

                        const float lateral =
                            horizontal ? p.y : p.x;

                        const float progress =
                            (axis - minimum) / extent;

                        const float offset =
                            std::abs(lateral - transverseCenter)
                            / transverseExtent;

                        if (offset > 0.43f)
                            continue;

                        const float h = elevation[n];

                        const float shorePenalty =
                            (
                                progress > 0.19f &&
                                progress < 0.81f &&
                                h < 2.5f
                            )
                            ? 7.5f
                            : 0.0f;

                        const float length =
                            cell * (
                                k < 4 ? 1.0f : 1.41421356f
                            );

                        const float candidate =
                            distance
                            + length * (
                                1.0f
                                + h * 0.045f
                                + h * h * 0.0045f
                                + offset * offset * 5.0f
                                + shorePenalty
                            );

                        if (candidate < cost[n])
                        {
                            cost[n] = candidate;
                            previous[n] = i;
                            queue.emplace(candidate, n);
                        }
                    }
                }

                if (destination < 0)
                    continue;

                std::vector<glm::vec2> route;

                route.push_back(position(coast[destination]));

                int cursor = destination;

                while (cursor >= 0)
                {
                    route.push_back(position(cursor));

                    if (previous[cursor] < 0)
                        break;

                    cursor = previous[cursor];
                }

                if (cursor < 0 || coast[cursor] < 0)
                    continue;

                route.push_back(position(coast[cursor]));

                std::reverse(route.begin(), route.end());

                if (route.size() < 24)
                    continue;

                const float separation =
                    glm::length(route.back() - route.front());

                if (separation < extent * 0.60f)
                    continue;

                return route;
            }

            return {};
        }
    };
}
