#pragma once

#include "Game/World/Physics/WaterSurface.hpp"

#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace Archipelago
{
    class TerrainSurface
    {
    public:
        template<typename VertexType>
        void rebuild(
            const std::vector<VertexType>& vertices,
            int newResolution,
            float newSize)
        {
            if (newResolution <= 0 || newSize <= 0.0f)
            {
                throw std::runtime_error(
                    "Invalid terrain collision surface."
                );
            }

            const int newRow = newResolution + 1;

            const std::size_t expected =
                static_cast<std::size_t>(newRow)
                * newRow;

            if (vertices.size() != expected)
            {
                throw std::runtime_error(
                    "Terrain collision vertex mismatch."
                );
            }

            resolution = newResolution;
            size = newSize;
            row = newRow;

            half = size * 0.5f;
            step = size / static_cast<float>(resolution);

            heights.resize(vertices.size());

            for (std::size_t i = 0;
                 i < vertices.size();
                 ++i)
            {
                heights[i] = vertices[i].position.y;
            }

            ++revision;

            std::cout
                << "\n[PLAYER TERRAIN SURFACE]\n"
                << "Revision: " << revision << "\n"
                << "Resolution: "
                << resolution << " x "
                << resolution << "\n"
                << "Terrain samples: "
                << heights.size() << "\n"
                << "Cell spacing: "
                << step << " m\n"
                << "Collision memory: "
                << heights.size() * sizeof(float)
                    / (1024.0 * 1024.0)
                << " MiB\n"
                << "Triangle interpolation: ENABLED\n"
                << "GPU readback: DISABLED\n";
        }

        bool valid() const
        {
            return resolution > 0 && !heights.empty();
        }

        std::uint64_t generation() const
        {
            return revision;
        }

        float halfSize() const
        {
            return half;
        }

        bool contains(
            float x,
            float z,
            float margin = 0.0f) const
        {
            return valid()
                && x >= -half + margin
                && x <= half - margin
                && z >= -half + margin
                && z <= half - margin;
        }

        float heightAt(float x, float z) const
        {
            if (!valid())
                return 0.0f;

            const float gx = std::clamp(
                (x + half) / step,
                0.0f,
                static_cast<float>(resolution)
            );

            const float gz = std::clamp(
                (z + half) / step,
                0.0f,
                static_cast<float>(resolution)
            );

            const int ix = std::min(
                static_cast<int>(gx),
                resolution - 1
            );

            const int iz = std::min(
                static_cast<int>(gz),
                resolution - 1
            );

            const float u = gx - ix;
            const float v = gz - iz;

            const std::size_t i =
                static_cast<std::size_t>(iz) * row + ix;

            const float a = heights[i];
            const float b = heights[i + 1];
            const float c = heights[i + row];
            const float d = heights[i + row + 1];

            if (u + v <= 1.0f)
            {
                return a
                    + (b - a) * u
                    + (c - a) * v;
            }

            return d
                + (c - d) * (1.0f - u)
                + (b - d) * (1.0f - v);
        }

        glm::vec3 normalAt(float x, float z) const
        {
            constexpr float distance = 0.35f;

            const float left =
                heightAt(x - distance, z);

            const float right =
                heightAt(x + distance, z);

            const float back =
                heightAt(x, z - distance);

            const float front =
                heightAt(x, z + distance);

            return glm::normalize(
                glm::vec3(
                    left - right,
                    distance * 2.0f,
                    back - front
                )
            );
        }


        template<typename RiverMeshType>
        void rebuildWater(
            const std::vector<std::uint8_t>& oceanMask,
            const RiverMeshType& rivers,
            int gridRow,
            float cellSize)
        {
            water.rebuild(oceanMask, rivers, gridRow, cellSize);
        }

        WaterSurface::Sample waterAt(float x, float z) const
        {
            return water.sample(x, z, heightAt(x, z));
        }

    private:
        std::vector<float> heights;

        WaterSurface water;

        int resolution = 0;
        int row = 0;

        float size = 0.0f;
        float half = 0.0f;
        float step = 1.0f;

        std::uint64_t revision = 0;
    };
}
