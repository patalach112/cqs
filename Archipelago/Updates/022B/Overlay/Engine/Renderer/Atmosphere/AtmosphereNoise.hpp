#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace Pelagos
{
    class AtmosphereNoise
    {
    public:
        static constexpr int resolution = 512;

        static std::vector<std::uint8_t> generate()
        {
            std::vector<std::uint8_t> pixels(
                resolution * resolution
            );

            for (int y = 0; y < resolution; ++y)
            {
                for (int x = 0; x < resolution; ++x)
                {
                    const float u =
                        static_cast<float>(x) /
                        static_cast<float>(resolution);

                    const float v =
                        static_cast<float>(y) /
                        static_cast<float>(resolution);

                    const float value =
                        sample(u, v);

                    pixels[y * resolution + x] =
                        static_cast<std::uint8_t>(
                            std::clamp(
                                value * 255.0f + 0.5f,
                                0.0f,
                                255.0f
                            )
                        );
                }
            }

            return pixels;
        }

        static float sample(float u, float v)
        {
            float total = 0.0f;
            float amplitude = 1.0f;
            float normalization = 0.0f;

            int frequency = 8;

            for (int octave = 0; octave < 6; ++octave)
            {
                const float value = periodicNoise(
                    u * frequency,
                    v * frequency,
                    frequency,
                    0x67124ABDu +
                    static_cast<std::uint32_t>(octave) *
                    0x9E3779B9u
                );

                total += value * amplitude;
                normalization += amplitude;

                amplitude *= 0.53f;
                frequency *= 2;
            }

            return total / normalization;
        }

    private:
        static std::uint32_t hash(
            std::uint32_t value)
        {
            value ^= value >> 16;
            value *= 0x7feb352du;
            value ^= value >> 15;
            value *= 0x846ca68bu;
            value ^= value >> 16;

            return value;
        }

        static float randomValue(
            int x,
            int y,
            std::uint32_t seed)
        {
            const std::uint32_t value =
                hash(
                    seed ^
                    static_cast<std::uint32_t>(x) *
                    0x9E3779B9u ^
                    static_cast<std::uint32_t>(y) *
                    0x85EBCA6Bu
                );

            return static_cast<float>(value >> 8) *
                (1.0f / 16777216.0f);
        }

        static float fade(float t)
        {
            return t * t * t *
                (t * (t * 6.0f - 15.0f) + 10.0f);
        }

        static int wrap(int value, int period)
        {
            const int result = value % period;

            return result < 0 ?
                result + period : result;
        }

        static float periodicNoise(
            float x,
            float y,
            int period,
            std::uint32_t seed)
        {
            const int ix =
                static_cast<int>(std::floor(x));

            const int iy =
                static_cast<int>(std::floor(y));

            const float fx =
                fade(x - std::floor(x));

            const float fy =
                fade(y - std::floor(y));

            const int x0 = wrap(ix, period);
            const int x1 = wrap(ix + 1, period);
            const int y0 = wrap(iy, period);
            const int y1 = wrap(iy + 1, period);

            const float a =
                randomValue(x0, y0, seed);

            const float b =
                randomValue(x1, y0, seed);

            const float c =
                randomValue(x0, y1, seed);

            const float d =
                randomValue(x1, y1, seed);

            const float top =
                a + (b - a) * fx;

            const float bottom =
                c + (d - c) * fx;

            return top + (bottom - top) * fy;
        }
    };
}
