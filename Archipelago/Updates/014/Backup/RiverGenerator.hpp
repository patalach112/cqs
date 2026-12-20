#include "Game/World/Water/OceanConnectivity.hpp"
#include "Game/World/Hydrology/CrossIslandChannel.hpp"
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
            bool tidal = false;
            float depth = 0.0f;
        };

        struct WaterSample
        {
            float metric = 100000.0f;
            float estuary = 0.0f;
            float level = 0.0f;
            float along = 0.0f;
            float across = 0.0f;
            float depth = 0.0f;
            float radius = 0.0f;
            bool tidal = false;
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
            std::vector<std::uint8_t>& oceanMask,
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


            // Climate and island hydrology model.

            std::size_t landSamples = 0;

            float maximumHeight = 0.0f;

            for (const auto& vertex : terrain)
            {
                if (vertex.position.y > 0.0f)
                {
                    ++landSamples;

                    maximumHeight = std::max(
                        maximumHeight,
                        vertex.position.y
                    );
                }
            }

            const float landAreaKm2 =
                static_cast<float>(landSamples)
                * step * step / 1000000.0f;

            const float temperature =
                climate.temperature;

            const float heat =
                glm::smoothstep(
                    12.0f, 40.0f, temperature
                );

            const float freezing =
                1.0f - glm::smoothstep(
                    -15.0f, 2.0f, temperature
                );

            // Humidity is currently a proxy for rainfall.
            const float evaporation =
                0.34f * heat * (1.0f - humidity);

            const float waterAvailability =
                std::clamp(
                    (0.10f + humidity * 1.08f - evaporation)
                    * (1.0f - freezing * 0.32f),
                    0.035f,
                    1.1f
                );

            const float islandFactor =
                std::clamp(
                    std::sqrt(
                        std::max(landAreaKm2, 0.01f)
                        / 2.5f
                    ),
                    0.35f,
                    1.65f
                );


            // Increase natural cross-island channel frequency.
            // Routing must still find a suitable lowland passage.


            // Independent freshwater river probability.
            const float probability =
                std::clamp(
                    (0.12f + waterAvailability * 0.87f)
                    * (0.65f + islandFactor * 0.35f),
                    0.035f,
                    0.96f
                );

            const float coastalSuitability =
                1.0f - glm::smoothstep(
                    25.0f,
                    240.0f,
                    maximumHeight
                );

            const float areaSuitability =
                glm::smoothstep(
                    0.60f,
                    3.50f,
                    landAreaKm2
                );

            const float crossProbability =
                std::clamp(
                    0.105f
                    + coastalSuitability * 0.285f
                    + areaSuitability * 0.055f
                    + humidity * 0.035f,
                    0.10f,
                    0.48f
                );

            const float crossRoll =
                static_cast<float>(
                    hash(seed ^ 0xD843A51Bu) >> 8
                ) / 16777216.0f;

            bool requestCrossing =
                crossRoll < crossProbability;

            const char* crossTest =
                std::getenv("ARCH_CROSS");

            if (crossTest != nullptr)
            {
                requestCrossing =
                    std::atoi(crossTest) != 0;
            }

            std::cout
                << "\n[HYDROCLIMATE V2]\n"
                << "Island area: "
                << landAreaKm2 << " km2\n"
                << "Maximum elevation: "
                << maximumHeight << " m\n"
                << "Water availability: "
                << waterAvailability << '\n'
                << "Island size factor: "
                << islandFactor << '\n'
                << "Evaporation factor: "
                << evaporation << '\n'
                << "Freezing factor: "
                << freezing << '\n'
                << "Cross-channel chance: "
                << crossProbability * 100.0f
                << " %\n";


            std::cout
                << "\n[CHANNEL DISTRIBUTION]\n"
                << "Random roll: "
                << crossRoll * 100.0f << " %\n"
                << "Required chance: "
                << crossProbability * 100.0f << " %\n"
                << "Requested: "
                << (requestCrossing ? "YES" : "NO")
                << '\n'
                << "Override: "
                << (crossTest != nullptr ? "YES" : "NO")
                << '\n';

            int target = 0;

            if (random01() < probability)
            {
                const float roll = random01();

                target =
                    roll < 0.52f ? 1 :
                    roll < 0.83f ? 2 :
                    roll < 0.96f ? 3 : 4;
            }

            if (requestCrossing)
                target = std::max(target, 1);

            const char* forced =
                std::getenv("ARCH_RIVERS");

            if (forced != nullptr)
            {
                target = std::clamp(
                    std::atoi(forced), 0, 4
                );
            }

            std::cout
                << "\n[RIVER GENERATOR V4]\n"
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

            bool hasMarineChannel = false;
            std::vector<glm::vec2> marineCenterline;

            std::vector<glm::vec2> occupied;

            for (int river = 0; river < target; ++river)
            {

                bool crossing = false;

                std::vector<glm::vec2> route;

                if (river == 0 && requestCrossing)
                {
                    std::vector<std::uint8_t> coarseOcean(count);

                    for (int i = 0; i < count; ++i)
                    {
                        coarseOcean[i] =
                            oceanMask[originalIndex(i)];
                    }

                    route = CrossIslandChannel::find(
                        elevation,
                        coarseOcean,
                        width,
                        cell,
                        half,
                        seed
                    );

                    crossing = !route.empty();

                    if (crossing)
                        hasMarineChannel = true;

                    std::cout
                        << "[CROSS CHANNEL] "
                        << (
                            crossing
                            ? "Opposite coasts connected."
                            : "No suitable lowland route."
                        )
                        << '\n';
                }

                if (!crossing)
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


                int cursor = source;

                for (int i = 0; i < 200; ++i)
                {
                    route.push_back(position(cursor));

                    if (downstream[cursor] < 0)
                        break;

                    cursor = downstream[cursor];
                }

                }

                if (route.size() < 8)
                    continue;

                bool terminal =
                    !crossing &&
                    route.size() > 22 &&
                    random01() < 0.27f;

                const char* terminalTest =
                    std::getenv("ARCH_TERMINAL");

                if (
                    !crossing &&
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


                const float meanderPhase =
                    random01() * 6.2831853f;

                const float meanderScale =
                    0.65f + random01() * 0.70f;

                if (route.size() > 8)
                {
                    const auto originalRoute = route;

                    float travelled = 0.0f;

                    for (
                        std::size_t i = 1;
                        i + 1 < route.size();
                        ++i
                    )
                    {
                        travelled += glm::length(
                            originalRoute[i]
                            - originalRoute[i - 1]
                        );

                        const glm::vec2 direction =
                            originalRoute[i + 1]
                            - originalRoute[i - 1];

                        const float length =
                            glm::length(direction);

                        if (length < 0.01f)
                            continue;

                        const glm::vec2 sideways(
                            -direction.y / length,
                            direction.x / length
                        );

                        const float slope =
                            std::abs(
                                heightAt(originalRoute[i + 1])
                                - heightAt(originalRoute[i - 1])
                            ) / length;

                        const float flatness =
                            1.0f - glm::smoothstep(
                                0.012f,
                                0.13f,
                                slope
                            );

                        const float t =
                            static_cast<float>(i)
                            / static_cast<float>(route.size() - 1);

                        const float fade =
                            glm::smoothstep(0.0f, 0.13f, t)
                            * (
                                1.0f
                                - glm::smoothstep(
                                    0.84f, 1.0f, t
                                )
                            );

                        const float amplitude =
                            (crossing ? 16.0f : 23.0f)
                            * flatness
                            * fade
                            * meanderScale;

                        const float wave =
                            std::sin(
                                travelled * 0.018f + meanderPhase
                            )
                            + 0.34f * std::sin(
                                travelled * 0.036f
                                + meanderPhase * 1.72f
                            )
                            + 0.18f * std::sin(
                                travelled * 0.052f
                                + meanderPhase * 0.51f
                            );

                        const auto candidate =
                            originalRoute[i]
                            + sideways * amplitude * wave;

                        const float originalHeight =
                            heightAt(originalRoute[i]);

                        const float candidateHeight =
                            heightAt(candidate);

                        if (
                            candidateHeight > 0.1f &&
                            candidateHeight < originalHeight + 2.8f &&
                            candidateHeight > originalHeight - 3.0f
                        )
                        {
                            route[i] = candidate;
                        }
                    }

                    for (int pass = 0; pass < 2; ++pass)
                    {
                        auto smooth = route;

                        for (
                            std::size_t i = 1;
                            i + 1 < route.size();
                            ++i
                        )
                        {
                            smooth[i] =
                                route[i] * 0.60f
                                + route[i - 1] * 0.20f
                                + route[i + 1] * 0.20f;
                        }

                        route.swap(smooth);
                    }
                }


                // Extend both entrances into connected ocean water.

                if (crossing && route.size() >= 4)
                {
                    auto extendEntrance =
                        [&](bool start)
                    {
                        const glm::vec2 end =
                            start
                            ? route.front()
                            : route.back();

                        const glm::vec2 inner =
                            start
                            ? route[1]
                            : route[route.size() - 2];

                        const glm::vec2 delta = end - inner;

                        const float length = glm::length(delta);

                        if (length < 0.001f)
                            return;

                        const glm::vec2 direction =
                            delta / length;

                        std::vector<glm::vec2> extension;

                        for (int k = 1; k <= 24; ++k)
                        {
                            const glm::vec2 candidate =
                                end + direction * (k * 9.0f);

                            if (
                                std::abs(candidate.x) >= half - step ||
                                std::abs(candidate.y) >= half - step
                            )
                            {
                                break;
                            }

                            const int x = std::clamp(
                                static_cast<int>(
                                    std::round(
                                        (candidate.x + half) / step
                                    )
                                ),
                                0, resolution
                            );

                            const int z = std::clamp(
                                static_cast<int>(
                                    std::round(
                                        (candidate.y + half) / step
                                    )
                                ),
                                0, resolution
                            );

                            if (oceanMask[z * row + x] == 0)
                                break;

                            extension.push_back(candidate);

                            // Follow the offshore approach until
                            // sufficiently deep water is reached.

                            const float offshoreDepth =
                                -heightAt(candidate);

                            if (
                                k >= 6 &&
                                offshoreDepth >= 24.0f
                            )
                            {
                                break;
                            }

                        }

                        if (start)
                        {
                            std::reverse(
                                extension.begin(),
                                extension.end()
                            );

                            route.insert(
                                route.begin(),
                                extension.begin(),
                                extension.end()
                            );
                        }
                        else
                        {
                            route.insert(
                                route.end(),
                                extension.begin(),
                                extension.end()
                            );
                        }
                    };

                    extendEntrance(true);
                    extendEntrance(false);
                }

                if (!terminal && !crossing)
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

                if (crossing)
                    marineCenterline = route;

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


                const float sourceHeight =
                    std::max(
                        heightAt(route.front()),
                        0.0f
                    );

                const float endHeight =
                    std::max(
                        heightAt(route.back()),
                        0.0f
                    );

                const float meanSlope =
                    std::max(
                        0.0f,
                        (sourceHeight - endHeight)
                        / std::max(totalLength, 1.0f)
                    );

                const float steepness =
                    glm::smoothstep(
                        0.008f,
                        0.115f,
                        meanSlope
                    );

                float maxCatchment = 1.0f;

                for (const auto& p : route)
                {
                    const int cx = std::clamp(
                        static_cast<int>(
                            std::round((p.x + half) / cell)
                        ),
                        0, width - 1
                    );

                    const int cz = std::clamp(
                        static_cast<int>(
                            std::round((p.y + half) / cell)
                        ),
                        0, width - 1
                    );

                    maxCatchment = std::max(
                        maxCatchment,
                        accumulation[cz * width + cx]
                    );
                }

                const float catchmentKm2 =
                    maxCatchment * cell * cell
                    / 1000000.0f;

                const float drainageFactor =
                    std::clamp(
                        std::log2(1.0f + maxCatchment)
                        / 10.0f,
                        0.12f,
                        1.0f
                    );

                const float dischargeIndex =
                    std::clamp(
                        waterAvailability
                        * islandFactor
                        * (0.48f + drainageFactor * 0.85f)
                        * (0.82f + random01() * 0.36f),
                        0.035f,
                        1.65f
                    );

                const float hydraulicSize =
                    std::sqrt(dischargeIndex);

                float baseRadius =
                    4.0f
                    + hydraulicSize * 7.5f;

                float endRadius =
                    6.0f
                    + hydraulicSize * 17.5f;

                baseRadius *=
                    1.0f - steepness * 0.26f;

                endRadius *=
                    1.0f - steepness * 0.19f;

                float baseDepth =
                    0.48f
                    + hydraulicSize * 1.05f;

                float endDepth =
                    0.65f
                    + hydraulicSize * 3.15f;

                if (crossing)
                {
                    const float marineScale =
                        islandFactor
                        * (0.80f + random01() * 0.45f);

                    baseRadius =
                        13.0f + marineScale * 11.0f;

                    endRadius =
                        baseRadius
                        * (0.83f + random01() * 0.34f);

                    baseDepth =
                        2.1f + marineScale * 2.35f;

                    endDepth =
                        baseDepth
                        * (0.85f + random01() * 0.28f);
                }


                // Navigable waterways V1.
                // Independent deterministic hydraulic profile.

                const std::uint32_t profileSeed =
                    hash(
                        seed
                        ^ 0x63B81A27u
                        ^ (
                            static_cast<std::uint32_t>(river)
                            * 0x9E3779B9u
                        )
                    );

                const float profileRoll =
                    static_cast<float>(profileSeed >> 8)
                    / 16777216.0f;

                const float sizeVariation =
                    static_cast<float>(
                        hash(profileSeed ^ 0xA51D82C3u) >> 8
                    ) / 16777216.0f;

                const float depthVariation =
                    static_cast<float>(
                        hash(profileSeed ^ 0x71E46259u) >> 8
                    ) / 16777216.0f;

                const bool wideFreshwater =
                    !crossing
                    && profileRoll < 0.30f
                    && waterAvailability > 0.22f;

                const bool deepChannel =
                    crossing && profileRoll >= 0.60f;

                const bool majorStrait =
                    crossing && profileRoll >= 0.90f;

                const char* navigationProfile =
                    "FRESHWATER";

                if (crossing)
                {
                    const float marineSize =
                        std::clamp(
                            islandFactor,
                            0.72f,
                            1.35f
                        );

                    if (majorStrait)
                    {
                        navigationProfile =
                            "MAJOR NATURAL STRAIT";

                        baseRadius =
                            (38.0f + sizeVariation * 15.0f)
                            * marineSize;

                        baseDepth =
                            (18.0f + depthVariation * 6.0f)
                            * std::sqrt(marineSize);
                    }
                    else if (deepChannel)
                    {
                        navigationProfile =
                            "DEEP SHIPPING CHANNEL";

                        baseRadius =
                            (29.0f + sizeVariation * 10.0f)
                            * marineSize;

                        baseDepth =
                            (13.0f + depthVariation * 5.0f)
                            * std::sqrt(marineSize);
                    }
                    else
                    {
                        navigationProfile =
                            "NATURAL MARINE CHANNEL";

                        baseRadius =
                            (22.0f + sizeVariation * 8.0f)
                            * marineSize;

                        baseDepth =
                            (8.5f + depthVariation * 3.5f)
                            * std::sqrt(marineSize);
                    }

                    baseRadius = std::max(
                        baseRadius,
                        19.0f
                    );

                    baseDepth = std::max(
                        baseDepth,
                        7.5f
                    );

                    endRadius =
                        baseRadius
                        * (0.95f + sizeVariation * 0.17f);

                    endDepth =
                        baseDepth
                        * (0.96f + depthVariation * 0.12f);
                }
                else
                {
                    // Freshwater retains climate and catchment influence.

                    const float widthMultiplier =
                        wideFreshwater
                        ? 1.15f + sizeVariation * 0.16f
                        : 1.0f + sizeVariation * 0.065f;

                    const float depthMultiplier =
                        1.40f
                        + depthVariation * 0.38f
                        + waterAvailability * 0.16f;

                    baseRadius *= widthMultiplier;
                    endRadius *= widthMultiplier;

                    baseDepth *= depthMultiplier;
                    endDepth *= depthMultiplier;

                    baseDepth = std::clamp(
                        baseDepth,
                        0.90f,
                        4.2f
                    );

                    endDepth = std::clamp(
                        endDepth,
                        1.60f,
                        8.5f
                    );

                    if (wideFreshwater)
                    {
                        navigationProfile =
                            "WIDE FRESHWATER RIVER";

                        endDepth =
                            std::min(
                                endDepth * 1.12f,
                                9.5f
                            );
                    }

                    if (terminal)
                    {
                        navigationProfile =
                            "INLAND RIVER AND BASIN";
                    }
                }

                std::cout
                    << "\n[WATERWAY PROFILE]\n"
                    << "Class: "
                    << navigationProfile << '\n'
                    << "Nominal width: "
                    << baseRadius * 2.0f
                    << " - "
                    << endRadius * 2.0f << " m\n"
                    << "Nominal depth: "
                    << baseDepth
                    << " - "
                    << endDepth << " m\n"
                    << "Profile roll: "
                    << profileRoll * 100.0f << " %\n";

                const float phase =
                    random01() * 6.2831853f;

                std::cout
                    << "[HYDRAULICS]\n"
                    << "Catchment estimate: "
                    << catchmentKm2 << " km2\n"
                    << "Discharge index: "
                    << dischargeIndex << '\n'
                    << "Average grade: "
                    << meanSlope * 100.0f << " %\n"
                    << "Channel depth: "
                    << baseDepth << " - "
                    << endDepth << " m\n";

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
                        + 0.12f * std::sin(
                            point.distance * 0.021f + phase
                        )
                        + 0.075f * std::sin(
                            point.distance * 0.048f
                            + phase * 0.72f
                        )
                        + 0.045f * std::sin(
                            point.distance * 0.097f
                            + phase * 2.1f
                        );

                    const float development =
                        std::pow(t, 0.72f);

                    point.radius =
                        glm::mix(
                            baseRadius,
                            endRadius,
                            development
                        ) * variation;

                    const float localDepthVariation =
                        1.0f
                        + 0.12f * std::sin(
                            point.distance * 0.041f + phase
                        )
                        + 0.07f * std::sin(
                            point.distance * 0.083f
                        );

                    point.depth =
                        glm::mix(
                            baseDepth,
                            endDepth,
                            development
                        ) * localDepthVariation;

                    if (crossing)
                    {

                    // Reduce excessive depth fluctuations
                    // inside the main marine shipping corridor.

                    if (crossing)
                    {
                        const float desiredDepth =
                            glm::mix(
                                baseDepth,
                                endDepth,
                                development
                            );

                        const float desiredRadius =
                            glm::mix(
                                baseRadius,
                                endRadius,
                                development
                            );

                        point.depth = std::max(
                            point.depth,
                            desiredDepth * 0.90f
                        );

                        point.radius = std::max(
                            point.radius,
                            desiredRadius * 0.86f
                        );
                    }

                        const float entrance =
                            1.0f - glm::smoothstep(
                                0.0f, 0.16f, t
                            );

                        const float exit =
                            glm::smoothstep(
                                0.84f, 1.0f, t
                            );

                        const float mouth =
                            std::max(entrance, exit);

                        point.level =
                            -0.015f - mouth * 0.045f;

                        point.radius *=
                            1.0f + mouth * 0.28f;

                        point.depth *=
                            1.0f + mouth * 0.15f;

                        // Smooth transition into the natural ocean floor.
                        const float oceanDistance =
                            std::min(
                                point.distance,
                                totalLength - point.distance
                            );

                        const float existingGround =
                            heightAt(point.p);

                        const float naturalBedDepth =
                            std::max(
                                -existingGround,
                                0.1f
                            );

                        if (existingGround < 0.0f)
                        {
                            point.depth = glm::mix(
                                naturalBedDepth,
                                point.depth,
                                glm::smoothstep(
                                    0.0f,
                                    48.0f,
                                    oceanDistance
                                )
                            );
                        }

                    }

                    if (terminal)
                    {
                        const float pool =
                            glm::smoothstep(
                                0.81f,
                                0.98f,
                                t
                            );

                        const float basinSize =
                            4.0f
                            + hydraulicSize * 13.0f;

                        point.radius +=
                            pool * basinSize
                            * (
                                0.86f
                                + 0.14f * std::sin(
                                    point.distance * 0.082f
                                    + phase
                                )
                            );

                        point.depth +=
                            pool * hydraulicSize * 1.55f;
                    }

                    point.radius = std::max(
                        point.radius,
                        step * 1.55f
                    );

                    point.depth = std::max(
                        point.depth,
                        0.38f
                    );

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
                    << (crossing
                        ? "CROSS-ISLAND TIDAL CHANNEL"
                        : terminal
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
                            sample.tidal = crossing;

                            sample.estuary =
                                (!terminal && !crossing)
                                ? 1.0f - glm::smoothstep(
                                    25.0f,
                                    115.0f,
                                    totalLength - sample.along
                                )
                                : 0.0f;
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


                // Wider deep-water corridor for ship hulls.
                // Keep gradual bank transitions.

                const float deepCore =
                    sample.tidal
                    ? 0.34f
                    : 0.16f;

                const float bankEdge =
                    sample.tidal
                    ? 1.035f
                    : 1.05f;

                const float bedShape =
                    glm::smoothstep(
                        deepCore,
                        bankEdge,
                        d
                    );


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


                // Tidal water is rendered by the ocean.
                if (sample.tidal)
                    continue;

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
                    sample.estuary, 1.0f, 0.0f
                );

                surface.color = glm::vec3(
                    sample.tidal
                        ? -10000.0f - sample.along
                        : sample.along,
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


            // Only tidal channels may extend the original ocean.
            // Inland freshwater remains independent.

            if (hasMarineChannel)
            {
                std::vector<float> marineFloor(
                    terrain.size(),
                    1.0f
                );

                for (std::size_t i = 0; i < terrain.size(); ++i)
                {
                    if (oceanMask[i] != 0 || water[i].tidal)
                    {
                        marineFloor[i] =
                            terrain[i].position.y;
                    }
                }

                auto updatedOceanMask =
                    OceanConnectivity::generate(
                        marineFloor,
                        row,
                        row,
                        0.0f
                    );

                std::size_t connectedChannelSamples = 0;
                std::size_t isolatedChannelSamples = 0;

                for (std::size_t i = 0; i < terrain.size(); ++i)
                {
                    if (
                        water[i].tidal &&
                        terrain[i].position.y <= 0.0f
                    )
                    {
                        if (updatedOceanMask[i] != 0)
                        {
                            if (oceanMask[i] == 0)
                                ++connectedChannelSamples;
                        }
                        else
                        {
                            ++isolatedChannelSamples;
                        }
                    }
                }

                oceanMask.swap(updatedOceanMask);

                std::cout
                    << "\n[MARINE CHANNEL V2]\n"
                    << "Surface: UNIFIED OCEAN\n"
                    << "Connected new samples: "
                    << connectedChannelSamples << '\n'
                    << "Disconnected channel samples: "
                    << isolatedChannelSamples << '\n'
                    << "Duplicate tidal mesh: DISABLED\n";
            }


            if (!marineCenterline.empty())
            {
                auto finalGround = [&](glm::vec2 p)
                {
                    const float gx = std::clamp(
                        (p.x + half) / step,
                        0.0f,
                        static_cast<float>(resolution) - 0.0001f
                    );

                    const float gz = std::clamp(
                        (p.y + half) / step,
                        0.0f,
                        static_cast<float>(resolution) - 0.0001f
                    );

                    const int x = std::min(
                        static_cast<int>(gx),
                        resolution - 1
                    );

                    const int z = std::min(
                        static_cast<int>(gz),
                        resolution - 1
                    );

                    const float u = gx - x;
                    const float v = gz - z;

                    const int a = z * row + x;
                    const int b = a + 1;
                    const int c = a + row;
                    const int d = c + 1;

                    const float ha = terrain[a].position.y;
                    const float hb = terrain[b].position.y;
                    const float hc = terrain[c].position.y;
                    const float hd = terrain[d].position.y;

                    if (u + v <= 1.0f)
                    {
                        return ha
                            + (hb - ha) * u
                            + (hc - ha) * v;
                    }

                    return hd
                        + (hc - hd) * (1.0f - u)
                        + (hb - hd) * (1.0f - v);
                };

                float minimumCenterDepth = 100000.0f;
                float maximumCenterDepth = 0.0f;
                float minimumCorridorDepth = 100000.0f;

                float depthSum = 0.0f;

                std::size_t samples = 0;

                glm::vec2 shallowestPoint(0.0f);

                for (
                    std::size_t i = 1;
                    i < marineCenterline.size();
                    ++i
                )
                {
                    const glm::vec2 a = marineCenterline[i - 1];
                    const glm::vec2 b = marineCenterline[i];

                    const glm::vec2 segment = b - a;

                    const float length = glm::length(segment);

                    if (length < 0.001f)
                        continue;

                    const glm::vec2 side(
                        -segment.y / length,
                        segment.x / length
                    );

                    const int divisions =
                        std::max(
                            1,
                            static_cast<int>(
                                std::ceil(length / 2.0f)
                            )
                        );

                    for (int k = 0; k <= divisions; ++k)
                    {
                        const float t =
                            static_cast<float>(k)
                            / static_cast<float>(divisions);

                        const glm::vec2 center =
                            glm::mix(a, b, t);

                        const float centerDepth =
                            std::max(
                                -finalGround(center),
                                0.0f
                            );

                        if (centerDepth < minimumCenterDepth)
                        {
                            minimumCenterDepth = centerDepth;
                            shallowestPoint = center;
                        }

                        maximumCenterDepth = std::max(
                            maximumCenterDepth,
                            centerDepth
                        );

                        depthSum += centerDepth;
                        ++samples;

                        // Sample a 12 metre wide corridor.
                        for (int offset = -6; offset <= 6; offset += 2)
                        {
                            const glm::vec2 testPoint =
                                center
                                + side * static_cast<float>(offset);

                            const float depth =
                                std::max(
                                    -finalGround(testPoint),
                                    0.0f
                                );

                            minimumCorridorDepth = std::min(
                                minimumCorridorDepth,
                                depth
                            );
                        }
                    }
                }

                if (samples > 0)
                {
                    std::cout
                        << "\n[NAVIGATION ANALYSIS]\n"
                        << "Centerline samples: "
                        << samples << '\n'
                        << "Minimum center depth: "
                        << minimumCenterDepth << " m\n"
                        << "Average center depth: "
                        << depthSum / samples << " m\n"
                        << "Maximum center depth: "
                        << maximumCenterDepth << " m\n"
                        << "Minimum sampled 12m corridor depth: "
                        << minimumCorridorDepth << " m\n"
                        << "Shallowest center X: "
                        << shallowestPoint.x
                        << " Z: "
                        << shallowestPoint.y << '\n'
                        << "Indicative draft with 1.5m clearance: "
                        << std::max(
                            0.0f,
                            minimumCorridorDepth - 1.5f
                        )
                        << " m\n";
                }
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
