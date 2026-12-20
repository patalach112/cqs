#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U="Updates/014"
B="$U/Backup"

echo "========================================"
echo " ARCHIPELAGO v0.0.2-dev.8B"
echo " TERRAIN CHUNK SYSTEM"
echo "========================================"

test -s "$B/Terrain.hpp"
test -s "$B/Terrain.cpp"
test -s "$B/Main.cpp"

test -s "$U/TerrainChunks.hpp"
test -s "$U/install_header.awk"
test -s "$U/install_terrain.awk"

if ! grep -q 'v0.0.2-dev.8A' "$B/Main.cpp"; then
    echo "[ERROR] Expected dev.8A backup."
    exit 1
fi

if grep -q 'TerrainChunkGrid chunkGrid' "$B/Terrain.hpp"; then
    echo "[ERROR] Backup already contains chunk system."
    exit 1
fi

awk -f "$U/install_header.awk" \
"$B/Terrain.hpp" > "$U/Terrain-new.hpp"

awk -f "$U/install_terrain.awk" \
"$B/Terrain.cpp" > "$U/Terrain-new.cpp"

sed 's/v0\.0\.2-dev\.8A/v0.0.2-dev.8B/g' \
"$B/Main.cpp" > "$U/Main-new.cpp"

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

check_one "$U/Terrain-new.hpp" \
'TerrainChunkGrid chunkGrid;'

check_one "$U/Terrain-new.hpp" \
'Game/World/Rendering/TerrainChunks.hpp'

check_one "$U/Terrain-new.cpp" \
'chunkGrid.build('

check_one "$U/Terrain-new.cpp" \
'PELAGOS TERRAIN CHUNK SYSTEM V1'

check_one "$U/TerrainChunks.hpp" \
'class TerrainChunkGrid'

grep -q 'v0.0.2-dev.8B' "$U/Main-new.cpp"

grep -q 'performance.beginFrame' "$U/Main-new.cpp"

echo "[OK] Source files validated."

mkdir -p Game/World/Rendering

cp "$U/TerrainChunks.hpp" \
Game/World/Rendering/TerrainChunks.hpp

cp "$U/Terrain-new.hpp" \
Game/World/Terrain.hpp

cp "$U/Terrain-new.cpp" \
Game/World/Terrain.cpp

cp "$U/Main-new.cpp" \
Game/Main.cpp

echo "[OK] Terrain chunk grid installed."
echo "[OK] Terrain generator integration installed."
echo "[OK] Existing GPU profiler preserved."
echo "[OK] Version updated to dev.8B."
echo "[OK] Installation complete."
