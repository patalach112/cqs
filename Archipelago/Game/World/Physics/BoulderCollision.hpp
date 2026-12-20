#pragma once

#include "Game/World/Physics/BoulderShape.hpp"

#include <glm/glm.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <utility>
#include <vector>

namespace Archipelago
{
    class BoulderCollision
    {
    public:
        static constexpr float playerRadius = 0.30f;

        static constexpr float playerHeight = 1.82f;
        static constexpr float crouchingHeight = 1.22f;

        static constexpr float contactTolerance = 0.003f;

        void clear()
        {
            chunks.clear();
            shapes.clear();

            initialized = false;

            revision = 0;
            cachedSeed = 0;

            centerX = 0;
            centerZ = 0;
        }

        void prepare(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            const glm::vec3& position)
        {
            if (!terrain.valid())
            {
                clear();
                return;
            }

            const int x = chunkAt(position.x);
            const int z = chunkAt(position.z);

            const bool newWorld =
                !initialized ||
                revision != terrain.generation() ||
                cachedSeed != seed;

            if (newWorld)
            {
                chunks.clear();
                shapes.clear();

                revision = terrain.generation();
                cachedSeed = seed;
            }

            if (!newWorld &&
                x == centerX &&
                z == centerZ)
            {
                return;
            }

            centerX = x;
            centerZ = z;

            for (auto it = chunks.begin();
                 it != chunks.end();)
            {
                const int dx =
                    std::abs(it->first.first - x);

                const int dz =
                    std::abs(it->first.second - z);

                if (dx > 1 || dz > 1)
                    it = chunks.erase(it);
                else
                    ++it;
            }

            for (int dz = -1; dz <= 1; ++dz)
            {
                for (int dx = -1; dx <= 1; ++dx)
                {
                    const int cx = x + dx;
                    const int cz = z + dz;

                    const Key key{cx, cz};

                    if (chunks.contains(key))
                        continue;

                    auto& destination = chunks[key];

                    const auto objects =
                        StoneGenerator::generate(
                            cx,
                            cz,
                            seed,
                            terrain
                        );

                    for (const auto& object : objects)
                    {
                        if (object.id.kind !=
                            EnvironmentKind::Boulder)
                        {
                            continue;
                        }

                        destination.push_back(
                            BoulderShape::fromStone(
                                object.instance
                            )
                        );
                    }
                }
            }

            shapes.clear();

            for (const auto& entry : chunks)
            {
                const auto& source = entry.second;

                shapes.insert(
                    shapes.end(),
                    source.begin(),
                    source.end()
                );
            }

            initialized = true;
        }

        bool canSpawn(
            const glm::vec3& feet) const
        {
            const glm::vec2 p(feet.x, feet.z);

            for (const auto& rock : shapes)
            {
                if (feet.y >= rock.top)
                    continue;

                if (feet.y + playerHeight <= rock.bottom)
                    continue;

                if (rock.contains(p, playerRadius + 0.20f))
                    return false;
            }

            return true;
        }

        bool resolveHorizontal(
            const glm::vec3& previous,
            glm::vec3& candidate,
            glm::vec3& velocity,
            float bodyHeight = playerHeight) const
        {
            glm::vec2 p(candidate.x, candidate.z);
            glm::vec2 speed(velocity.x, velocity.z);

            bool collided = false;

            for (int iteration = 0;
                 iteration < 5;
                 ++iteration)
            {
                bool changed = false;

                for (const auto& rock : shapes)
                {
                    if (previous.y >=
                        rock.top - contactTolerance)
                    {
                        continue;
                    }

                    if (previous.y + bodyHeight <
                        rock.bottom)
                    {
                        continue;
                    }

                    if (rock.pushOutside(
                        p,
                        speed,
                        playerRadius))
                    {
                        changed = true;
                        collided = true;
                    }
                }

                if (!changed)
                    break;
            }

            if (collided)
            {
                for (const auto& rock : shapes)
                {
                    if (previous.y >=
                        rock.top - contactTolerance)
                    {
                        continue;
                    }

                    if (previous.y + bodyHeight <
                        rock.bottom)
                    {
                        continue;
                    }

                    if (rock.contains(
                        p,
                        playerRadius - 0.002f))
                    {
                        p = glm::vec2(
                            previous.x,
                            previous.z
                        );

                        speed = glm::vec2(0.0f);
                        break;
                    }
                }
            }

            candidate.x = p.x;
            candidate.z = p.y;

            velocity.x = speed.x;
            velocity.z = speed.y;

            return collided;
        }

        float supportHeight(
            const glm::vec3& previous,
            const glm::vec3& candidate,
            float terrainHeight) const
        {
            float result = terrainHeight;

            const glm::vec2 p(
                candidate.x,
                candidate.z
            );

            for (const auto& rock : shapes)
            {
                if (rock.top <= result)
                    continue;

                if (previous.y <
                    rock.top - contactTolerance)
                {
                    continue;
                }

                if (!rock.contains(p, playerRadius))
                    continue;

                result = rock.top;
            }

            return result;
        }

        std::size_t boulderCount() const
        {
            return shapes.size();
        }

        std::size_t chunkCount() const
        {
            return chunks.size();
        }

        std::uint64_t generation() const
        {
            return revision;
        }

        std::uint32_t seed() const
        {
            return cachedSeed;
        }

    private:
        static int chunkAt(float coordinate)
        {
            return static_cast<int>(
                std::floor(
                    coordinate /
                    StoneGenerator::chunkSize
                )
            );
        }

        using Key = std::pair<int, int>;

        std::map<
            Key,
            std::vector<BoulderShape>
        > chunks;

        std::vector<BoulderShape> shapes;

        bool initialized = false;

        int centerX = 0;
        int centerZ = 0;

        std::uint32_t cachedSeed = 0;
        std::uint64_t revision = 0;
    };
}
