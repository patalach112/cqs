#include "Engine/Renderer/Shadows/ShadowCascades.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <iostream>
#include <random>

using namespace Pelagos;

int main()
{
    constexpr float nearPlane = 0.15f;

    const glm::vec3 standardSun =
        glm::normalize(
            glm::vec3(
                0.394f,
                0.359f,
                -0.846f
            )
        );

    const auto off =
        ShadowSettings::preset(
            ShadowQuality::Off
        );

    assert(!off.enabled());
    assert(off.depthMemoryMiB() == 0.0);

    ShadowCascades disabled;

    disabled.calculate(
        glm::mat4(1.0f),
        glm::mat4(1.0f),
        standardSun,
        nearPlane,
        off
    );

    assert(disabled.count() == 0);
    assert(disabled.selectCascade(10.0f) == -1);

    std::cout
        << "[CSM TEST] Disabled mode: PASSED\n";

    const std::array<ShadowQuality, 4> profiles{
        ShadowQuality::Low,
        ShadowQuality::Medium,
        ShadowQuality::High,
        ShadowQuality::Ultra
    };

    const std::array<double, 4> expectedMemory{
        8.0,
        27.0,
        64.0,
        144.0
    };

    std::mt19937 random(84729521u);

    std::uniform_real_distribution<float>
        position(-1700.0f, 1700.0f);

    std::uniform_real_distribution<float>
        altitude(1.0f, 750.0f);

    std::uniform_real_distribution<float>
        yaw(-3.14159265f, 3.14159265f);

    std::uniform_real_distribution<float>
        pitch(-1.45f, 1.45f);

    std::uniform_real_distribution<float>
        aspect(1.1f, 2.4f);

    std::uniform_real_distribution<float>
        fov(55.0f, 100.0f);

    int totalConfigurations = 0;
    int totalCascades = 0;
    int totalCorners = 0;

    float maximumNdc = 0.0f;
    float maximumSnapError = 0.0f;

    const auto start =
        std::chrono::steady_clock::now();

    for (std::size_t p = 0; p < profiles.size(); ++p)
    {
        const auto settings =
            ShadowSettings::preset(profiles[p]);

        assert(settings.enabled());

        assert(
            std::abs(
                settings.depthMemoryMiB() -
                expectedMemory[p]
            ) < 0.0001
        );

        for (int test = 0; test < 1000; ++test)
        {
            const glm::vec3 eye(
                position(random),
                altitude(random),
                position(random)
            );

            const float a = yaw(random);
            const float b = pitch(random);

            const glm::vec3 forward =
                glm::normalize(
                    glm::vec3(
                        std::cos(a) * std::cos(b),
                        std::sin(b),
                        std::sin(a) * std::cos(b)
                    )
                );

            const glm::mat4 view =
                glm::lookAt(
                    eye,
                    eye + forward,
                    glm::vec3(0.0f, 1.0f, 0.0f)
                );

            const glm::mat4 projection =
                glm::perspective(
                    glm::radians(fov(random)),
                    aspect(random),
                    nearPlane,
                    12000.0f
                );

            glm::vec3 sun = standardSun;

            if (test % 10 == 0)
            {
                sun = glm::normalize(
                    glm::vec3(
                        0.0001f,
                        1.0f,
                        0.0001f
                    )
                );
            }

            ShadowCascades cascades;

            cascades.calculate(
                view,
                projection,
                sun,
                nearPlane,
                settings
            );

            assert(
                cascades.count() ==
                settings.cascadeCount
            );

            ++totalConfigurations;

            for (int i = 0;
                 i < cascades.count();
                 ++i)
            {
                const auto& cascade =
                    cascades[i];

                assert(cascade.valid);
                assert(cascade.radius > 0.0f);

                assert(
                    cascade.worldUnitsPerTexel > 0.0f
                );

                assert(
                    cascade.farDistance >
                    cascade.nearDistance
                );

                assert(
                    cascade.blendStart <
                    cascade.farDistance
                );

                if (i > 0)
                {
                    assert(
                        cascade.coverageNear <=
                        cascades[i - 1].blendStart +
                        0.0001f
                    );
                }

                const float midpoint =
                    (
                        cascade.nearDistance +
                        cascade.farDistance
                    ) * 0.5f;

                assert(
                    cascades.selectCascade(
                        midpoint
                    ) == i
                );

                const glm::vec3 displacement =
                    cascade.snappedCenter -
                    cascade.receiverCenter;

                const float snapError =
                    glm::length(displacement) /
                    cascade.worldUnitsPerTexel;

                maximumSnapError =
                    std::max(
                        maximumSnapError,
                        snapError
                    );

                assert(snapError < 0.80f);

                for (const auto& corner : cascade.corners)
                {
                    const glm::vec4 clip =
                        cascade.lightViewProjection *
                        glm::vec4(corner, 1.0f);

                    const glm::vec3 ndc =
                        glm::vec3(clip) / clip.w;

                    assert(std::isfinite(ndc.x));
                    assert(std::isfinite(ndc.y));
                    assert(std::isfinite(ndc.z));

                    assert(std::abs(ndc.x) <= 1.0005f);
                    assert(std::abs(ndc.y) <= 1.0005f);
                    assert(std::abs(ndc.z) <= 1.0005f);

                    maximumNdc =
                        std::max(
                            maximumNdc,
                            std::max(
                                std::abs(ndc.x),
                                std::abs(ndc.y)
                            )
                        );

                    ++totalCorners;
                }

                ++totalCascades;
            }

            assert(
                cascades.selectCascade(
                    settings.maximumDistance() + 1.0f
                ) == -1
            );
        }

        std::cout
            << "[CSM TEST] Profile: "
            << settings.name()
            << " | Cascades: "
            << settings.cascadeCount
            << " | Resolution: "
            << settings.resolution
            << " | Memory: "
            << settings.depthMemoryMiB()
            << " MiB | PASSED\n";
    }

    const auto finish =
        std::chrono::steady_clock::now();

    const double elapsedMs =
        std::chrono::duration<double, std::milli>(
            finish - start
        ).count();

    std::cout
        << "\n[CSM STRESS TEST]"
        << "\nCamera configurations: "
        << totalConfigurations
        << "\nCalculated cascades: "
        << totalCascades
        << "\nVerified corners: "
        << totalCorners
        << "\nMaximum XY NDC: "
        << maximumNdc
        << "\nMaximum snapping displacement: "
        << maximumSnapError
        << " texels"
        << "\nTotal test CPU: "
        << elapsedMs
        << " ms"
        << "\nAverage complete test: "
        << elapsedMs / totalConfigurations
        << " ms\n";


    const auto medium =
        ShadowSettings::preset(
            ShadowQuality::Medium
        );

    const glm::mat4 projection =
        glm::perspective(
            glm::radians(75.0f),
            1920.0f / 1080.0f,
            nearPlane,
            12000.0f
        );

    std::array<float, 4> referenceRadius{};

    for (int degrees = 0; degrees < 360; ++degrees)
    {
        const float angle =
            glm::radians(
                static_cast<float>(degrees)
            );

        const glm::vec3 eye(
            -330.9f,
            6.4f,
            -305.5f
        );

        const glm::vec3 forward(
            std::cos(angle),
            0.0f,
            std::sin(angle)
        );

        const glm::mat4 view =
            glm::lookAt(
                eye,
                eye + forward,
                glm::vec3(0.0f, 1.0f, 0.0f)
            );

        ShadowCascades cascades;

        cascades.calculate(
            view,
            projection,
            standardSun,
            nearPlane,
            medium
        );

        assert(cascades.count() == 3);

        for (int i = 0; i < cascades.count(); ++i)
        {
            if (degrees == 0)
            {
                referenceRadius[i] =
                    cascades[i].radius;

                std::cout
                    << "[CSM REFERENCE] Cascade "
                    << i
                    << " | Range: "
                    << cascades[i].nearDistance
                    << " - "
                    << cascades[i].farDistance
                    << " m | Radius: "
                    << cascades[i].radius
                    << " m | Texel: "
                    << cascades[i].worldUnitsPerTexel
                    << " m\n";
            }

            assert(
                std::abs(
                    cascades[i].radius -
                    referenceRadius[i]
                ) < 0.0001f
            );
        }
    }

    std::cout
        << "[CSM TEST] Rotation radius stability: PASSED\n";

    ShadowCascades invalid;

    invalid.calculate(
        glm::mat4(1.0f),
        projection,
        glm::vec3(0.0f),
        nearPlane,
        medium
    );

    assert(invalid.count() == 0);

    std::cout
        << "[CSM TEST] Invalid sunlight rejection: PASSED\n";

    assert(totalConfigurations == 4000);
    assert(totalCascades == 13000);
    assert(totalCorners == 104000);

    std::cout
        << "[CSM TEST] ALL TESTS PASSED\n";

    return 0;
}
