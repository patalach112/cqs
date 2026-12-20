#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U="Updates/018"
B="$U/Backup"

echo "========================================"
echo " ARCHIPELAGO v0.0.3-dev.2"
echo " MOVEMENT V2 - LAND AND WATER"
echo "========================================"

for file in \
    WaterSurface-final.hpp \
    PlayerController.hpp \
    install_surface.awk \
    install_terrain.awk \
    install_spawn.awk \
    install_main.awk \
    test_water.cpp
do
    if [ ! -s "$U/$file" ]; then
        echo "[ERROR] Missing file: $file"
        exit 1
    fi
done

if ! grep -q 'v0.0.3-dev.1' "$B/Main.cpp"; then
    echo "[ERROR] Expected First Steps source files."
    exit 1
fi

if grep -q 'rebuildWater' "$B/TerrainSurface.hpp"; then
    echo "[ERROR] Backup already contains water changes."
    exit 1
fi

echo "[TEST] Testing water detection..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    "$U/test_water.cpp" \
    -o "$U/test_water.exe"

"./$U/test_water.exe"

awk -f "$U/install_surface.awk" \
"$B/TerrainSurface.hpp" \
> "$U/TerrainSurface-new.hpp"

awk -f "$U/install_terrain.awk" \
"$B/Terrain.cpp" \
> "$U/Terrain-new.cpp"

awk -f "$U/install_spawn.awk" \
"$B/SpawnFinder.hpp" \
> "$U/SpawnFinder-new.hpp"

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
        echo "[ERROR] Invalid marker."
        echo "File: $file"
        echo "Marker: $marker"
        echo "Count: $count"
        exit 1
    fi
}

check_one "$U/TerrainSurface-new.hpp" \
'WaterSurface water;'

check_one "$U/TerrainSurface-new.hpp" \
'void rebuildWater('

check_one "$U/TerrainSurface-new.hpp" \
'WaterSurface::Sample waterAt('

check_one "$U/Terrain-new.cpp" \
'collisionSurface.rebuildWater('

check_one "$U/PlayerController.hpp" \
'class PlayerController'

check_one "$U/PlayerController.hpp" \
'float walkSpeed = 3.40f;'

check_one "$U/PlayerController.hpp" \
'float sprintSpeed = 7.20f;'

check_one "$U/PlayerController.hpp" \
'void swim('

check_one "$U/PlayerController.hpp" \
'void simulate('

check_one "$U/PlayerController.hpp" \
'void updateCamera('

check_one "$U/Main-new.cpp" \
'ARCHIPELAGO MOVEMENT V2'

grep -q 'v0.0.3-dev.2' "$U/Main-new.cpp"

grep -q 'player.update(' "$U/Main-new.cpp"

grep -q 'terrain.drawVisible' "$U/Main-new.cpp"

if grep -q 'newGround < -0.65f' "$U/PlayerController.hpp"; then
    echo "[ERROR] Old invisible water wall still present."
    exit 1
fi

if grep -q 'nextWater' "$U/PlayerController.hpp"; then
    echo "[ERROR] Unexpected leftover water query."
    exit 1
fi

echo "[OK] All source validation passed."

cp "$U/WaterSurface-final.hpp" \
Game/World/Physics/WaterSurface.hpp

cp "$U/TerrainSurface-new.hpp" \
Game/World/Physics/TerrainSurface.hpp

cp "$U/PlayerController.hpp" \
Game/Player/PlayerController.hpp

cp "$U/SpawnFinder-new.hpp" \
Game/Player/SpawnFinder.hpp

cp "$U/Terrain-new.cpp" \
Game/World/Terrain.cpp

cp "$U/Main-new.cpp" \
Game/Main.cpp

echo "[OK] Movement V2 installed."
echo "[OK] Sprint acceleration installed."
echo "[OK] Air control installed."
echo "[OK] Camera interpolation installed."
echo "[OK] Ocean detection installed."
echo "[OK] Freshwater detection installed."
echo "[OK] Swimming installed."
echo "[OK] Diving installed."
echo "[OK] Shoreline transitions installed."
echo "[OK] Invisible marine wall removed."
echo "[OK] Spawn water protection installed."
echo "[OK] Installation completed."
