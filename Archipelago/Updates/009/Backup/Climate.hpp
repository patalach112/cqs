#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>

namespace Archipelago
{
    struct Climate
    {
        float temperature = 18.0f;
        float humidity = 0.65f;
        float variation = 0.5f;
        float offsetX = 0.0f;
        float offsetZ = 0.0f;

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

        static float random01(
            std::uint32_t x
        )
        {
            return static_cast<float>(
                hash(x) >> 8
            ) / 16777216.0f;
        }

        static Climate generate(
            std::uint32_t seed
        )
        {
            Climate result;

            const float latitude =
                random01(seed ^ 0xC15A7A31u);

            const float precipitation =
                random01(seed ^ 0x82A391BCu);

            result.temperature =
                -8.0f + latitude * 43.0f;

            result.humidity =
                0.08f + precipitation * 0.89f;

            result.variation =
                0.65f
                + random01(seed ^ 0x49AF351Du)
                * 0.70f;

            result.offsetX =
                random01(seed ^ 0xAB1967CFu)
                * 400.0f;

            result.offsetZ =
                random01(seed ^ 0x4D2819BCu)
                * 400.0f;

            return result;
        }

        float temperatureAtHeight(
            float elevation
        ) const
        {
            return temperature
                - std::max(elevation, 0.0f)
                * 0.0065f;
        }

        const char* profile() const
        {
            if (temperature < 2.0f)
                return "TUNDRA";

            if (humidity < 0.18f)
                return "ARID";

            if (temperature < 12.0f)
                return "COLD MEADOW";

            if (
                temperature > 24.0f
                && humidity > 0.70f
            )
                return "TROPICAL";

            if (
                temperature > 22.0f
                && humidity < 0.42f
            )
                return "SAVANNA";

            if (humidity > 0.72f)
                return "WET MEADOW";

            if (humidity < 0.42f)
                return "DRY GRASSLAND";

            return "TEMPERATE MEADOW";
        }

        void print() const
        {
            std::cout
                << "\n========== CLIMATE ==========\n"
                << "Profile: " << profile() << '\n'
                << "Temperature: "
                << temperature << " C\n"
                << "Humidity: "
                << humidity * 100.0f << " %\n"
                << "Variation: "
                << variation << '\n'
                << "=============================\n";
        }
    };
}
