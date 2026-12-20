#pragma once

#include "Game/World/Physics/TerrainSurface.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>

namespace Archipelago
{
    enum class ShoreHabitat : std::uint8_t
    {
        Inland,
        DeepWater,
        FreshwaterShallows,
        FreshwaterBank,
        WetMeadow,
        MarineShallows,
        MarineBeach,
        CoastalDunes,
        SteepBank
    };

    struct ShoreSample
    {
        ShoreHabitat habitat = ShoreHabitat::Inland;

        float ground = 0.0f;
        float waterLevel = 0.0f;
        float waterDepth = 0.0f;

        float distanceToWater = 100000.0f;
        float relativeHeight = 0.0f;

        float temperature = 0.0f;
        float moisture = 0.0f;
        float slopeSuitability = 0.0f;

        float reedSuitability = 0.0f;
        float cattailSuitability = 0.0f;
        float wetGrassSuitability = 0.0f;
        float duneGrassSuitability = 0.0f;

        bool valid = false;
        bool nearWater = false;
        bool submerged = false;
        bool marine = false;
    };

    class ShorelineEcology
    {
    private:
        static float saturate(float value)
        {
            return std::clamp(value, 0.0f, 1.0f);
        }

        static float smooth(
            float lower,
            float upper,
            float value)
        {
            const float t = saturate(
                (value - lower) / (upper - lower));

            return t * t * (3.0f - 2.0f * t);
        }

        static constexpr std::array<float, 6> radii{
            0.75f,
            1.50f,
            3.00f,
            5.00f,
            8.00f,
            12.00f
        };

        static constexpr std::array<
            std::array<float, 2>, 8> directions{{
            {{ 1.0f, 0.0f}},
            {{-1.0f, 0.0f}},
            {{ 0.0f, 1.0f}},
            {{ 0.0f,-1.0f}},
            {{ 0.70710678f, 0.70710678f}},
            {{-0.70710678f, 0.70710678f}},
            {{ 0.70710678f,-0.70710678f}},
            {{-0.70710678f,-0.70710678f}}
        }};

