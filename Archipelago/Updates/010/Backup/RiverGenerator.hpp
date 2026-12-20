#pragma once

#include "Game/World/Terrain.hpp"
#include "Game/World/Climate/Climate.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace Archipelago
{
    struct RiverMesh
    {
        std::vector<Vertex> vertices;
        std::vector<std::uint32_t> indices;
        int riverCount = 0;
    };

    class RiverGenerator
    {
    private:
        struct Point
        {
            glm::vec2 p{0.0f};
            float level = 0.0f;
            float distance = 0.0f;
            float radius = 0.0f;
            float depth = 0.0f;
        };

        struct WaterSample
        {
            float metric = 100000.0f;
            float level = 0.0f;
            float along = 0.0f;
            float across = 0.0f;
            float depth = 0.0f;
            float radius = 0.0f;
        };

        static std::uint32_t hash(std::uint32_t x)
        {
            x ^= x >> 16;
            x *= 0x7feb352du;
            x ^= x >> 15;
            x *= 0x846ca68bu;
            x ^= x >> 16;
            return x;
        }

    public:
        static RiverMesh generate(
            std::vector<Vertex>& terrain,
            const std::vector<std::uint8_t>& oceanMask,
            int row,
            float step,
            std::uint32_t seed
        )
        {
            RiverMesh result;

            const int resolution = row - 1;

            const int stride = 4;

            if (
                row < 17 ||
                resolution % stride != 0 ||
                oceanMask.size() != terrain.size()
            )
            {
                return result;
            }

            const int width = resolution / stride + 1;
            const int count = width * width;

            const float cell = step * stride;
            const float half = resolution * step * 0.5f;

            std::uint32_t state =
                hash(seed ^ 0xA137F51Du);

            auto random01 = [&]()
            {
                state = hash(state + 0x9E3779B9u);

                return static_cast<float>(state >> 8)
                    / 16777216.0f;
            };

            const auto climate = Climate::generate(seed);

            const float humidity =
                std::clamp(climate.humidity, 0.0f, 1.0f);

            const float probability =
                std::clamp(
                    0.40f + humidity * 0.52f,
                    0.35f,
                    0.92f
                );

            int target = 0;

            if (random01() < probability)
            {
                const float roll = random01();

                target =
                    roll < 0.52f ? 1 :
                    roll < 0.83f ? 2 :
                    roll < 0.96f ? 3 : 4;
            }

            const char* forced =
                std::getenv("ARCH_RIVERS");

            if (forced != nullptr)
            {
                target = std::clamp(
                    std::atoi(forced), 0, 4
                );
            }

            std::cout
                << "\n[RIVER GENERATOR V1]\n"
                << "Seed: " << seed << '\n'
                << "River probability: "
                << probability * 100.0f << " %\n"
                << "Requested rivers: "
                << target << '\n';

            if (target == 0)
            {
                std::cout
                    << "Generated rivers: 0\n"
                    << "Natural dry island.\n";

                return result;
            }

            auto originalIndex = [&](int i)
            {
                return (i / width * stride) * row
                    + (i % width * stride);
            };

            auto position = [&](int i)
            {
                return glm::vec2(
                    (i % width) * cell - half,
                    (i / width) * cell - half
                );
            };

            auto heightAt = [&](glm::vec2 p)
            {
                const int x = std::clamp(
                    static_cast<int>(
                        std::round((p.x + half) / step)
                    ),
                    0, resolution
                );

                const int z = std::clamp(
                    static_cast<int>(
                        std::round((p.y + half) / step)
                    ),
                    0, resolution
                );

                return terrain[z * row + x].position.y;
            };

            std::vector<float> elevation(count);

            for (int i = 0; i < count; ++i)
            {
                elevation[i] =
                    terrain[originalIndex(i)].position.y;
            }

            const float infinity =
                std::numeric_limits<float>::max();

            std::vector<float> cost(count, infinity);
            std::vector<int> downstream(count, -1);

            using Node = std::pair<float, int>;

            std::priority_queue<
                Node,
                std::vector<Node>,
                std::greater<Node>
            > queue;

            for (int i = 0; i < count; ++i)
            {
                if (oceanMask[originalIndex(i)] != 0)
                {
                    cost[i] = 0.0f;
                    queue.emplace(0.0f, i);
                }
            }

            constexpr int dx[8] =
                {-1, 1, 0, 0, -1, 1, -1, 1};

            constexpr int dz[8] =
                {0, 0, -1, 1, -1, -1, 1, 1};

            while (!queue.empty())
            {
                const auto [currentCost, i] = queue.top();

                queue.pop();

                if (currentCost > cost[i])
                    continue;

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

                    if (oceanMask[originalIndex(n)] != 0)
                        continue;

                    const float length =
                        cell * (k < 4 ? 1.0f : 1.41421356f);

                    const float uphill =
                        std::max(
                            0.0f,
                            elevation[i] - elevation[n]
                        );

                    const float variation =
                        static_cast<float>(
                            hash(
                                static_cast<std::uint32_t>(n)
                                ^ seed
                            ) & 65535u
                        ) / 65535.0f;

                    const float routeCost =
                        currentCost
                        + length * (0.78f + variation * 0.44f)
                        + uphill * 34.0f
                        + uphill * uphill * 3.0f;

                    if (routeCost < cost[n])
                    {
                        cost[n] = routeCost;
                        downstream[n] = i;

                        queue.emplace(routeCost, n);
                    }
                }
            }

            std::vector<int> order;
            order.reserve(count);

            for (int i = 0; i < count; ++i)
            {
                if (downstream[i] >= 0)
                    order.push_back(i);
            }

            std::sort(
                order.begin(),
                order.end(),
                [&](int a, int b)
                {
                    if (cost[a] == cost[b])
                        return a < b;

                    return cost[a] > cost[b];
                }
            );

            std::vector<float> accumulation(count, 1.0f);

            for (int i : order)
            {
                const int next = downstream[i];

                if (next >= 0)
                    accumulation[next] += accumulation[i];
            }

            std::vector<WaterSample> water(terrain.size());

            std::vector<glm::vec2> occupied;

            for (int river = 0; river < target; ++river)
            {
                int source = -1;
                float bestScore = -1.0f;

                for (int trial = 0; trial < 1200; ++trial)
                {
                    const int i = std::min(
                        count - 1,
                        static_cast<int>(random01() * count)
                    );

                    if (
                        elevation[i] < 3.8f ||
                        elevation[i] > 115.0f ||
                        downstream[i] < 0
                    )
                    {
                        continue;
                    }

                    const glm::vec2 p = position(i);

                    bool close = false;

                    for (const auto& existing : occupied)
                    {
                        const glm::vec2 delta = p - existing;

                        if (glm::dot(delta, delta) < 260.0f * 260.0f)
                        {
                            close = true;
                            break;
                        }
                    }

                    if (close)
                        continue;

                    int cursor = i;
                    float length = 0.0f;
                    float climb = 0.0f;
                    bool collision = false;

                    for (int j = 0; j < 200; ++j)
                    {
                        const int next = downstream[cursor];

                        if (next < 0)
                            break;

                        length += glm::length(
                            position(cursor) - position(next)
                        );

                        climb += std::max(
                            0.0f,
                            elevation[next] - elevation[cursor]
                        );

                        if (!occupied.empty() && j % 3 == 0)
                        {
                            const glm::vec2 q = position(cursor);

                            for (const auto& existing : occupied)
                            {
                                const glm::vec2 delta =
                                    existing - q;

                                if (
                                    glm::dot(delta, delta)
                                    < 80.0f * 80.0f
                                )
                                {
                                    collision = true;
                                    break;
                                }
                            }
                        }

                        if (collision)
                            break;

                        cursor = next;
                    }

                    if (
                        collision ||
                        length < 270.0f ||
                        climb > 8.0f ||
                        oceanMask[originalIndex(cursor)] == 0
                    )
                    {
                        continue;
                    }

                    const float score =
                        length
                        + std::min(elevation[i], 55.0f) * 2.1f
                        + std::log(1.0f + accumulation[i]) * 18.0f
                        - climb * 17.0f
                        + random01() * 180.0f;

                    if (score > bestScore)
                    {
                        source = i;
                        bestScore = score;
                    }
                }

                if (source < 0)
                    break;

                std::vector<glm::vec2> route;

                int cursor = source;

                for (int i = 0; i < 200; ++i)
                {
                    route.push_back(position(cursor));

                    if (downstream[cursor] < 0)
                        break;

                    cursor = downstream[cursor];
                }

                if (route.size() < 8)
                    continue;

                bool terminal =
                    route.size() > 22 &&
                    random01() < 0.27f;

                const char* terminalTest =
                    std::getenv("ARCH_TERMINAL");

                if (
                    terminalTest != nullptr &&
                    route.size() > 18
                )
                {
                    terminal = std::atoi(terminalTest) != 0;
                }

                if (terminal)
                {
                    const int endpoint = std::clamp(
                        static_cast<int>(
                            route.size()
                            * (0.58f + random01() * 0.16f)
                        ),
                        8,
                        static_cast<int>(route.size()) - 5
                    );

                    if (heightAt(route[endpoint]) > 3.0f)
                    {
                        route.resize(endpoint + 1);
                    }
                    else
                    {
                        terminal = false;
                    }
                }

                for (int pass = 0; pass < 4; ++pass)
                {
                    auto smooth = route;

                    for (
                        std::size_t i = 1;
                        i + 1 < route.size();
                        ++i
                    )
                    {
                        smooth[i] =
                            route[i - 1] * 0.25f
                            + route[i] * 0.5f
                            + route[i + 1] * 0.25f;
                    }

                    route.swap(smooth);
                }

                if (!terminal)
                {
                    const glm::vec2 end = route.back();

                    const glm::vec2 delta =
                        end - route[route.size() - 2];

                    const float length = glm::length(delta);

                    if (length > 0.01f)
                    {
                        const glm::vec2 dir = delta / length;

                        for (int k = 1; k <= 3; ++k)
                        {
                            const glm::vec2 p =
                                end + dir * (k * 10.0f);

                            if (heightAt(p) > 0.0f)
                                break;

                            route.push_back(p);
                        }
                    }
                }

                for (const auto& p : route)
                    occupied.push_back(p);

                std::vector<Point> points(route.size());

                float totalLength = 0.0f;

                for (std::size_t i = 0; i < route.size(); ++i)
                {
                    points[i].p = route[i];

                    if (i > 0)
                    {
                        totalLength += glm::length(
                            route[i] - route[i - 1]
                        );
                    }

                    points[i].distance = totalLength;
                }

                if (totalLength < 120.0f)
                    continue;

                const float baseRadius =
                    6.5f + random01() * 4.0f;

                const float endRadius =
                    baseRadius + 4.0f + random01() * 7.0f;

                const float phase =
                    random01() * 6.2831853f;

                float previousLevel =
                    heightAt(route.front()) - 0.35f;

                for (std::size_t i = 0; i < points.size(); ++i)
                {
                    auto& point = points[i];

                    const float t =
                        point.distance / totalLength;

                    const float naturalHeight =
                        heightAt(point.p);

                    float level = naturalHeight - 0.38f;

                    if (i > 0)
                    {
                        const float distance =
                            point.distance
                            - points[i - 1].distance;

                        level = std::min(
                            level,
                            previousLevel - distance * 0.00065f
                        );
                    }

                    if (terminal)
                    {
                        level = std::max(level, 1.1f);
                    }
                    else
                    {
                        level = std::max(level, 0.04f);

                        const float mouth =
                            glm::smoothstep(
                                totalLength - 60.0f,
                                totalLength,
                                point.distance
                            );

                        level = glm::mix(
                            level,
                            -0.65f,
                            mouth
                        );
                    }

                    if (i > 0)
                        level = std::min(level, previousLevel);

                    point.level = level;
                    previousLevel = level;

                    const float variation =
                        1.0f
                        + 0.10f * std::sin(
                            point.distance * 0.026f + phase
                        )
                        + 0.055f * std::sin(
                            point.distance * 0.061f
                        );

                    point.radius =
                        glm::mix(baseRadius, endRadius, t)
                        * variation;

                    point.radius = std::max(
                        point.radius,
                        step * 1.55f
                    );

                    point.depth =
                        1.1f + t * 1.65f
                        + 0.22f * std::sin(
                            point.distance * 0.048f + phase
                        );

                    if (terminal)
                    {
                        const float pool =
                            glm::smoothstep(
                                0.85f,
                                1.0f,
                                t
                            );

                        point.radius += pool * 15.0f;
                        point.depth += pool * 1.2f;
                    }
                }

                if (terminal)
                {
                    const float poolLevel =
                        points.back().level;

                    for (auto& point : points)
                    {
                        if (
                            point.distance >
                            totalLength - 36.0f
                        )
                        {
                            point.level = poolLevel;
                        }
                    }
                }

                std::cout
                    << "\n[RIVER " << result.riverCount + 1 << "]\n"
                    << "Type: "
                    << (terminal
                        ? "INLAND TERMINAL BASIN"
                        : "OCEAN OUTLET")
                    << '\n'
                    << "Length: "
                    << totalLength << " m\n"
                    << "Source X: " << points.front().p.x
                    << " Y: " << points.front().level
                    << " Z: " << points.front().p.y << '\n'
                    << "End X: " << points.back().p.x
                    << " Y: " << points.back().level
                    << " Z: " << points.back().p.y << '\n'
                    << "Width: "
                    << points.front().radius * 2.0f
                    << " - "
                    << points.back().radius * 2.0f
                    << " m\n";

                ++result.riverCount;

                for (
                    std::size_t s = 1;
                    s < points.size();
                    ++s
                )
                {
                    const Point& a = points[s - 1];
                    const Point& b = points[s];

                    const glm::vec2 segment = b.p - a.p;

                    const float length2 =
                        glm::dot(segment, segment);

                    if (length2 < 0.001f)
                        continue;

                    const float length = std::sqrt(length2);

                    const glm::vec2 direction =
                        segment / length;

                    const float padding =
                        std::max(a.radius, b.radius)
                        * 2.4f + step * 3.0f;

                    const glm::vec2 minimum =
                        glm::min(a.p, b.p) - glm::vec2(padding);

                    const glm::vec2 maximum =
                        glm::max(a.p, b.p) + glm::vec2(padding);

                    const int x0 = std::clamp(
                        static_cast<int>(
                            std::floor((minimum.x + half) / step)
                        ),
                        0, resolution
                    );

                    const int z0 = std::clamp(
                        static_cast<int>(
                            std::floor((minimum.y + half) / step)
                        ),
                        0, resolution
                    );

                    const int x1 = std::clamp(
                        static_cast<int>(
                            std::ceil((maximum.x + half) / step)
                        ),
                        0, resolution
                    );

                    const int z1 = std::clamp(
                        static_cast<int>(
                            std::ceil((maximum.y + half) / step)
                        ),
                        0, resolution
                    );

                    for (int z = z0; z <= z1; ++z)
                    {
                        for (int x = x0; x <= x1; ++x)
                        {
                            const glm::vec2 p(
                                x * step - half,
                                z * step - half
                            );

                            const float t = std::clamp(
                                glm::dot(p - a.p, segment)
                                    / length2,
                                0.0f,
                                1.0f
                            );

                            const glm::vec2 nearest =
                                a.p + segment * t;

                            const glm::vec2 delta = p - nearest;

                            const float distance =
                                glm::length(delta);

                            const float radius =
                                glm::mix(a.radius, b.radius, t);

                            const float metric =
                                distance / radius;

                            const int index = z * row + x;

                            auto& sample = water[index];

                            if (
                                metric > 2.4f ||
                                metric >= sample.metric
                            )
                            {
                                continue;
                            }

                            sample.metric = metric;

                            sample.level =
                                glm::mix(a.level, b.level, t);

                            sample.along =
                                glm::mix(a.distance, b.distance, t);

                            sample.across =
                                direction.x * delta.y
                                - direction.y * delta.x;

                            sample.depth =
                                glm::mix(a.depth, b.depth, t);

                            sample.radius = radius;
                        }
                    }
                }
            }

            if (result.riverCount == 0)
            {
                std::cout
                    << "Generated rivers: 0\n"
                    << "No suitable drainage routes.\n";

                return result;
            }

            std::vector<int> waterIndex(terrain.size(), -1);

            for (std::size_t i = 0; i < terrain.size(); ++i)
            {
                const auto& sample = water[i];

                if (sample.metric >= 2.4f)
                    continue;

                auto& vertex = terrain[i];

                const float original = vertex.position.y;
                const float d = sample.metric;

                const float bedShape =
                    glm::smoothstep(0.05f, 1.05f, d);

                const float bed =
                    sample.level
                    - sample.depth * (1.0f - bedShape)
                    + 0.22f * bedShape;

                const float valley =
                    glm::smoothstep(1.0f, 2.4f, d);

                const float bank =
                    sample.level
                    + 0.22f
                    + std::max(0.0f, d - 1.0f) * 1.5f;

                const float carved =
                    d < 1.0f
                    ? bed
                    : glm::mix(
                        bank,
                        std::max(original, bank),
                        valley
                    );

                vertex.position.y =
                    std::min(original, carved);

                if (
                    d > 1.0f &&
                    oceanMask[i] == 0 &&
                    sample.level > 0.2f
                )
                {
                    const float rim =
                        sample.level
                        + 0.18f * (
                            1.0f - glm::smoothstep(
                                1.05f, 1.65f, d
                            )
                        );

                    if (d < 1.45f)
                    {
                        vertex.position.y = std::max(
                            vertex.position.y,
                            rim
                        );
                    }
                }

                const float visibleMargin =
                    1.0f + step * 1.6f / sample.radius;

                if (d > visibleMargin)
                    continue;

                Vertex surface{};

                surface.position = vertex.position;

                surface.position.y =
                    sample.level
                    - std::max(0.0f, d - 1.0f) * 0.42f;

                surface.normal = glm::vec3(
                    0.0f, 1.0f, 0.0f
                );

                surface.color = glm::vec3(
                    sample.along,
                    sample.across,
                    std::max(
                        0.0f,
                        surface.position.y - vertex.position.y
                    )
                );

                waterIndex[i] =
                    static_cast<int>(result.vertices.size());

                result.vertices.push_back(surface);
            }

            auto appendTriangle = [&](int a, int b, int c)
            {
                if (
                    waterIndex[a] < 0 ||
                    waterIndex[b] < 0 ||
                    waterIndex[c] < 0
                )
                {
                    return;
                }

                if (
                    water[a].metric > 1.0f &&
                    water[b].metric > 1.0f &&
                    water[c].metric > 1.0f
                )
                {
                    return;
                }

                result.indices.push_back(
                    static_cast<std::uint32_t>(waterIndex[a])
                );

                result.indices.push_back(
                    static_cast<std::uint32_t>(waterIndex[b])
                );

                result.indices.push_back(
                    static_cast<std::uint32_t>(waterIndex[c])
                );
            };

            for (int z = 0; z < resolution; ++z)
            {
                for (int x = 0; x < resolution; ++x)
                {
                    const int a = z * row + x;
                    const int b = a + 1;
                    const int c = a + row;
                    const int d = c + 1;

                    appendTriangle(a, c, b);
                    appendTriangle(b, c, d);
                }
            }

            std::cout
                << "\n[RIVER SUMMARY]\n"
                << "Generated rivers: "
                << result.riverCount << '\n'
                << "Water vertices: "
                << result.vertices.size() << '\n'
                << "Water triangles: "
                << result.indices.size() / 3 << '\n'
                << std::flush;

            return result;
        }
    };
}
