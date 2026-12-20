#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

echo
echo "============================================"
echo " ARCHIPELAGO UPDATE 021A"
echo " NATURAL ENVIRONMENT V1"
echo "============================================"
echo

rm -f Updates/021/installed.ok

test -s Updates/021/Backup/Main.cpp

test -s Game/World/Environment/EnvironmentObject.hpp

test -s Game/World/Environment/Geology/StoneGenerator.hpp

test -s Game/World/Environment/Geology/StoneMesh.hpp

test -s Game/World/Environment/Geology/StoneRenderer.hpp

test -s Assets/Shaders/Environment/Stone.vert

test -s Assets/Shaders/Environment/Stone.frag

test -s Assets/Textures/Terrain/Rock.jpg

grep -Fq 'v0.0.3-dev.4' Updates/021/Backup/Main.cpp

echo "[1/5] Running geological environment tests..."

g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic \
-I. Updates/021/test_geology.cpp \
-o Updates/021/test_geology.exe

./Updates/021/test_geology.exe

echo "[2/5] Preparing Main.cpp integration..."

awk -f Updates/021/install_geology.awk \
Updates/021/Backup/Main.cpp \
> Updates/021/Main-new.cpp

echo "[3/5] Validating integration..."

test "$(grep -Fc 'StoneRenderer.hpp' Updates/021/Main-new.cpp)" -eq 1

test "$(grep -Fc 'StoneRenderer stoneRenderer' Updates/021/Main-new.cpp)" -eq 1

test "$(grep -Fc 'stoneRenderer.update(' Updates/021/Main-new.cpp)" -eq 1

test "$(grep -Fc 'stoneRenderer.draw(' Updates/021/Main-new.cpp)" -eq 1

test "$(grep -Fc 'v0.0.3-dev.5A' Updates/021/Main-new.cpp)" -eq 2

grep -Fq 'grassRenderer.draw' Updates/021/Main-new.cpp

grep -Fq 'grassRenderer.update' Updates/021/Main-new.cpp

grep -Fq 'terrain.drawVisible' Updates/021/Main-new.cpp

grep -Fq 'cameraFrustum' Updates/021/Main-new.cpp

grep -Fq 'player.update' Updates/021/Main-new.cpp

echo "[4/5] Checking C++ syntax..."

g++ -std=c++20 -Wall -Wextra -Wpedantic \
-I. -IGame -fsyntax-only \
Updates/021/Main-new.cpp

echo "[5/5] Installing..."

if ! cmp -s Game/Main.cpp Updates/021/Backup/Main.cpp \
&& ! cmp -s Game/Main.cpp Updates/021/Main-new.cpp; then

    echo "[ERROR] Main.cpp changed since backup."
    echo "Installation stopped to protect existing changes."
    exit 1

fi

cp Updates/021/Main-new.cpp Game/Main.cpp

touch Updates/021/installed.ok

echo
echo "============================================"
echo " GEOLOGICAL ENVIRONMENT SOURCE INSTALLED"
echo "============================================"
echo
echo "Environment object IDs: INSTALLED"
echo "Procedural stone generation: INSTALLED"
echo "Procedural boulders: INSTALLED"
echo "Stone mesh generator: INSTALLED"
echo "Three geometry LOD levels: INSTALLED"
echo "Frustum culling: INSTALLED"
echo "GPU instancing: INSTALLED"
echo "Runtime verification: PENDING"
