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

            radiusX = range(901.8f, 1252.8f);
            radiusZ = range(561.6f, 1177.2f);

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
                    1447.2f,
                    1706.4f,
                    std::max(
                        std::abs(x),
                        std::abs(z)
                    )
                );


            if (inland <= 0.0f)
            {
                const float offshore =
                    -inland;

                if (offshore > 340.0f)
                {
                    return -38.0f;
                }

                const float shelfRegion =
                    fbm(
                        world * 0.00165f
                        + offset * 1.43f,
                        3
                    );

                const float shelfDetail =
                    fbm(
                        world * 0.0082f
                        + offset * 2.19f,
                        3
                    );

                const float underwaterRock =
                    fbm(
                        world * 0.025f
                        + offset * 3.71f,
                        2
                    );

                const float shelfStrength =
                    glm::smoothstep(
                        -0.42f,
                        0.43f,
                        shelfRegion
                    );

                const float shelfWidth =
                    glm::mix(
                        38.0f,
                        185.0f,
                        shelfStrength
                    );

                const float coastalSlope =
                    glm::mix(
                        0.255f,
                        0.065f,
                        shelfStrength
                    );

                const float coastalDepth =
                    offshore * coastalSlope;

                const float shelfDrop =
                    glm::smoothstep(
                        shelfWidth * 0.48f,
                        shelfWidth + 89.0f,
                        offshore
                    );

                const float bedMask =
                    glm::smoothstep(
                        7.0f,
                        47.0f,
                        offshore
                    );

                const float sandbanks =
                    shelfDetail
                    * 2.5f
                    * bedMask
                    * shelfStrength;

                const float rockDetail =
                    underwaterRock
                    * 0.95f
                    * bedMask;

                float depth =
                    coastalDepth
                    + shelfDrop * 25.0f
                    - sandbanks
                    - rockDetail;

                depth = std::clamp(
                    depth,
                    offshore * 0.028f,
                    38.0f
                );

                depth = glm::mix(
                    depth,
                    38.0f,
                    glm::smoothstep(
                        255.0f,
                        340.0f,
                        offshore
                    )
                );

                return glm::mix(
                    -38.0f,
                    -depth,
                    edge
                );
            }

            const float continental =
                fbm(
                    world * 0.00082f
                    + offset * 1.17f,
                    3
                );

            const float regional =
                fbm(
                    world * 0.0023f
                    + offset * 1.81f,
                    3
                );

            const float local =
                fbm(
                    world * 0.0085f
                    + offset * 2.31f,
                    2
                );

            const float micro =
                fbm(
                    world * 0.026f
                    + offset * 3.72f,
                    2
                );

            // Sea floor and gradual beach slope.
            const float beach =
                std::clamp(
                    inland * (2.4f / beachWidth),
                    0.0f,
                    2.4f
                );

            const float landTransition =
                glm::smoothstep(
                    beachWidth * 0.35f,
                    beachWidth + 48.0f,
                    inland
                );

            const float reliefTransition =
                glm::smoothstep(
                    beachWidth + 12.0f,
                    beachWidth + 155.0f,
                    inland
                );

            // Settlement-friendly natural plains.
            float plains =
                7.5f
                + continental * 2.8f
                + regional * 0.85f
                + local * 0.21f
                + micro * 0.045f;

            float relief = 0.0f;


            // Offset mountain belt instead of island-wide noise.
            const glm::vec2 rangeCenter(
                mountainCenter.x + baySide * 0.25f,
                mountainCenter.y + 0.12f
            );

            const glm::vec2 mountainPosition =
                q - rangeCenter
                + warp * 0.085f;

            const float mainRange = gaussian(
                mountainPosition,
                glm::vec2(0.46f, 0.29f)
            );

            const float secondaryRange = gaussian(
                mountainPosition
                - glm::vec2(0.18f, 0.29f),
                glm::vec2(0.32f, 0.25f)
            );

            const float thirdRange = gaussian(
                mountainPosition
                + glm::vec2(0.31f, 0.12f),
                glm::vec2(0.37f, 0.21f)
            );

            const float mountainField =
                mainRange * 0.71f
                + secondaryRange * 0.44f
                + thirdRange * 0.39f;

            // Broad valley with smooth sides.
            const float valleyCenter =
                -baySide * 0.22f
                + std::sin(
                    q.y * 3.25f
                    + mountainCenter.y * 4.0f
                ) * 0.13f
                + warp.x * 0.085f;

            const float valleyDistance =
                std::abs(q.x - valleyCenter);

            const float valleyMask =
                glm::smoothstep(
                    0.115f,
                    0.39f,
                    valleyDistance
                );

            const float regionNoise =
                continental * 0.72f
                + regional * 0.28f;

            const float hillRegion =
                glm::smoothstep(
                    -0.17f,
                    0.30f,
                    regionNoise
                );

            const float mountainDetail =
                1.0f
                + regional * 0.18f
                + local * 0.047f
                + micro * 0.009f;


            switch (type)
            {
                case IslandType::Lowlands:
                {
                    plains =
                        6.7f
                        + continental * 2.3f
                        + regional * 0.65f
                        + local * 0.16f
                        + micro * 0.04f;

                    relief =
                        hillRegion
                        * valleyMask
                        * 3.5f;

                    break;
                }

                case IslandType::CoastalPlains:
                {
                    plains =
                        4.85f
                        + continental * 1.45f
                        + regional * 0.42f
                        + local * 0.12f
                        + micro * 0.035f;

                    relief =
                        hillRegion
                        * valleyMask
                        * 1.9f;

                    break;
                }

                case IslandType::RollingHills:
                {
                    plains =
                        8.0f
                        + continental * 3.1f
                        + regional * 0.92f
                        + local * 0.23f;

                    const float rolling =
                        hillRegion
                        * hillRegion;

                    relief =
                        rolling
                        * valleyMask
                        * 24.0f
                        * (1.0f + regional * 0.16f);

                    break;
                }

                case IslandType::Highlands:
                {
                    plains =
                        9.5f
                        + continental * 3.2f
                        + regional * 1.1f
                        + local * 0.24f;

                    const float plateau =
                        glm::smoothstep(
                            0.085f,
                            0.68f,
                            mountainField
                        );

                    relief =
                        plateau
                        * valleyMask
                        * 64.0f
                        * mountainDetail;

                    relief +=
                        hillRegion
                        * valleyMask
                        * 12.0f;

                    break;
                }


                case IslandType::Mountainous:
                {
                    plains =
                        10.0f
                        + continental * 4.0f
                        + regional * 1.1f
                        + local * 0.26f;

                    const float massif =
                        std::pow(
                            std::max(
                                mountainField,
                                0.0f
                            ),
                            1.18f
                        );

                    const float foothills =
                        glm::smoothstep(
                            0.025f,
                            0.24f,
                            mountainField
                        );

                    relief =
                        massif
                        * mountainHeight
                        * mountainDetail
                        * (0.32f + valleyMask * 0.68f);

                    relief +=
                        foothills
                        * hillRegion
                        * 18.0f
                        * valleyMask;

                    break;
                }

                case IslandType::Volcanic:
                {
                    plains =
                        8.5f
                        + continental * 2.6f
                        + regional * 0.85f
                        + local * 0.20f;

                    const glm::vec2 volcano =
                        q - mountainCenter * 0.84f
                        + warp * 0.026f;

                    const float distance =
                        glm::length(volcano);

                    const float cone =
                        1.0f - glm::smoothstep(
                            0.04f,
                            0.69f,
                            distance
                        );

                    const float crater =
                        1.0f - glm::smoothstep(
                            0.025f,
                            0.132f,
                            distance
                        );

                    relief =
                        cone * mountainHeight
                        - crater
                        * mountainHeight
                        * 0.24f;

                    relief *=
                        1.0f
                        + regional * 0.068f
                        + local * 0.012f;

                    break;
                }
            }

            plains = std::max(
                plains,
                3.6f
            );

            relief = std::max(
                relief,
                0.0f
            );

            const float height =
                glm::mix(
                    beach,
                    plains,
                    landTransition
                )
                + relief * reliefTransition;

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
