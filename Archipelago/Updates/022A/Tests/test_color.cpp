#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

float contrast(float y)
{
    const float curve =
        y * (1.0f - y) *
        (2.0f * y - 1.0f);

    return y + curve * 0.245f;
}

float protect(float value)
{
    if (value <= 0.95f)
        return value;

    const float excess = value - 0.95f;

    return
        0.95f +
        excess / (1.0f + excess * 2.0f);
}

float sharpen(
    float center,
    float average,
    float minimum,
    float maximum,
    float strength)
{
    const float correction =
        std::clamp(
            (center - average) * strength,
            -0.032f,
            0.032f
        );

    const float allowance =
        (maximum - minimum) * 0.055f;

    return std::clamp(
        center + correction,
        minimum - allowance,
        maximum + allowance
    );
}

int main()
{
    float previous = -1.0f;

    for (int i = 0; i <= 10000; ++i)
    {
        const float value =
            static_cast<float>(i) / 10000.0f;

        const float result =
            protect(contrast(value));

        assert(std::isfinite(result));
        assert(result >= 0.0f);
        assert(result <= 1.0f);
        assert(result >= previous);

        previous = result;

        const float flat =
            sharpen(
                value,
                value,
                value,
                value,
                0.34f
            );

        assert(std::abs(flat - value) < 0.00001f);
    }

    assert(contrast(0.0f) == 0.0f);

    assert(
        std::abs(contrast(0.5f) - 0.5f)
        < 0.00001f
    );

    assert(contrast(0.25f) < 0.25f);
    assert(contrast(0.75f) > 0.75f);

    for (int a = 0; a <= 100; ++a)
    {
        for (int b = 0; b <= 100; ++b)
        {
            const float center = a * 0.01f;
            const float average = b * 0.01f;

            const float result =
                sharpen(
                    center,
                    average,
                    std::min(center, average),
                    std::max(center, average),
                    0.34f
                );

            assert(std::isfinite(result));

            assert(
                std::abs(result - center)
                <= 0.03201f
            );
        }
    }

    std::cout
        << "[COLOR TEST] Contrast monotonicity: PASSED\n"
        << "[COLOR TEST] Black preservation: PASSED\n"
        << "[COLOR TEST] Flat surface stability: PASSED\n"
        << "[COLOR TEST] Sharpen correction limits: PASSED\n"
        << "[COLOR TEST] Scalar tone range: PASSED\n"
        << "[COLOR TEST] ALL TESTS PASSED\n";

    return 0;
}
