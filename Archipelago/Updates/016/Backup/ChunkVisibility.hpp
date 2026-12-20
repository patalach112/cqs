#pragma once

#include <GL/glew.h>

#include "Engine/Renderer/Visibility/Frustum.hpp"
#include "Game/World/Rendering/TerrainChunks.hpp"

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

namespace Archipelago
{
    class ChunkVisibility
    {
    public:
        void prepare(
            const TerrainChunkGrid& grid,
            const Pelagos::Frustum& frustum,
            bool enabled,
            bool water)
        {
            using Clock = std::chrono::steady_clock;

            const auto start = Clock::now();

            counts.clear();
            offsets.clear();

            totalChunks = grid.count();
            visibleChunks = 0;

            totalIndices = grid.indexCount();
            visibleIndices = 0;

            active = enabled && frustum.isValid();

            if (counts.capacity() < totalChunks)
            {
                counts.reserve(totalChunks);
                offsets.reserve(totalChunks);
            }

            if (!active)
            {
                visibleChunks = totalChunks;
                visibleIndices = totalIndices;

                if (totalIndices > 0)
                {
                    counts.push_back(
                        static_cast<GLsizei>(totalIndices)
                    );

                    offsets.push_back(nullptr);
                }
            }
            else
            {
                bool previousVisible = false;

                std::uint32_t previousEnd = 0;

                for (const TerrainChunk& chunk : grid.data())
                {
                    glm::vec3 extent = chunk.halfExtent;

                    if (water)
                    {
                        extent.y += 2.0f;
                    }

                    const bool visible =
                        frustum.intersectsBox(
                            chunk.center,
                            extent,
                            2.0f
                        );

                    if (!visible)
                    {
                        previousVisible = false;
                        continue;
                    }

                    ++visibleChunks;

                    visibleIndices += chunk.indexCount;

                    if (previousVisible &&
                        previousEnd == chunk.firstIndex &&
                        !counts.empty())
                    {
                        counts.back() +=
                            static_cast<GLsizei>(
                                chunk.indexCount
                            );
                    }
                    else
                    {
                        counts.push_back(
                            static_cast<GLsizei>(
                                chunk.indexCount
                            )
                        );

                        const std::uintptr_t byteOffset =
                            static_cast<std::uintptr_t>(
                                chunk.firstIndex
                            ) * sizeof(std::uint32_t);

                        offsets.push_back(
                            reinterpret_cast<const void*>(
                                byteOffset
                            )
                        );
                    }

                    previousEnd =
                        chunk.firstIndex + chunk.indexCount;

                    previousVisible = true;
                }
            }

            const double milliseconds =
                std::chrono::duration<double, std::milli>(
                    Clock::now() - start
                ).count();

            accumulatedCPU += milliseconds;
            ++samples;
        }

        void draw(GLuint vao) const
        {
            if (counts.empty() ||
                visibleIndices == 0 ||
                vao == 0)
            {
                return;
            }

            glBindVertexArray(vao);

            if (counts.size() == 1)
            {
                glDrawElements(
                    GL_TRIANGLES,
                    counts.front(),
                    GL_UNSIGNED_INT,
                    offsets.front()
                );
            }
            else
            {
                glMultiDrawElements(
                    GL_TRIANGLES,
                    counts.data(),
                    GL_UNSIGNED_INT,
                    offsets.data(),
                    static_cast<GLsizei>(counts.size())
                );
            }

            glBindVertexArray(0);
        }

        void report(const char* name)
        {
            const double triangleReduction =
                totalIndices > 0
                ? 100.0 * (
                    1.0 -
                    static_cast<double>(visibleIndices)
                    / static_cast<double>(totalIndices)
                )
                : 0.0;

            const double averageCPU =
                samples > 0
                ? accumulatedCPU /
                    static_cast<double>(samples)
                : 0.0;

            std::ostringstream out;

            out << std::fixed << std::setprecision(3);

            out << "\n[" << name
                << " VISIBILITY]\n"
                << "Frustum culling: "
                << (active ? "ON" : "OFF") << "\n"
                << "Total chunks: "
                << totalChunks << "\n"
                << "Visible chunks: "
                << visibleChunks << "\n"
                << "Culled chunks: "
                << totalChunks - visibleChunks << "\n"
                << "Total triangles: "
                << totalIndices / 3u << "\n"
                << "Submitted triangles: "
                << visibleIndices / 3u << "\n"
                << "Skipped triangles: "
                << (totalIndices - visibleIndices) / 3u
                << "\n"
                << "Geometry reduction: "
                << triangleReduction << " %\n"
                << "Merged index ranges: "
                << counts.size() << "\n"
                << "OpenGL draw API calls: "
                << (counts.empty() ? 0 : 1) << "\n"
                << "Average visibility CPU: "
                << averageCPU << " ms\n";

            std::cout << out.str() << std::flush;

            accumulatedCPU = 0.0;
            samples = 0;
        }

        void resetTiming()
        {
            accumulatedCPU = 0.0;
            samples = 0;
        }

        std::uint32_t submittedTriangles() const
        {
            return visibleIndices / 3u;
        }

    private:
        std::vector<GLsizei> counts;

        std::vector<const void*> offsets;

        std::size_t totalChunks = 0;
        std::size_t visibleChunks = 0;

        std::uint32_t totalIndices = 0;
        std::uint32_t visibleIndices = 0;

        double accumulatedCPU = 0.0;

        std::uint64_t samples = 0;

        bool active = false;
    };
}