    public:
        static ShoreSample sample(
            const TerrainSurface& terrain,
            float x,
            float z,
            float climateTemperature,
            float climateHumidity)
        {
            ShoreSample result;

            if (!terrain.valid() ||
                !terrain.contains(x, z, 0.5f))
            {
                return result;
            }

            result.valid = true;

            result.ground = terrain.heightAt(x, z);

            result.temperature =
                climateTemperature
                - std::max(result.ground, 0.0f)
                    * 0.0065f;

            const float humidity =
                saturate(climateHumidity);

            const auto normal =
                terrain.normalAt(x, z);

            result.slopeSuitability =
                smooth(0.75f, 0.975f, normal.y);

            const auto localWater =
                terrain.waterAt(x, z);

            if (localWater.present)
            {
                result.nearWater = true;
                result.submerged = true;
                result.marine = localWater.ocean;

                result.waterLevel = localWater.level;
                result.waterDepth = localWater.depth;
                result.distanceToWater = 0.0f;

                result.relativeHeight =
                    result.ground - localWater.level;
            }
            else
            {
                for (const float radius : radii)
                {
                    bool found = false;

                    float bestDifference =
                        std::numeric_limits<float>::max();

                    for (const auto& direction : directions)
                    {
                        const float sx =
                            x + direction[0] * radius;

                        const float sz =
                            z + direction[1] * radius;

                        if (!terrain.contains(sx, sz))
                            continue;

                        const auto water =
                            terrain.waterAt(sx, sz);

                        if (!water.present)
                            continue;

                        const float difference =
                            std::abs(result.ground - water.level);

                        if (difference >= bestDifference)
                            continue;

                        bestDifference = difference;

                        result.waterLevel = water.level;
                        result.marine = water.ocean;

                        result.distanceToWater = radius;

                        found = true;
                    }

                    if (found)
                    {
                        result.nearWater = true;

                        result.relativeHeight =
                            result.ground - result.waterLevel;

                        break;
                    }
                }
            }

            result.moisture = humidity;

            if (!result.nearWater)
                return result;

            const float proximity =
                1.0f - smooth(
                    0.0f,
                    12.0f,
                    result.distanceToWater);

            const float verticalInfluence =
                1.0f - smooth(
                    0.10f,
                    3.50f,
                    std::max(result.relativeHeight, 0.0f));

            const float waterInfluence =
                proximity * verticalInfluence;

            result.moisture = saturate(
                humidity +
                (1.0f - humidity) *
                waterInfluence *
                (result.marine ? 0.55f : 0.95f));

            if (result.submerged &&
                result.waterDepth > 0.85f)
            {
                result.habitat = ShoreHabitat::DeepWater;
                return result;
            }

            if (normal.y < 0.75f)
            {
                result.habitat = ShoreHabitat::SteepBank;
                return result;
            }

            const float warmth =
                smooth(-5.0f, 12.0f, result.temperature);

            const float heatStress =
                1.0f - smooth(
                    37.0f,
                    48.0f,
                    result.temperature);

            const float climate =
                warmth * heatStress;

            const float slope =
                result.slopeSuitability;

            const float relative =
                result.relativeHeight;

            if (result.marine)
            {
                if (result.submerged)
                {
                    result.habitat =
                        ShoreHabitat::MarineShallows;

                    return result;
                }

                if (relative < 0.0f ||
                    relative > 4.0f)
                    return result;

                if (relative < 0.9f)
                {
                    result.habitat =
                        ShoreHabitat::MarineBeach;
                }
                else
                {
                    result.habitat =
                        ShoreHabitat::CoastalDunes;
                }

                const float aboveWash =
                    smooth(0.35f, 1.25f, relative);

                const float altitude =
                    1.0f - smooth(2.2f, 4.0f, relative);

                result.duneGrassSuitability =
                    saturate(
                        climate *
                        slope *
                        aboveWash *
                        altitude *
                        proximity *
                        (0.45f + humidity * 0.55f));

                return result;
            }

            if (result.submerged)
            {
                result.habitat =
                    ShoreHabitat::FreshwaterShallows;

                const float depth = result.waterDepth;

                const float reedDepth =
                    1.0f - smooth(0.30f, 0.85f, depth);

                const float cattailDepth =
                    1.0f - smooth(0.22f, 0.60f, depth);

                result.reedSuitability =
                    saturate(
                        slope * climate * reedDepth *
                        result.moisture);

                result.cattailSuitability =
                    saturate(
                        slope * climate * cattailDepth *
                        result.moisture *
                        smooth(
                            0.15f,
                            0.80f,
                            result.moisture));

                return result;
            }

            if (relative < -0.15f ||
                relative > 3.50f)
                return result;

            if (result.distanceToWater <= 3.0f &&
                relative <= 1.10f)
            {
                result.habitat =
                    ShoreHabitat::FreshwaterBank;
            }
            else
            {
                result.habitat =
                    ShoreHabitat::WetMeadow;
            }

            const float bankProximity =
                1.0f - smooth(
                    0.7f,
                    4.0f,
                    result.distanceToWater);

            result.reedSuitability =
                saturate(
                    slope *
                    climate *
                    result.moisture *
                    bankProximity *
                    (1.0f - smooth(
                        0.12f,
                        0.95f,
                        relative)));

            result.cattailSuitability =
                saturate(
                    slope *
                    climate *
                    result.moisture *
                    bankProximity *
                    (1.0f - smooth(
                        0.08f,
                        0.48f,
                        relative)));

            result.wetGrassSuitability =
                saturate(
                    slope *
                    climate *
                    result.moisture *
                    proximity *
                    (1.0f - smooth(
                        0.65f,
                        3.50f,
                        relative)));

            return result;
        }
    };
}
