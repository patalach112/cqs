#include "TerrainLOD.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

struct Vertex
{
    glm::vec3 position;
};

struct Chunk
{
    glm::vec3 maximum{0.0f, -38.0f, 0.0f};

    int startX = 0;
    int startZ = 0;

    int cellsX = 24;
    int cellsZ = 24;

    std::uint32_t indexCount = 3456;
};

int main()
{
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;

    for (int z = 0; z <= 24; ++z)
    {
        for (int x = 0; x <= 24; ++x)
        {
            vertices.push_back({
                glm::vec3(
                    x * 4.5f,
                    -38.0f,
                    z * 4.5f
                )
            });
        }
    }

    Chunk chunk;

    const auto lod =
        Archipelago::TerrainLOD::buildChunk(
            vertices,
            indices,
            chunk,
            25
        );

    assert(lod.available);
    assert(lod.indexCount == 648);
    assert(indices.size() == 648);

    double area = 0.0;

    using Edge =
        std::pair<std::uint32_t, std::uint32_t>;

    std::set<Edge> edges;

    auto addEdge =
        [&](std::uint32_t a, std::uint32_t b)
    {
        edges.emplace(
            std::min(a, b),
            std::max(a, b)
        );
    };

    for (std::size_t i = 0;
         i < indices.size();
         i += 3)
    {
        const auto a = indices[i];
        const auto b = indices[i + 1];
        const auto c = indices[i + 2];

        assert(a < vertices.size());
        assert(b < vertices.size());
        assert(c < vertices.size());

        const auto ab =
            vertices[b].position - vertices[a].position;

        const auto ac =
            vertices[c].position - vertices[a].position;

        const glm::vec3 normal =
            glm::cross(ab, ac);

        assert(normal.y > 0.0f);

        area += normal.y * 0.5;

        addEdge(a, b);
        addEdge(b, c);
        addEdge(c, a);
    }

    assert(std::abs(area - 108.0 * 108.0) < 0.001);

    for (std::uint32_t i = 0; i < 24; ++i)
    {
        assert(edges.count({i, i + 1}) == 1);

        assert(edges.count({
            600u + i,
            600u + i + 1u
        }) == 1);

        assert(edges.count({
            i * 25u,
            (i + 1u) * 25u
        }) == 1);

        assert(edges.count({
            i * 25u + 24u,
            (i + 1u) * 25u + 24u
        }) == 1);
    }

    const glm::vec3 center(54.0f, -38.0f, 54.0f);
    const glm::vec3 extent(54.0f, 0.0f, 54.0f);

    assert(
        Archipelago::TerrainLOD::selectReduced(
            lod,
            center,
            extent,
            glm::vec3(1000.0f, 50.0f, 1000.0f),
            500.0f,
            false
        )
    );

    assert(
        !Archipelago::TerrainLOD::selectReduced(
            lod,
            center,
            extent,
            center,
            500.0f,
            false
        )
    );

    chunk.maximum.y = -1.0f;

    const auto shallow =
        Archipelago::TerrainLOD::buildChunk(
            vertices,
            indices,
            chunk,
            25
        );

    assert(!shallow.available);

    std::cout
        << "[TEST] Terrain LOD triangles: 216\n"
        << "[TEST] Terrain LOD boundary edges: 96\n"
        << "[TEST] Triangle winding: PASSED\n"
        << "[TEST] Surface area: PASSED\n"
        << "[TEST] Near camera protection: PASSED\n"
        << "[TEST] Distant simplification: PASSED\n"
        << "[TEST] Shallow water protection: PASSED\n"
        << "[TEST] ALL TERRAIN LOD TESTS PASSED\n";

    return 0;
}
