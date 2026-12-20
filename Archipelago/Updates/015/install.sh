#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U="Updates/015"
B="$U/Backup"

echo "========================================"
echo " ARCHIPELAGO v0.0.2-dev.8C"
echo " VISIBILITY AND FRUSTUM CULLING"
echo "========================================"

for file in \
    Frustum.hpp \
    ChunkVisibility.hpp \
    TerrainChunks-new.hpp \
    terrain_public.txt \
    chunk_build.txt \
    visibility_state.txt \
    visibility_prepare.txt \
    visibility_report.txt \
    terrain_header.awk \
    terrain_source.awk \
    profiler.awk \
    main.awk
do
    if [ ! -s "$U/$file" ]; then
        echo "[ERROR] Missing file: $file"
        exit 1
    fi
done

if ! grep -q 'v0.0.2-dev.8B' "$B/Main.cpp"; then
    echo "[ERROR] Expected dev.8B source backup."
    exit 1
fi

if grep -q 'drawVisible' "$B/Terrain.hpp"; then
    echo "[ERROR] Backup already contains visibility changes."
    exit 1
fi

awk -f "$U/terrain_header.awk" \
"$B/Terrain.hpp" > "$U/Terrain-new.hpp"

awk -f "$U/terrain_source.awk" \
"$B/Terrain.cpp" > "$U/Terrain-new.cpp"

awk -f "$U/profiler.awk" \
"$B/PerformanceMonitor.hpp" \
> "$U/PerformanceMonitor-new.hpp"

awk -f "$U/main.awk" \
"$B/Main.cpp" > "$U/Main-new.cpp"

check_one()
{
    local file="$1"
    local marker="$2"
    local count

    count=$(grep -Fc "$marker" "$file" || true)

    if [ "$count" != "1" ]; then
        echo "[ERROR] Validation failed."
        echo "File: $file"
        echo "Marker: $marker"
        echo "Count: $count"
        exit 1
    fi
}

check_one "$U/Terrain-new.hpp" \
'ChunkVisibility visibility;'

check_one "$U/Terrain-new.hpp" \
'void drawVisible() const'

check_one "$U/Terrain-new.cpp" \
'chunkGrid.build('

check_one "$U/Terrain-new.cpp" \
'ocean ? 16 : 24'

check_one "$U/Main-new.cpp" \
'terrain.drawVisible();'

check_one "$U/Main-new.cpp" \
'ocean.drawVisible();'

check_one "$U/Main-new.cpp" \
'cameraFrustum.update('

check_one "$U/Main-new.cpp" \
'terrain.prepareVisibility('

check_one "$U/Main-new.cpp" \
'ocean.prepareVisibility('

check_one "$U/Main-new.cpp" \
'SDL_SCANCODE_F4'

check_one "$U/Main-new.cpp" \
'visibilityProjection = camera.projection'

check_one "$U/Main-new.cpp" \
'visibilityView = camera.view'

check_one "$U/PerformanceMonitor-new.hpp" \
'++completedReports;'

grep -q 'v0.0.2-dev.8C' "$U/Main-new.cpp"

echo "[OK] All integration markers verified."

mkdir -p Engine/Renderer/Visibility
mkdir -p Game/World/Rendering

cp "$U/Frustum.hpp" \
Engine/Renderer/Visibility/Frustum.hpp

cp "$U/ChunkVisibility.hpp" \
Game/World/Rendering/ChunkVisibility.hpp

cp "$U/TerrainChunks-new.hpp" \
Game/World/Rendering/TerrainChunks.hpp

cp "$U/PerformanceMonitor-new.hpp" \
Engine/Diagnostics/PerformanceMonitor.hpp

cp "$U/Terrain-new.hpp" \
Game/World/Terrain.hpp

cp "$U/Terrain-new.cpp" \
Game/World/Terrain.cpp

cp "$U/Main-new.cpp" \
Game/Main.cpp

echo "[OK] Camera frustum installed."
echo "[OK] Terrain culling installed."
echo "[OK] Ocean culling installed."
echo "[OK] Multi-draw rendering installed."
echo "[OK] Visibility statistics installed."
echo "[OK] F4 toggle installed."
echo "[OK] ARCHIPELAGO dev.8C installed."
