#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/021E1
O="$U/Overlay"
V=Game/World/Vegetation/Meadow
S=Assets/Shaders/Vegetation/Meadow

rm -f "$U/installed.ok"

echo ""
echo "=========================================="
echo " ARCHIPELAGO - SHRUB REALISM OVERHAUL"
echo " UPDATE 021E.1"
echo "=========================================="

echo "[1/7] Validating generated files..."

test -s "$U/MeadowRenderer.hpp"
test -s "$U/Meadow.vert"
test -s "$U/Meadow.frag"
test -s "$U/Main-new.cpp"

grep -Fq 'SHRUB REALISM V2' "$U/Meadow.vert"
grep -Fq 'LEAF BLADE V2' "$U/Meadow.vert"
grep -Fq 'LEAF MATERIAL V2' "$U/Meadow.frag"

grep -Fq 'out vec3 vLeafUV;' "$U/Meadow.vert"
grep -Fq 'in vec3 vLeafUV;' "$U/Meadow.frag"

grep -Fq 'shrubVertices = 5664' "$U/MeadowRenderer.hpp"

grep -Fq \
'glDrawArraysInstancedBaseInstance(' \
"$U/MeadowRenderer.hpp"

test "$(grep -Fc 'v0.0.3-dev.6C.1' "$U/Main-new.cpp")" -eq 2

if grep -Fq 'LOW PROCEDURAL SHRUBS' "$U/Meadow.vert"
then
    echo "[ERROR] Old triangle shrubs still present."
    exit 1
fi

echo "[2/7] Checking current project..."

check_source()
{
    if cmp -s "$1" "$2" || cmp -s "$1" "$3"
    then
        return 0
    fi

    echo "[ERROR] Source changed after backup: $1"
    exit 1
}

check_source \
Game/Main.cpp \
"$U/Backup/Main.cpp" \
"$U/Main-new.cpp"

check_source \
"$V/MeadowRenderer.hpp" \
"$U/Backup/MeadowRenderer.hpp" \
"$U/MeadowRenderer.hpp"

check_source \
"$S/Meadow.vert" \
"$U/Backup/Meadow.vert" \
"$U/Meadow.vert"

check_source \
"$S/Meadow.frag" \
"$U/Backup/Meadow.frag" \
"$U/Meadow.frag"

echo "[3/7] Preparing isolated renderer..."

mkdir -p "$O/$V"

cp "$U/MeadowRenderer.hpp" "$O/$V/"

echo "[4/7] Testing shrub geometry..."

g++ \
-std=c++20 \
-O2 \
-Wall \
-Wextra \
-Wpedantic \
-I"$O" \
-I. \
-IGame \
"$U/Tests/test_shrubs.cpp" \
-o "$U/Tests/test_shrubs.exe"

"./$U/Tests/test_shrubs.exe" \
| tee "$U/Tests/results.log"

grep -Fq \
'[SHRUBS] ALL TESTS PASSED' \
"$U/Tests/results.log"

echo "[5/7] Checking GLSL when validator is available..."

if command -v glslangValidator >/dev/null 2>&1
then
    glslangValidator \
        -l \
        "$U/Meadow.vert" \
        "$U/Meadow.frag"

    echo "[OK] Offline GLSL validation passed."
else
    echo "[INFO] GLSL will be checked by the game driver."
fi

echo "[6/7] Checking full C++ integration..."

g++ \
-std=c++20 \
-Wall \
-Wextra \
-Wpedantic \
-I"$O" \
-I. \
-IGame \
-fsyntax-only \
"$U/Main-new.cpp"

echo "[7/7] Installing Shrub Realism V2..."

cp "$U/MeadowRenderer.hpp" "$V/"
cp "$U/Meadow.vert" "$S/"
cp "$U/Meadow.frag" "$S/"
cp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo ""
echo "=========================================="
echo " SHRUB REALISM V2 INSTALLED"
echo " ARCHIPELAGO v0.0.3-dev.6C.1"
echo "=========================================="
