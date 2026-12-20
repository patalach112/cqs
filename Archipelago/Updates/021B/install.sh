#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

rm -f Updates/021B/installed.ok

echo
echo "=========================================="
echo " ARCHIPELAGO UPDATE 021B.1"
echo " GRASS REALISM V3"
echo "=========================================="
echo

test -s Updates/021B/Grass.vert
test -s Updates/021B/Grass.frag
test -s Updates/021B/Main-new.cpp

grep -Fq 'v0.0.3-dev.5A' \
Updates/021B/Backup/Main.cpp

echo "[1/5] Checking Grass V2 compatibility..."

grep -Fq 'VEGETATION SYSTEM V2' \
Game/World/Vegetation/GrassRenderer.hpp

grep -Fq 'bladeCount = 125' \
Game/World/Vegetation/GrassRenderer.hpp

grep -Fq 'stoneRenderer.draw' \
Updates/021B/Main-new.cpp

echo "[2/5] Checking new shaders..."

grep -Fq 'PELAGOS NATURAL GRASS LIGHTING V3' \
Updates/021B/Grass.vert

grep -Fq 'fieldVariation' \
Updates/021B/Grass.vert

grep -Fq 'distanceBlend' \
Updates/021B/Grass.frag

grep -Fq 'microGrass' \
Updates/021B/Grass.vert

grep -Fq 'mediumGrass' \
Updates/021B/Grass.vert

test "$(grep -Fc 'void main()' Updates/021B/Grass.vert)" -eq 1

test "$(grep -Fc 'void main()' Updates/021B/Grass.frag)" -eq 1

echo "[3/5] Checking MSAA integration..."

grep -Fq 'SDL_GL_MULTISAMPLEBUFFERS' \
Updates/021B/Main-new.cpp

grep -Fq 'SDL_GL_MULTISAMPLESAMPLES' \
Updates/021B/Main-new.cpp

grep -Fq 'GL_SAMPLE_BUFFERS' \
Updates/021B/Main-new.cpp

test "$(grep -Fc 'v0.0.3-dev.5B.1' Updates/021B/Main-new.cpp)" -eq 2

echo "[4/5] Checking C++ syntax..."

g++ -std=c++20 -Wall -Wextra -Wpedantic \
-I. -IGame -fsyntax-only \
Updates/021B/Main-new.cpp

echo "[5/5] Installing source..."

if ! cmp -s Game/Main.cpp Updates/021B/Backup/Main.cpp \
&& ! cmp -s Game/Main.cpp Updates/021B/Main-new.cpp; then

    echo "[ERROR] Main.cpp changed since backup."
    exit 1

fi

cp Updates/021B/Main-new.cpp Game/Main.cpp

cp Updates/021B/Grass.vert \
Assets/Shaders/Vegetation/Grass.vert

cp Updates/021B/Grass.frag \
Assets/Shaders/Vegetation/Grass.frag

touch Updates/021B/installed.ok

echo
echo "=========================================="
echo " GRASS REALISM V3 SOURCE INSTALLED"
echo "=========================================="
echo
echo "Grass geometry adjustments: INSTALLED"
echo "Grass lighting: INSTALLED"
echo "Distance contrast reduction: INSTALLED"
echo "Natural field color variation: INSTALLED"
echo "Configurable MSAA: INSTALLED"
echo
echo "Runtime verification: PENDING"
