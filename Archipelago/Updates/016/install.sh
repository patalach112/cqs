#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U="Updates/016"
B="$U/Backup"

echo "========================================"
echo " ARCHIPELAGO v0.0.2-dev.8D"
echo " ADAPTIVE TERRAIN GEOMETRY LOD"
echo "========================================"

for file in \
    TerrainLOD.hpp \
    build_lod.txt \
    visibility_prepare.txt \
    visibility_report.txt \
    terrain_methods.txt \
    main_lod.txt \
    install_grid.awk \
    install_visibility.awk \
    install_header.awk \
    install_source.awk \
    install_main.awk \
    test_lod.cpp
do
    if [ ! -s "$U/$file" ]; then
        echo "[ERROR] Missing file: $file"
        exit 1
    fi
done

if ! grep -q 'v0.0.2-dev.8C' "$B/Main.cpp"; then
    echo "[ERROR] Expected dev.8C backup."
    exit 1
fi

if grep -q 'TerrainLODData lod1' "$B/TerrainChunks.hpp"; then
    echo "[ERROR] Backup already contains LOD changes."
    exit 1
fi

echo "[TEST] Compiling standalone LOD tests..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    "$U/test_lod.cpp" \
    -o "$U/test_lod.exe"

"./$U/test_lod.exe"

echo "[OK] Standalone LOD tests completed."

awk -f "$U/install_grid.awk" \
"$B/TerrainChunks.hpp" \
> "$U/TerrainChunks-new.hpp"

awk -f "$U/install_visibility.awk" \
"$B/ChunkVisibility.hpp" \
> "$U/ChunkVisibility-new.hpp"

awk -f "$U/install_header.awk" \
"$B/Terrain.hpp" \
> "$U/Terrain-new.hpp"

awk -f "$U/install_source.awk" \
"$B/Terrain.cpp" \
> "$U/Terrain-new.cpp"

awk -f "$U/install_main.awk" \
"$B/Main.cpp" \
> "$U/Main-new.cpp"

check_one()
{
    local file="$1"
    local marker="$2"
    local count

    count=$(grep -Fc "$marker" "$file" || true)

    if [ "$count" != "1" ]; then
        echo "[ERROR] Marker verification failed."
        echo "File: $file"
        echo "Marker: $marker"
        echo "Count: $count"
        exit 1
    fi
}

check_one "$U/TerrainChunks-new.hpp" \
'TerrainLODData lod1;'

check_one "$U/TerrainChunks-new.hpp" \
'TerrainLOD::buildChunk('

check_one "$U/ChunkVisibility-new.hpp" \
'TerrainLOD::selectReduced('

check_one "$U/ChunkVisibility-new.hpp" \
'void resetLODHistory()'

check_one "$U/Terrain-new.cpp" \
'visibility.resetLODHistory();'

check_one "$U/Terrain-new.hpp" \
'void prepareVisibility('

check_one "$U/Main-new.cpp" \
'SDL_SCANCODE_F7'

check_one "$U/Main-new.cpp" \
'terrain.prepareVisibility('

check_one "$U/Main-new.cpp" \
'ocean.prepareVisibility('

check_one "$U/Main-new.cpp" \
'bool geometryLOD = true;'

grep -q 'v0.0.2-dev.8D' "$U/Main-new.cpp"

grep -q 'terrain.drawVisible' "$U/Main-new.cpp"

grep -q 'glMultiDrawElements' \
"$U/ChunkVisibility-new.hpp"

echo "[OK] All source markers verified."

cp "$U/TerrainLOD.hpp" \
Game/World/Rendering/TerrainLOD.hpp

cp "$U/TerrainChunks-new.hpp" \
Game/World/Rendering/TerrainChunks.hpp

cp "$U/ChunkVisibility-new.hpp" \
Game/World/Rendering/ChunkVisibility.hpp

cp "$U/Terrain-new.hpp" \
Game/World/Terrain.hpp

cp "$U/Terrain-new.cpp" \
Game/World/Terrain.cpp

cp "$U/Main-new.cpp" \
Game/Main.cpp

echo "[OK] Terrain LOD generator installed."
echo "[OK] Adaptive visibility installed."
echo "[OK] LOD border protection installed."
echo "[OK] GPU index allocation updated."
echo "[OK] F7 toggle installed."
echo "[OK] Diagnostic counters installed."
echo "[OK] ARCHIPELAGO dev.8D installed."
