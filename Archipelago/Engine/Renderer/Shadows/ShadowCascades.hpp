#pragma once

#include "Engine/Renderer/Shadows/ShadowSettings.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>

#include <algorithm>
#include <array>
#include <cmath>

namespace Pelagos
{
    struct ShadowCascade
    {
        glm::mat4 lightView{1.0f};
        glm::mat4 lightProjection{1.0f};
        glm::mat4 lightViewProjection{1.0f};

        glm::vec3 receiverCenter{0.0f};
        glm::vec3 snappedCenter{0.0f};

        std::array<glm::vec3, 8> corners{};

        float nearDistance = 0.0f;
        float farDistance = 0.0f;

        float coverageNear = 0.0f;
        float blendStart = 0.0f;

        float radius = 0.0f;
        float worldUnitsPerTexel = 0.0f;

        bool valid = false;
    };

    class ShadowCascades
    {
    public:
        static constexpr int maxCascades = 4;

        void calculate(
            const glm::mat4& cameraView,
            const glm::mat4& cameraProjection,
            const glm::vec3& directionToSun,
            float cameraNear,
            const ShadowSettings& settings)
        {
            cascadeCount = 0;
            cascades = {};

            if (!settings.enabled())
                return;

            if (settings.cascadeCount > maxCascades ||
                settings.resolution < 16 ||
                !std::isfinite(cameraNear) ||
                cameraNear <= 0.0f)
            {
                return;
            }

            const float sunLength =
                glm::length(directionToSun);

            if (!std::isfinite(sunLength) ||
                sunLength < 0.00001f)
            {
                return;
            }

            if (!finiteMatrix(cameraView) ||
                !finiteMatrix(cameraProjection))
            {
                return;
            }

            const glm::mat4 inverseView =
                glm::inverse(cameraView);

            const glm::mat4 inverseProjection =
                glm::inverse(cameraProjection);

            if (!finiteMatrix(inverseView) ||
                !finiteMatrix(inverseProjection))
            {
                return;
            }

            const glm::vec3 sun =
                directionToSun / sunLength;

            const glm::vec3 up =
                std::abs(sun.y) > 0.98f ?
                glm::vec3(0.0f, 0.0f, 1.0f) :
                glm::vec3(0.0f, 1.0f, 0.0f);

            const glm::mat4 lightRotation =
                glm::lookAt(
                    glm::vec3(0.0f),
                    -sun,
                    up
                );

            float previousDistance = cameraNear;
            float previousBlendStart = cameraNear;

            for (int index = 0;
                 index < settings.cascadeCount;
                 ++index)
            {
                ShadowCascade& cascade =
                    cascades[index];

                const float farDistance =
                    settings.distances[index];

                if (!std::isfinite(farDistance) ||
                    farDistance <= previousDistance)
                {
                    cascadeCount = 0;
                    cascades = {};
                    return;
                }

                cascade.nearDistance =
                    previousDistance;

                cascade.farDistance =
                    farDistance;

                cascade.coverageNear =
                    index == 0 ?
                    cameraNear :
                    previousBlendStart;

                const float transition =
                    std::clamp(
                        settings.transitionFraction,
                        0.0f,
                        0.45f
                    );

                cascade.blendStart =
                    farDistance -
                    (farDistance - previousDistance) *
                    transition;

                if (!buildCascade(
                        cascade,
                        inverseView,
                        inverseProjection,
                        lightRotation,
                        settings))
                {
                    cascadeCount = 0;
                    cascades = {};
                    return;
                }

                previousDistance = farDistance;

                previousBlendStart =
                    cascade.blendStart;

                ++cascadeCount;
            }
        }

        int count() const
        {
            return cascadeCount;
        }

        const ShadowCascade& operator[](
            int index) const
        {
            return cascades.at(
                static_cast<std::size_t>(index)
            );
        }

        int selectCascade(
            float viewDepth) const
        {
            if (!std::isfinite(viewDepth) ||
                viewDepth < 0.0f)
            {
                return -1;
            }

            for (int i = 0; i < cascadeCount; ++i)
            {
                if (viewDepth <= cascades[i].farDistance)
                    return i;
            }

            return -1;
        }

    private:
        std::array<ShadowCascade, maxCascades> cascades{};

        int cascadeCount = 0;

        static bool finiteMatrix(
            const glm::mat4& matrix)
        {
            for (int column = 0; column < 4; ++column)
            {
                for (int row = 0; row < 4; ++row)
                {
                    if (!std::isfinite(matrix[column][row]))
                        return false;
                }
            }

            return true;
        }


