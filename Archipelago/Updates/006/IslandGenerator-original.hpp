#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Archipelago
{
    enum class IslandType
    {
        Lowlands,
        CoastalPlains,
        RollingHills,
        Highlands,
        Mountainous,
        Volcanic
    };

    class IslandGenerator
    {
    public:
        explicit IslandGenerator(std::uint32_t seed)
        {
            state = hash(seed ^ 0x91E10DA5u);

            const float roll = random01();

            if (roll < 0.25f)
                type = IslandType::Lowlands;
            else if (roll < 0.40f)
                type = IslandType::CoastalPlains;
            else if (roll < 0.65f)
                type = IslandType::RollingHills;
            else if (roll < 0.80f)
                type = IslandType::Highlands;
            else if (roll < 0.95f)
                type = IslandType::Mountainous;
            else
                type = IslandType::Volcanic;

            offset.x = random01() * 160.0f;
            offset.y = random01() * 160.0f;

            radiusX = range(668.0f, 928.0f);
            radiusZ = range(416.0f, 872.0f);

            const float angle = range(
                0.0f,
                6.2831853f
            );

            cosAngle = std::cos(angle);
            sinAngle = std::sin(angle);

            mountainCenter.x = range(
                -0.31f, 0.31f
            );

            mountainCenter.y = range(
                -0.25f, 0.25f
            );

            mountainHeight = range(
                145.0f, 310.0f
            );

            coastRoughness = range(
                0.12f, 0.32f
            );

            beachWidth = range(
                22.0f, 48.0f
            );

            if (type == IslandType::CoastalPlains)
            {
                beachWidth *= 1.55f;
            }

            baySide = random01() < 0.5f
                ? -1.0f : 1.0f;

            bayDepth = range(
                0.05f, 0.42f
            );
        }

        const char* typeName() const
        {
            switch (type)
            {
                case IslandType::Lowlands:
                    return "LOWLANDS";

                case IslandType::CoastalPlains:
                    return "COASTAL PLAINS";

                case IslandType::RollingHills:
                    return "ROLLING HILLS";

                case IslandType::Highlands:
                    return "HIGHLANDS";

                case IslandType::Mountainous:
                    return "MOUNTAINOUS";

                case IslandType::Volcanic:
                    return "VOLCANIC";
            }

            return "UNKNOWN";
        }

        static float fbm(
            glm::vec2 p,
            int octaves
        )
        {
            float value = 0.0f;
            float amplitude = 0.5f;

            for (int i = 0; i < octaves; ++i)
            {
                value +=
                    glm::simplex(p) * amplitude;

                p = glm::vec2(
                    0.8f * p.x - 0.6f * p.y,
                    0.6f * p.x + 0.8f * p.y
                ) * 2.01f;

                amplitude *= 0.47f;
            }

            return value;
        }

        float heightAt(float x, float z) const
        {
            const glm::vec2 world(x, z);

            const glm::vec2 rotated(
                cosAngle * x - sinAngle * z,
                sinAngle * x + cosAngle * z
            );

            glm::vec2 q(
                rotated.x / radiusX,
                rotated.y / radiusZ
            );

            const glm::vec2 p =
                world * 0.00085f + offset;

            const glm::vec2 warp(
                fbm(p + glm::vec2(13.7f, 3.2f), 3),
                fbm(p + glm::vec2(6.3f, 21.7f), 3)
            );

            const glm::vec2 shape =
                q + warp * 0.17f;

            const float coastNoise =
                fbm(p * 1.8f, 4);

            const float fineCoast =
                fbm(p * 6.0f, 3);

            float boundary =
                1.0f
                + coastNoise * coastRoughness
                + fineCoast * 0.044f;

            const float bay = gaussian(
                shape - glm::vec2(
                    baySide * 0.87f,
                    0.18f
                ),
                glm::vec2(0.27f, 0.35f)
            );

            boundary -= bay * bayDepth;

            const float peninsula = gaussian(
                shape - glm::vec2(
                    -baySide * 0.72f,
                    -0.42f
                ),
                glm::vec2(0.49f, 0.19f)
            );

            boundary += peninsula * 0.24f;

            const float inland =
                (boundary - glm::length(shape))
                * std::min(radiusX, radiusZ);

            const float edge =
                1.0f - glm::smoothstep(
                    1072.0f,
                    1264.0f,
                    std::max(
                        std::abs(x),
                        std::abs(z)
                    )
                );

            if (inland < -42.0f)
            {
                return glm::mix(
                    -38.0f,
                    std::max(
                        -38.0f,
                        inland * 0.37f + 7.14f
                    ),
                    edge
                );
            }

            const float smallNoise =
                fbm(p * 7.0f, 3);

            const float largeNoise =
                fbm(p * 1.12f, 4);

            const float mediumNoise =
                fbm(p * 2.8f, 3);

            const float beachHeight =
                std::clamp(
                    inland * (2.8f / beachWidth),
                    -8.4f,
                    3.1f
                );

            const float underwater =
                inland * 0.20f;

            const float shore =
                glm::mix(
                    underwater,
                    beachHeight,
                    glm::smoothstep(
                        -20.0f,
                        0.0f,
                        inland
                    )
                );

            const float landMask =
                glm::smoothstep(
                    0.0f,
                    beachWidth + 22.0f,
                    inland
                );

            const float reliefMask =
                glm::smoothstep(
                    beachWidth * 0.55f,
                    beachWidth + 125.0f,
                    inland
                );

            float baseHeight = 4.5f;

            float relief = 0.0f;

            switch (type)
            {
                case IslandType::Lowlands:
                {
                    baseHeight =
                        5.2f
                        + largeNoise * 1.8f
                        + mediumNoise * 0.8f
                        + smallNoise * 0.18f;

                    break;
                }

                case IslandType::CoastalPlains:
                {
                    baseHeight =
                        3.8f
                        + largeNoise * 1.15f
                        + mediumNoise * 0.55f
                        + smallNoise * 0.16f;

                    break;
                }

                case IslandType::RollingHills:
                {
                    baseHeight =
                        5.5f
                        + mediumNoise * 1.8f
                        + smallNoise * 0.32f;

                    const float hills =
                        glm::smoothstep(
                            -0.52f,
                            0.65f,
                            largeNoise
                        );

                    relief =
                        hills * 38.0f
                        + mediumNoise * 2.2f;

                    break;
                }

                case IslandType::Highlands:
                {
                    baseHeight =
                        6.0f
                        + mediumNoise * 2.0f
                        + smallNoise * 0.35f;

                    const float upland =
                        glm::smoothstep(
                            -0.42f,
                            0.52f,
                            largeNoise
                        );

                    relief =
                        upland * 92.0f
                        + mediumNoise * 4.5f;

                    break;
                }

                case IslandType::Mountainous:
                {
                    baseHeight =
                        6.0f
                        + mediumNoise * 2.0f
                        + smallNoise * 0.45f;

                    const glm::vec2 m =
                        q - mountainCenter
                        + warp * 0.055f;

                    const float mainRange =
                        gaussian(
                            m,
                            glm::vec2(
                                0.49f,
                                0.39f
                            )
                        );

                    const float secondary =
                        gaussian(
                            m - glm::vec2(
                                0.29f,
                                0.27f
                            ),
                            glm::vec2(
                                0.36f,
                                0.32f
                            )
                        );

                    const float foothills =
                        gaussian(
                            m + glm::vec2(
                                0.38f,
                                0.17f
                            ),
                            glm::vec2(
                                0.42f,
                                0.31f
                            )
                        );

                    const float mass =
                        mainRange * 0.75f
                        + secondary * 0.42f
                        + foothills * 0.31f;

                    const float variation =
                        1.0f
                        + largeNoise * 0.23f
                        + mediumNoise * 0.09f;

                    relief =
                        mass
                        * mountainHeight
                        * variation;

                    relief +=
                        smallNoise
                        * mass
                        * 1.4f;

                    break;
                }

                case IslandType::Volcanic:
                {
                    baseHeight =
                        5.0f
                        + mediumNoise * 1.5f
                        + smallNoise * 0.32f;

                    const glm::vec2 m =
                        q - mountainCenter * 0.53f
                        + warp * 0.034f;

                    const float distance =
                        glm::length(m);

                    const float cone =
                        1.0f - glm::smoothstep(
                            0.035f,
                            0.76f,
                            distance
                        );

                    const float crater =
                        1.0f - glm::smoothstep(
                            0.025f,
                            0.145f,
                            distance
                        );

                    relief =
                        cone * mountainHeight
                        - crater * mountainHeight
                        * 0.23f;

                    relief +=
                        mediumNoise * cone * 4.0f;

                    break;
                }
            }


            // Local terrain features in world-space meters.
            const float regionalDetail =
                fbm(
                    world * 0.0052f
                    + offset * 1.73f,
                    4
                );

            const float localDetail =
                fbm(
                    world * 0.019f
                    + offset * 2.31f,
                    3
                );

            const float groundDetail =
                fbm(
                    world * 0.051f
                    + offset * 3.17f,
                    2
                );

            float detailStrength = 1.0f;

            switch (type)
            {
                case IslandType::Lowlands:
                    detailStrength = 0.65f;
                    break;

                case IslandType::CoastalPlains:
                    detailStrength = 0.38f;
                    break;

                case IslandType::RollingHills:
                    detailStrength = 1.6f;
                    break;

                case IslandType::Highlands:
                    detailStrength = 3.0f;
                    break;

                case IslandType::Mountainous:
                    detailStrength = 3.8f;
                    break;

                case IslandType::Volcanic:
                    detailStrength = 2.3f;
                    break;
            }

            const float naturalDetail =
                regionalDetail * 3.4f
                + localDetail * 1.25f
                + groundDetail * 0.36f;

            const float detailMask =
                glm::smoothstep(
                    beachWidth,
                    beachWidth + 60.0f,
                    inland
                );

            relief +=
                naturalDetail
                * detailStrength
                * detailMask;

            const float height =
                glm::mix(
                    shore,
                    baseHeight,
                    landMask
                )
                + relief * reliefMask;

            return glm::mix(
                -38.0f,
                height,
                edge
            );
        }

    private:
        IslandType type = IslandType::Lowlands;

        std::uint32_t state = 0;

        glm::vec2 offset{0.0f};
        glm::vec2 mountainCenter{0.0f};

        float radiusX = 200.0f;
        float radiusZ = 150.0f;

        float cosAngle = 1.0f;
        float sinAngle = 0.0f;

        float mountainHeight = 60.0f;
        float coastRoughness = 0.2f;
        float beachWidth = 24.0f;

        float baySide = 1.0f;
        float bayDepth = 0.0f;

        static std::uint32_t hash(
            std::uint32_t x
        )
        {
            x ^= x >> 16;
            x *= 0x7feb352du;
            x ^= x >> 15;
            x *= 0x846ca68bu;
            x ^= x >> 16;

            return x;
        }

        float random01()
        {
            state = hash(
                state + 0x9E3779B9u
            );

            return static_cast<float>(
                state >> 8
            ) / 16777216.0f;
        }

        float range(float minimum, float maximum)
        {
            return minimum
                + random01()
                * (maximum - minimum);
        }

        static float gaussian(
            glm::vec2 point,
            glm::vec2 width
        )
        {
            const glm::vec2 p =
                point / width;

            return std::exp(
                -glm::dot(p, p)
            );
        }
    };
}
