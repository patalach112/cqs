#pragma once

#include <glm/glm.hpp>

#include <cstdint>

namespace Archipelago
{
    enum class EnvironmentKind : std::uint8_t
    {
        Stone = 1,
        Boulder = 2,
        Shrub = 3,
        Tree = 4,
        FallenBranch = 5,
        Plant = 6
    };

    struct EnvironmentObjectId
    {
        std::uint32_t seed = 0;

        std::int32_t chunkX = 0;
        std::int32_t chunkZ = 0;

        std::uint32_t localIndex = 0;

        EnvironmentKind kind =
            EnvironmentKind::Stone;

        bool operator==(
            const EnvironmentObjectId&) const = default;
    };

    class EnvironmentRandom
    {
    public:
        static std::uint32_t hash(std::uint32_t value)
        {
            value ^= value >> 16;
            value *= 0x7feb352du;
            value ^= value >> 15;
            value *= 0x846ca68bu;
            value ^= value >> 16;

            return value;
        }

        static std::uint32_t chunkSeed(
            std::uint32_t seed,
            int x,
            int z,
            std::uint32_t salt)
        {
            const auto hx = hash(
                static_cast<std::uint32_t>(x)
                + 0x9E3779B9u
            );

            const auto hz = hash(
                static_cast<std::uint32_t>(z)
                + 0x85EBCA6Bu
            );

            return hash(
                seed ^
                hx ^
                (hz * 0xC2B2AE35u) ^
                salt
            );
        }

        static float next(std::uint32_t& state)
        {
            state = hash(
                state + 0x9E3779B9u
            );

            return static_cast<float>(
                state >> 8
            ) / 16777216.0f;
        }

        static float range(
            std::uint32_t& state,
            float low,
            float high)
        {
            return low + (high - low) * next(state);
        }
    };
}
