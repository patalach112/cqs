#pragma once

#include <array>
#include <cstdint>
#include <cstdlib>
#include <string_view>

namespace Pelagos
{
    enum class ShadowQuality : std::uint8_t
    {
        Off = 0,
        Low = 1,
        Medium = 2,
        High = 3,
        Ultra = 4
    };

    struct ShadowSettings
    {
        static constexpr int maxCascades = 4;

        ShadowQuality quality =
            ShadowQuality::Medium;

        int cascadeCount = 3;
        int resolution = 1536;

        std::array<float, maxCascades> distances{
            24.0f,
            95.0f,
            320.0f,
            0.0f
        };

        std::array<int, maxCascades> updateIntervals{
            1, 2, 4, 1
        };

        float transitionFraction = 0.12f;

        float casterMargin = 450.0f;

        int filterRadius = 1;

        bool enabled() const
        {
            return cascadeCount > 0 &&
                   resolution > 0;
        }

        float maximumDistance() const
        {
            if (!enabled())
                return 0.0f;

            return distances[cascadeCount - 1];
        }

        double depthMemoryMiB() const
        {
            return
                static_cast<double>(resolution) *
                static_cast<double>(resolution) *
                static_cast<double>(cascadeCount) *
                4.0 /
                (1024.0 * 1024.0);
        }

        const char* name() const
        {
            switch (quality)
            {
                case ShadowQuality::Off:
                    return "OFF";

                case ShadowQuality::Low:
                    return "LOW";

                case ShadowQuality::Medium:
                    return "MEDIUM";

                case ShadowQuality::High:
                    return "HIGH";

                case ShadowQuality::Ultra:
                    return "ULTRA";
            }

            return "UNKNOWN";
        }

        static ShadowSettings preset(
            ShadowQuality selected)
        {
            ShadowSettings settings;

            settings.quality = selected;

            switch (selected)
            {
                case ShadowQuality::Off:

                    settings.cascadeCount = 0;
                    settings.resolution = 0;
                    settings.distances = {0, 0, 0, 0};
                    settings.updateIntervals = {1, 1, 1, 1};

                    break;

                case ShadowQuality::Low:

                    settings.cascadeCount = 2;
                    settings.resolution = 1024;

                    settings.distances = {
                        28.0f,
                        120.0f,
                        0.0f,
                        0.0f
                    };

                    settings.updateIntervals = {
                        1, 4, 1, 1
                    };

                    settings.filterRadius = 1;

                    break;

                case ShadowQuality::Medium:

                    settings.cascadeCount = 3;
                    settings.resolution = 1536;

                    settings.distances = {
                        24.0f,
                        95.0f,
                        320.0f,
                        0.0f
                    };

                    settings.updateIntervals = {
                        1, 2, 4, 1
                    };

                    settings.filterRadius = 1;

                    break;

                case ShadowQuality::High:

                    settings.cascadeCount = 4;
                    settings.resolution = 2048;

                    settings.distances = {
                        20.0f,
                        70.0f,
                        220.0f,
                        700.0f
                    };

                    settings.updateIntervals = {
                        1, 2, 4, 8
                    };

                    settings.filterRadius = 2;

                    break;

                case ShadowQuality::Ultra:

                    settings.cascadeCount = 4;
                    settings.resolution = 3072;

                    settings.distances = {
                        25.0f,
                        100.0f,
                        350.0f,
                        1000.0f
                    };

                    settings.updateIntervals = {
                        1, 1, 2, 4
                    };

                    settings.filterRadius = 2;

                    break;
            }

            return settings;
        }

        static ShadowSettings fromEnvironment()
        {
            const char* value =
                std::getenv("ARCH_SHADOWS");

            if (!value)
                return preset(ShadowQuality::Medium);

            const std::string_view text(value);

            if (text == "0" || text == "OFF")
                return preset(ShadowQuality::Off);

            if (text == "1" || text == "LOW")
                return preset(ShadowQuality::Low);

            if (text == "2" || text == "MEDIUM")
                return preset(ShadowQuality::Medium);

            if (text == "3" || text == "HIGH")
                return preset(ShadowQuality::High);

            if (text == "4" || text == "ULTRA")
                return preset(ShadowQuality::Ultra);

            return preset(ShadowQuality::Medium);
        }
    };
}