        static bool buildCascade(
            ShadowCascade& cascade,
            const glm::mat4& inverseView,
            const glm::mat4& inverseProjection,
            const glm::mat4& lightRotation,
            const ShadowSettings& settings)
        {
            std::array<glm::vec3, 8> viewCorners{};

            glm::vec3 viewCenter(0.0f);

            int cornerIndex = 0;

            for (int layer = 0; layer < 2; ++layer)
            {
                const float depth =
                    layer == 0 ?
                    cascade.coverageNear :
                    cascade.farDistance;

                for (int y = 0; y < 2; ++y)
                {
                    for (int x = 0; x < 2; ++x)
                    {
                        const float ndcX =
                            x == 0 ? -1.0f : 1.0f;

                        const float ndcY =
                            y == 0 ? -1.0f : 1.0f;

                        const glm::vec4 nearPoint =
                            inverseProjection *
                            glm::vec4(
                                ndcX,
                                ndcY,
                                -1.0f,
                                1.0f
                            );

                        if (std::abs(nearPoint.w) < 0.000001f)
                            return false;

                        const glm::vec3 ray =
                            glm::vec3(nearPoint) /
                            nearPoint.w;

                        if (ray.z >= -0.000001f)
                            return false;

                        const glm::vec3 viewCorner =
                            ray * (depth / -ray.z);

                        viewCorners[cornerIndex] =
                            viewCorner;

                        cascade.corners[cornerIndex] =
                            glm::vec3(
                                inverseView *
                                glm::vec4(viewCorner, 1.0f)
                            );

                        viewCenter += viewCorner;

                        ++cornerIndex;
                    }
                }
            }

            viewCenter /= 8.0f;

            cascade.receiverCenter =
                glm::vec3(
                    inverseView *
                    glm::vec4(viewCenter, 1.0f)
                );

            float radius = 0.0f;

            for (const auto& corner : viewCorners)
            {
                radius = std::max(
                    radius,
                    glm::length(corner - viewCenter)
                );
            }

            if (!std::isfinite(radius) ||
                radius < 0.01f)
            {
                return false;
            }

            // Reserve space for filtering and texel snapping.

            const float resolution =
                static_cast<float>(
                    settings.resolution
                );

            const float paddingTexels =
                static_cast<float>(
                    std::max(
                        2,
                        settings.filterRadius + 2
                    )
                );

            const float usableFraction =
                1.0f -
                (2.0f * paddingTexels / resolution);

            if (usableFraction <= 0.0f)
                return false;

            radius /= usableFraction;

            // Quantize radius to avoid numerical fluctuations.

            radius =
                std::ceil(radius * 16.0f) / 16.0f;

            cascade.radius = radius;

            cascade.worldUnitsPerTexel =
                (radius * 2.0f) / resolution;

            const glm::vec3 lightCenter =
                glm::vec3(
                    lightRotation *
                    glm::vec4(
                        cascade.receiverCenter,
                        1.0f
                    )
                );

            const float texel =
                cascade.worldUnitsPerTexel;

            const float snappedX =
                std::round(lightCenter.x / texel) *
                texel;

            const float snappedY =
                std::round(lightCenter.y / texel) *
                texel;

            const glm::vec3 snappedLightCenter(
                snappedX,
                snappedY,
                lightCenter.z
            );

            cascade.snappedCenter =
                glm::transpose(glm::mat3(lightRotation)) *
                snappedLightCenter;

            const float casterMargin =
                std::max(
                    settings.casterMargin,
                    1.0f
                );

            const float cameraOffset =
                radius + casterMargin + 1.0f;

            const glm::vec3 lightEye(
                snappedX,
                snappedY,
                lightCenter.z + cameraOffset
            );

            cascade.lightView =
                glm::translate(
                    glm::mat4(1.0f),
                    -lightEye
                ) * lightRotation;

            const float nearPlane = 0.1f;

            const float farPlane =
                cameraOffset + radius + 2.0f;

            cascade.lightProjection =
                glm::ortho(
                    -radius,
                    radius,
                    -radius,
                    radius,
                    nearPlane,
                    farPlane
                );

            cascade.lightViewProjection =
                cascade.lightProjection *
                cascade.lightView;

            cascade.valid =
                finiteMatrix(
                    cascade.lightViewProjection
                );

            return cascade.valid;
        }
    };
}
