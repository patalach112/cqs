#include "Updates/022B/AtmosphereNoise.hpp"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <iostream>

int main()
{
    using Noise = Pelagos::AtmosphereNoise;
    using Clock = std::chrono::steady_clock;

    const auto start = Clock::now();

    const auto pixels = Noise::generate();

    const auto finish = Clock::now();

    const double elapsed =
        std::chrono::duration<double, std::milli>(
            finish - start
        ).count();

    assert(
        pixels.size() ==
        Noise::resolution * Noise::resolution
    );

    const auto repeated =
        Noise::generate();

    assert(pixels == repeated);

    const auto minimum =
        *std::min_element(
            pixels.begin(),
            pixels.end()
        );

    const auto maximum =
        *std::max_element(
            pixels.begin(),
            pixels.end()
        );

    assert(maximum > minimum);
    assert(maximum - minimum > 70);

    double sum = 0.0;

    for (const auto pixel : pixels)
        sum += pixel;

    const double average =
        sum / static_cast<double>(pixels.size());

    assert(average > 65.0);
    assert(average < 195.0);

    double maximumSeamError = 0.0;

    for (int i = 0; i <= 512; ++i)
    {
        const float t =
            static_cast<float>(i) / 512.0f;

        const double seamX =
            std::abs(
                Noise::sample(0.0f, t) -
                Noise::sample(1.0f, t)
            );

        const double seamY =
            std::abs(
                Noise::sample(t, 0.0f) -
                Noise::sample(t, 1.0f)
            );

        maximumSeamError =
            std::max(
                maximumSeamError,
                std::max(seamX, seamY)
            );
    }

    assert(maximumSeamError < 0.0001);

    std::cout
        << "\n[ATMOSPHERE NOISE TEST]"
        << "\nResolution: "
        << Noise::resolution
        << " x "
        << Noise::resolution
        << "\nPixels: "
        << pixels.size()
        << "\nMinimum: "
        << static_cast<int>(minimum)
        << "\nMaximum: "
        << static_cast<int>(maximum)
        << "\nAverage: "
        << average
        << "\nMaximum seam error: "
        << maximumSeamError
        << "\nGeneration CPU: "
        << elapsed
        << " ms"
        << "\nDeterminism: PASSED"
        << "\nSeamless periodicity: PASSED"
        << "\n[ATMOSPHERE TEST] ALL TESTS PASSED\n";

    return 0;
}
