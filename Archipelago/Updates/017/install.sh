#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U="Updates/017"
B="$U/Backup"

echo "========================================"
echo " ARCHIPELAGO v0.0.3-dev.1"
echo " FIRST STEPS UPDATE"
echo "========================================"

for file in \
    TerrainSurface.hpp \
    SpawnFinder.hpp \
    PlayerController.hpp \
    test_surface.cpp \
    install_header.awk \
    install_source.awk \
    install_main.awk \
    player_init.txt \
    player_update.txt
do
    if [ ! -s "$U/$file" ]; then
        echo "[ERROR] Missing file: $file"
        exit 1
    fi
done

if ! grep -q 'v0.0.2-dev.8D' "$B/Main.cpp"; then
    echo "[ERROR] Expected dev.8D backup."
    exit 1
fi

if grep -q 'PlayerController player' "$B/Main.cpp"; then
    echo "[ERROR] Backup already contains player."
    exit 1
fi

if ! grep -q 'mouseCaptured' "$B/Main.cpp"; then
    echo "[ERROR] Mouse capture marker missing."
    exit 1
fi

if ! grep -q 'forward()' "$B/Camera.hpp"; then
    echo "[ERROR] Camera forward method missing."
    exit 1
fi

echo "[TEST] Compiling terrain collision tests..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    "$U/test_surface.cpp" \
    -o "$U/test_surface.exe"

"./$U/test_surface.exe"

awk -f "$U/install_header.awk" \
"$B/Terrain.hpp" \
> "$U/Terrain-new.hpp"

awk -f "$U/install_source.awk" \
"$B/Terrain.cpp" \
> "$U/Terrain-new.cpp"

awk -f "$U/install_main.awk" \
"$B/Main.cpp" \
> "$U/Main-body.cpp"

{
    echo '#include "Game/Player/PlayerController.hpp"'
    echo ''
    cat "$U/Main-body.cpp"
} > "$U/Main-new.cpp"

check_one()
{
    local file="$1"
    local marker="$2"
    local count

    count=$(grep -Fc "$marker" "$file" || true)

    if [ "$count" != "1" ]; then
        echo "[ERROR] Invalid source marker."
        echo "File: $file"
        echo "Marker: $marker"
        echo "Count: $count"
        exit 1
    fi
}

check_one "$U/Terrain-new.hpp" \
'TerrainSurface collisionSurface;'

check_one "$U/Terrain-new.hpp" \
'const TerrainSurface& surface() const'

check_one "$U/Terrain-new.cpp" \
'collisionSurface.rebuild('

check_one "$U/Main-new.cpp" \
'Archipelago::PlayerController player;'

check_one "$U/Main-new.cpp" \
'player.update('

check_one "$U/Main-new.cpp" \
'terrain.surface()'

check_one "$U/Main-new.cpp" \
'Game/Player/PlayerController.hpp'

grep -q 'v0.0.3-dev.1' "$U/Main-new.cpp"

grep -q 'terrain.drawVisible' "$U/Main-new.cpp"

grep -q 'geometryLOD' "$U/Main-new.cpp"

grep -q 'cameraFrustum.update' "$U/Main-new.cpp"

echo "[OK] Source validation complete."

mkdir -p Game/Player
mkdir -p Game/World/Physics

cp "$U/TerrainSurface.hpp" \
Game/World/Physics/TerrainSurface.hpp

cp "$U/SpawnFinder.hpp" \
Game/Player/SpawnFinder.hpp

cp "$U/PlayerController.hpp" \
Game/Player/PlayerController.hpp

cp "$U/Terrain-new.hpp" \
Game/World/Terrain.hpp

cp "$U/Terrain-new.cpp" \
Game/World/Terrain.cpp

cp "$U/Main-new.cpp" \
Game/Main.cpp

echo "[OK] Terrain collision surface installed."
echo "[OK] Automatic spawn selection installed."
echo "[OK] Player controller installed."
echo "[OK] Gravity installed."
echo "[OK] Walking and running installed."
echo "[OK] Jumping and crouching installed."
echo "[OK] Developer camera preserved."
echo "[OK] Existing visibility and LOD preserved."
echo "[OK] ARCHIPELAGO First Steps installed."
