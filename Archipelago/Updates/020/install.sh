#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

echo
echo "=========================================="
echo " ARCHIPELAGO - UPDATE 020"
echo " REALISTIC GRASS OVERHAUL V2"
echo "=========================================="
echo

rm -f Updates/020/installed.ok

test -s Updates/020/Backup/Main.cpp
test -s Updates/020/Backup/World.frag

test -s Updates/020/GrassRenderer.hpp
test -s Updates/020/GrassGenerator.hpp
test -s Updates/020/Grass.vert
test -s Updates/020/Grass.frag
test -s Updates/020/World.frag
test -s Updates/020/Main-new.cpp

test -s Updates/019/test_headers.cpp
test -s Updates/019/test_grass.cpp

grep -Fq 'v0.0.3-dev.3' Updates/020/Backup/Main.cpp

echo "[1/7] Validating generator..."

grep -q 'denseCoverage' Updates/020/GrassGenerator.hpp

grep -q 'waterAt' Updates/020/GrassGenerator.hpp

echo "[2/7] Validating renderer..."

grep -q 'VEGETATION SYSTEM V2' Updates/020/GrassRenderer.hpp

grep -q 'glBindVertexBuffer' Updates/020/GrassRenderer.hpp

grep -q 'bladeCount = 125' Updates/020/GrassRenderer.hpp

grep -q 'extractPlanes' Updates/020/GrassRenderer.hpp

grep -q 'streamingBudgetMs' Updates/020/GrassRenderer.hpp

echo "[3/7] Validating shaders..."

grep -q 'microGrass' Updates/020/Grass.vert
grep -q 'mediumGrass' Updates/020/Grass.vert

grep -q 'pgGrassGround' Updates/020/World.frag
grep -q 'pgOriginalWorldMain' Updates/020/World.frag

grep -q 'vWorldPosition' Updates/020/Backup/World.frag
grep -q 'vNormal' Updates/020/Backup/World.frag
grep -q 'uHumidity' Updates/020/Backup/World.frag
grep -q 'uTemperature' Updates/020/Backup/World.frag
grep -q 'uCameraPosition' Updates/020/Backup/World.frag

test "$(grep -Ec '^void main[[:space:]]*[(]' Updates/020/World.frag)" -eq 1

grep -Fq 'v0.0.3-dev.4' Updates/020/Main-new.cpp

grep -Fq 'grassRenderer.active()' Updates/020/Main-new.cpp

rollback()
{
    echo "[ERROR] Restoring previous source files..."

    cp Updates/020/Backup/GrassGenerator.hpp \
    Game/World/Vegetation/GrassGenerator.hpp

    cp Updates/020/Backup/GrassRenderer.hpp \
    Game/World/Vegetation/GrassRenderer.hpp

    cp Updates/020/Backup/Main.cpp Game/Main.cpp

    cp Updates/020/Backup/Grass.vert \
    Assets/Shaders/Vegetation/Grass.vert

    cp Updates/020/Backup/Grass.frag \
    Assets/Shaders/Vegetation/Grass.frag

    cp Updates/020/Backup/World.frag \
    Assets/Shaders/World.frag
}

trap rollback ERR

cp Updates/020/GrassGenerator.hpp \
Game/World/Vegetation/GrassGenerator.hpp

cp Updates/020/GrassRenderer.hpp \
Game/World/Vegetation/GrassRenderer.hpp

echo "[4/7] Testing vegetation headers..."

g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic \
-I. Updates/019/test_headers.cpp \
-o Updates/020/test_headers.exe

./Updates/020/test_headers.exe

echo "[5/7] Testing vegetation generation..."

g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic \
-I. Updates/019/test_grass.cpp \
-o Updates/020/test_grass.exe

./Updates/020/test_grass.exe

echo "[6/7] Checking Main.cpp syntax..."

g++ -std=c++20 -Wall -Wextra -Wpedantic \
-I. -IGame -fsyntax-only \
Updates/020/Main-new.cpp

echo "[7/7] Installing source and shaders..."

cp Updates/020/Main-new.cpp Game/Main.cpp

cp Updates/020/Grass.vert \
Assets/Shaders/Vegetation/Grass.vert

cp Updates/020/Grass.frag \
Assets/Shaders/Vegetation/Grass.frag

cp Updates/020/World.frag \
Assets/Shaders/World.frag

touch Updates/020/installed.ok

trap - ERR

echo
echo "=========================================="
echo " GRASS OVERHAUL V2 SOURCE INSTALLED"
echo "=========================================="
echo
echo "Micro grass: INSTALLED"
echo "Medium grass: INSTALLED"
echo "Wild grass: INSTALLED"
echo "Grass LOD: INSTALLED"
echo "Grass frustum culling: INSTALLED"
echo "Incremental streaming: INSTALLED"
echo "Distant grass material: INSTALLED"
echo "GPU buffer recycling: INSTALLED"
echo
echo "Runtime verification: PENDING"
