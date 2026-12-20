#pragma once

#include "Game/World/Environment/Geology/StoneGenerator.hpp"
#include "Game/World/Physics/TerrainSurface.hpp"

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
    class StoneCollision
    {
    public:
        static constexpr float minSolidDiameter = 0.45f;
        static constexpr int cacheRadius = 2;

        struct Collider
        {
            EnvironmentObjectId id;

            glm::vec3 center{0.0f};
            glm::vec3 semiAxes{0.0f};

            glm::mat3 worldFromLocal{1.0f};
            glm::mat3 localFromWorld{1.0f};
            glm::mat3 metric{1.0f}; // A^T * A where A = S^-1 * localFromWorld

            float horizontalBound = 0.0f;
            float topY = 0.0f;
            float bottomY = 0.0f;
            float groundY = 0.0f;
        };

        struct ResolveResult
        {
            glm::vec3 feet{0.0f};
            glm::vec3 velocity{0.0f};
            bool groundedOnStone = false;
            bool steppedUp = false;
            bool hitSide = false;
            int contacts = 0;
        };

        static Collider makeCollider(const StoneObject& object)
        {
            const StoneInstance& inst = object.instance;
            const float radius = inst.positionRadius.w;
            const glm::vec3 scale(inst.proportionsAngle);
            const float angle = inst.proportionsAngle.w;

            const float c = std::cos(angle);
            const float s = std::sin(angle);

            const glm::mat3 rotation(
                c, 0.0f, -s,
                0.0f, 1.0f, 0.0f,
                s, 0.0f, c
            );

            const glm::vec3 up = glm::normalize(glm::mix(
                glm::vec3(0.0f, 1.0f, 0.0f),
                glm::vec3(inst.groundNormal),
                0.78f
            ));

            const glm::mat3 basis = stoneBasis(up);

            Collider col{};
            col.id = object.id;
            col.center = glm::vec3(inst.positionRadius);
            col.groundY = inst.groundNormal.w;
            col.semiAxes = glm::max(scale * radius * 0.96f, glm::vec3(0.05f));
            col.worldFromLocal = basis * rotation;
            col.localFromWorld = glm::transpose(col.worldFromLocal);

            const glm::vec3 invSemi = 1.0f / col.semiAxes;
            glm::mat3 aMat;
            for (int column = 0; column < 3; ++column)
            {
                aMat[column] = col.localFromWorld[column] * invSemi;
            }
            col.metric = glm::transpose(aMat) * aMat;

            // Exact world-axis bounding extents of the oriented ellipsoid.
            glm::mat3 m;
            for (int column = 0; column < 3; ++column)
            {
                m[column] = col.worldFromLocal[column] * col.semiAxes[column];
            }

            const float extX = std::sqrt(
                m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]
            );
            const float extY = std::sqrt(
                m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]
            );
            const float extZ = std::sqrt(
                m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]
            );

            col.horizontalBound = std::max(extX, extZ);
            col.topY = col.center.y + extY;
            col.bottomY = col.center.y - extY;

            return col;
        }

        void reset()
        {
            chunks.clear();
            lastCenterX = invalidCoord;
            lastCenterZ = invalidCoord;
        }

        ResolveResult resolvePlayer(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            const glm::vec3& previousFeet,
            const glm::vec3& feet,
            const glm::vec3& velocity,
            float playerRadius = 0.34f,
            float playerHeight = 1.80f,
            float maxStepUp = 0.36f)
        {
            ResolveResult result{};
            result.feet = feet;
            result.velocity = velocity;

            if (!terrain.valid())
            {
                return result;
            }

            syncCache(terrain, seed, feet);

            std::vector<const Collider*> nearby;
            gatherNearby(feet.x, feet.z, playerRadius + 4.0f, nearby);

            if (nearby.empty())
            {
                return result;
            }

            for (int iteration = 0; iteration < 3; ++iteration)
            {
                bool moved = false;

                for (const Collider* col : nearby)
                {
                    if (resolveAgainst(
                        *col,
                        previousFeet,
                        playerRadius,
                        playerHeight,
                        maxStepUp,
                        result))
                    {
                        moved = true;
                        ++result.contacts;
                    }
                }

                if (!moved)
                {
                    break;
                }
            }

            return result;
        }

        bool isBlocked(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            float x,
            float z,
            float feetY,
            float radius = 0.45f,
            float height = 1.80f)
        {
            if (!terrain.valid())
            {
                return false;
            }

            syncCache(terrain, seed, glm::vec3(x, feetY, z));

            std::vector<const Collider*> nearby;
            gatherNearby(x, z, radius + 4.0f, nearby);

            for (const Collider* col : nearby)
            {
                if (feetY >= col->topY + 0.05f ||
                    feetY + height <= col->bottomY)
                {
                    continue;
                }

                const float sampleY = std::clamp(
                    col->center.y,
                    feetY + 0.2f,
                    feetY + height - 0.2f
                );

                float sx = 0.0f;
                float sz = 0.0f;
                float sliceRadius = 0.0f;
                glm::vec2 dir(1.0f, 0.0f);

                if (sliceDistance(
                    *col, x, sampleY, z, sx, sz, dir, sliceRadius))
                {
                    const float dx = x - (col->center.x + sx);
                    const float dz = z - (col->center.z + sz);
                    if (dx * dx + dz * dz <
                        (sliceRadius + radius) * (sliceRadius + radius))
                    {
                        return true;
                    }
                }
            }

            return false;
        }

    private:
        static constexpr int invalidCoord = std::numeric_limits<int>::max();

        std::map<std::pair<int, int>, std::vector<Collider>> chunks;
        std::uint64_t lastGeneration = std::numeric_limits<std::uint64_t>::max();
        std::uint32_t lastSeed = 0;
        int lastCenterX = invalidCoord;
        int lastCenterZ = invalidCoord;

        static glm::mat3 stoneBasis(const glm::vec3& up)
        {
            const glm::vec3 reference = std::abs(up.z) < 0.9f
                ? glm::vec3(0.0f, 0.0f, 1.0f)
                : glm::vec3(1.0f, 0.0f, 0.0f);

            const glm::vec3 tangent = glm::normalize(glm::cross(up, reference));
            const glm::vec3 forward = glm::normalize(glm::cross(tangent, up));

            return glm::mat3(tangent, up, forward);
        }

        static bool topAt(
            const Collider& col,
            float x,
            float z,
            float inflateHoriz,
            float& outTopY,
            glm::vec3& outNormal)
        {
            const glm::vec3 safeAxes =
                col.semiAxes + glm::vec3(inflateHoriz, 0.0f, inflateHoriz);
            const glm::vec3 invSemi = 1.0f / safeAxes;

            glm::mat3 aMat;
            for (int column = 0; column < 3; ++column)
            {
                aMat[column] = col.localFromWorld[column] * invSemi;
            }

            const glm::vec3 o = aMat * glm::vec3(
                x - col.center.x, 0.0f, z - col.center.z
            );
            const glm::vec3 v = aMat * glm::vec3(0.0f, 1.0f, 0.0f);

            const float a = glm::dot(v, v);
            if (a < 1e-8f)
            {
                return false;
            }

            const float b = glm::dot(o, v);
            const float c = glm::dot(o, o) - 1.0f;
            const float disc = b * b - a * c;

            if (disc < 0.0f)
            {
                return false;
            }

            const float t = (-b + std::sqrt(disc)) / a;
            outTopY = col.center.y + t;

            const glm::vec3 q = o + v * t;
            const glm::vec3 localGrad = q * invSemi;
            const glm::vec3 worldGrad = col.worldFromLocal * localGrad;
            const float len = glm::length(worldGrad);
            outNormal = len > 1e-6f ? worldGrad / len : glm::vec3(0.0f, 1.0f, 0.0f);

            return std::isfinite(outTopY);
        }

        static bool sliceDistance(
            const Collider& col,
            float x,
            float sampleY,
            float z,
            float& outSx,
            float& outSz,
            glm::vec2& outDir,
            float& outSliceRadius)
        {
            const float dy = sampleY - col.center.y;
            const glm::mat3& q = col.metric;

            const float det = q[0][0] * q[2][2] - q[0][2] * q[0][2];
            if (det < 1e-8f)
            {
                return false;
            }

            const float rhsX = -q[0][1] * dy;
            const float rhsZ = -q[2][1] * dy;

            outSx = (q[2][2] * rhsX - q[0][2] * rhsZ) / det;
            outSz = (q[0][0] * rhsZ - q[0][2] * rhsX) / det;

            const glm::vec3 centerVec(outSx, dy, outSz);
            const float sliceVal = glm::dot(centerVec, q * centerVec);

            if (sliceVal >= 1.0f)
            {
                return false;
            }

            const float relX = x - (col.center.x + outSx);
            const float relZ = z - (col.center.z + outSz);
            const float dist = std::hypot(relX, relZ);

            outDir = dist > 1e-5f
                ? glm::vec2(relX / dist, relZ / dist)
                : glm::vec2(1.0f, 0.0f);

            const glm::vec3 dir3(outDir.x, 0.0f, outDir.y);
            const float dirQuad = glm::dot(dir3, q * dir3);

            if (dirQuad < 1e-8f)
            {
                return false;
            }

            outSliceRadius = std::sqrt((1.0f - sliceVal) / dirQuad);
            return std::isfinite(outSliceRadius);
        }

        static bool resolveAgainst(
            const Collider& col,
            const glm::vec3& previousFeet,
            float playerRadius,
            float playerHeight,
            float maxStepUp,
            ResolveResult& state)
        {
            const float dx = state.feet.x - col.center.x;
            const float dz = state.feet.z - col.center.z;
            const float maxR = col.horizontalBound + playerRadius + 0.1f;

            if (dx * dx + dz * dz > maxR * maxR)
            {
                return false;
            }

            if (state.feet.y >= col.topY + 0.04f ||
                state.feet.y + playerHeight <= col.bottomY)
            {
                return false;
            }

            if (col.topY <= col.groundY + 0.02f)
            {
                return false;
            }

            // Check standing, stepping up, or landing on top of the stone.
            float rockTopY = 0.0f;
            glm::vec3 topNormal(0.0f, 1.0f, 0.0f);

            if (topAt(col, state.feet.x, state.feet.z, 0.14f, rockTopY, topNormal) &&
                rockTopY > col.groundY + 0.02f)
            {
                const float heightDiff = rockTopY - state.feet.y;

                const bool landing =
                    state.velocity.y <= 0.15f &&
                    previousFeet.y >= rockTopY - 0.22f &&
                    state.feet.y <= rockTopY + 0.05f &&
                    topNormal.y >= 0.50f;

                const bool stepping =
                    heightDiff > 0.0f &&
                    heightDiff <= maxStepUp &&
                    state.velocity.y <= 1.25f &&
                    topNormal.y >= 0.55f;

                if (landing || stepping)
                {
                    state.feet.y = rockTopY;
                    if (state.velocity.y < 0.0f)
                    {
                        state.velocity.y = 0.0f;
                    }
                    state.groundedOnStone = true;
                    if (stepping && !landing)
                    {
                        state.steppedUp = true;
                    }
                    return true;
                }
            }

            // Solid horizontal side collision with smooth sliding.
            const float sampleY = std::clamp(
                col.center.y,
                state.feet.y + 0.22f,
                state.feet.y + playerHeight - 0.22f
            );

            float sx = 0.0f;
            float sz = 0.0f;
            float sliceRadius = 0.0f;
            glm::vec2 dir(1.0f, 0.0f);

            if (!sliceDistance(
                col, state.feet.x, sampleY, state.feet.z,
                sx, sz, dir, sliceRadius))
            {
                return false;
            }

            const float cx = col.center.x + sx;
            const float cz = col.center.z + sz;
            const float relX = state.feet.x - cx;
            const float relZ = state.feet.z - cz;
            const float dist = std::hypot(relX, relZ);
            const float target = sliceRadius + playerRadius;

            if (dist >= target)
            {
                return false;
            }

            state.feet.x = cx + dir.x * target;
            state.feet.z = cz + dir.y * target;

            const glm::vec2 velXZ(state.velocity.x, state.velocity.z);
            const float inward = glm::dot(velXZ, dir);
            if (inward < 0.0f)
            {
                state.velocity.x -= dir.x * inward;
                state.velocity.z -= dir.y * inward;
            }

            state.hitSide = true;
            return true;
        }

        void syncCache(
            const TerrainSurface& terrain,
            std::uint32_t seed,
            const glm::vec3& position)
        {
            if (terrain.generation() != lastGeneration || seed != lastSeed)
            {
                reset();
                lastGeneration = terrain.generation();
                lastSeed = seed;
            }

            const int cx = static_cast<int>(
                std::floor(position.x / StoneGenerator::chunkSize)
            );
            const int cz = static_cast<int>(
                std::floor(position.z / StoneGenerator::chunkSize)
            );

            if (cx == lastCenterX && cz == lastCenterZ)
            {
                return;
            }

            lastCenterX = cx;
            lastCenterZ = cz;

            for (auto it = chunks.begin(); it != chunks.end();)
            {
                const int dx = std::abs(it->first.first - cx);
                const int dz = std::abs(it->first.second - cz);
                if (dx > cacheRadius || dz > cacheRadius)
                {
                    it = chunks.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            for (int z = cz - cacheRadius; z <= cz + cacheRadius; ++z)
            {
                for (int x = cx - cacheRadius; x <= cx + cacheRadius; ++x)
                {
                    const auto key = std::make_pair(x, z);
                    if (chunks.contains(key))
                    {
                        continue;
                    }

                    const auto generated = StoneGenerator::generate(
                        x, z, seed, terrain
                    );

                    std::vector<Collider> solid;
                    for (const auto& obj : generated)
                    {
                        const float diameter =
                            obj.instance.positionRadius.w * 2.0f;
                        if (diameter >= minSolidDiameter)
                        {
                            solid.push_back(makeCollider(obj));
                        }
                    }

                    chunks.emplace(key, std::move(solid));
                }
            }
        }

        void gatherNearby(
            float x,
            float z,
            float searchRadius,
            std::vector<const Collider*>& out) const
        {
            const int minX = static_cast<int>(
                std::floor((x - searchRadius) / StoneGenerator::chunkSize)
            );
            const int maxX = static_cast<int>(
                std::floor((x + searchRadius) / StoneGenerator::chunkSize)
            );
            const int minZ = static_cast<int>(
                std::floor((z - searchRadius) / StoneGenerator::chunkSize)
            );
            const int maxZ = static_cast<int>(
                std::floor((z + searchRadius) / StoneGenerator::chunkSize)
            );

            for (int cz = minZ; cz <= maxZ; ++cz)
            {
                for (int cx = minX; cx <= maxX; ++cx)
                {
                    const auto it = chunks.find(std::make_pair(cx, cz));
                    if (it == chunks.end())
                    {
                        continue;
                    }

                    for (const Collider& col : it->second)
                    {
                        out.push_back(&col);
                    }
                }
            }
        }
    };
}
