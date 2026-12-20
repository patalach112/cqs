#pragma once

#include <array>
#include <charconv>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <random>
#include <system_error>

namespace Archipelago
{
    class WorldSeed
    {
    private:
        static std::mt19937 createGenerator()
        {
            const auto now =
                static_cast<std::uint64_t>(
                    std::chrono::high_resolution_clock::now()
                        .time_since_epoch()
                        .count()
                );

            const auto steady =
                static_cast<std::uint64_t>(
                    std::chrono::steady_clock::now()
                        .time_since_epoch()
                        .count()
                );

            std::array<std::uint32_t, 12> entropy{};

            entropy[0] = static_cast<std::uint32_t>(now);
            entropy[1] = static_cast<std::uint32_t>(now >> 32);
            entropy[2] = static_cast<std::uint32_t>(steady);
            entropy[3] = static_cast<std::uint32_t>(steady >> 32);

            try
            {
                std::random_device device;

                for (std::size_t i = 4; i < entropy.size(); ++i)
                {
                    entropy[i] = device();
                }
            }
            catch (...)
            {
                std::cout
                    << "[WORLD SEED] Clock-based fallback enabled.\n";
            }

            std::seed_seq sequence(
                entropy.begin(),
                entropy.end()
            );

            return std::mt19937(sequence);
        }

    public:
        static std::uint32_t next(std::uint32_t previous)
        {
            static std::mt19937 generator =
                createGenerator();

            std::uint32_t value = 0;

            do
            {
                value = static_cast<std::uint32_t>(
                    generator()
                );
            }
            while (value == 0 || value == previous);

            std::cout
                << "\n[WORLD SEED]\n"
                << "Generation mode: RANDOM\n"
                << "Previous seed: " << previous << '\n'
                << "New seed: " << value << '\n';

            return value;
        }

        static std::uint32_t initial()
        {
            const char* forced =
                std::getenv("ARCH_SEED");

            if (forced != nullptr && *forced != '\0')
            {
                std::uint32_t value = 0;

                const char* end =
                    forced + std::strlen(forced);

                const auto parsed =
                    std::from_chars(
                        forced,
                        end,
                        value
                    );

                if (
                    parsed.ec == std::errc{} &&
                    parsed.ptr == end
                )
                {
                    std::cout
                        << "\n[WORLD SEED]\n"
                        << "Generation mode: FIXED\n"
                        << "Seed: " << value << '\n';

                    return value;
                }

                std::cout
                    << "[WORLD SEED] Invalid ARCH_SEED value.\n";
            }

            return next(0);
        }
    };
}
