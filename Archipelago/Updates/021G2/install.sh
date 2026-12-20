#!/usr/bin/env bash

set -euo pipefail

U="Updates/021G2"
B="$U/Backup"
O="$U/Overlay"

G="Game/World/Vegetation/Shoreline"
S="Assets/Shaders/Vegetation/Shoreline"

rm -f "$U/installed.ok"

mkdir -p "$O/$G"
mkdir -p "$S"

echo "=========================================="
echo " ARCHIPELAGO UPDATE 021G.2"
echo " LIVING RIVERBANKS"
echo "=========================================="

echo "[1/7] Checking ecology tests..."

grep -Fq '[SHORELINE ECOLOGY] ALL TESTS PASSED' \
    Updates/021G1/Tests/results.log

cmp "$G/ShorelineGenerator.hpp" \
    "$B/ShorelineGenerator.hpp"

cmp "$G/ShorelineEcology.hpp" \
    "$B/ShorelineEcology.hpp"

echo "[2/7] Generating integration..."

awk -f "$U/main.awk" \
    "$B/Main.cpp" \
    > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.6E.2' "$U/Main-new.cpp"

grep -Fq 'shorelineRenderer.update(' \
    "$U/Main-new.cpp"

grep -Fq 'shorelineRenderer.draw(' \
    "$U/Main-new.cpp"

if ! cmp -s Game/Main.cpp "$B/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then
    echo "[ERROR] Main.cpp changed after backup."
    exit 1
fi

echo "[3/7] Checking renderer and shader markers..."

grep -Fq 'SHORELINE VEGETATION V1' \
    "$U/ShorelineRenderer.hpp"

grep -Fq 'SHORELINE DIAGNOSTICS V1' \
    "$U/ShorelineRenderer.hpp"

grep -Fq 'glDrawArraysInstancedBaseInstance(' \
    "$U/ShorelineRenderer.hpp"

grep -Fq '1800,' "$U/ShorelineRenderer.hpp"

grep -Fq 'windDisplacement(' "$U/Shoreline.vert"
grep -Fq 'int verticesPerStem' "$U/Shoreline.vert"
grep -Fq 'uniform int uLOD' "$U/Shoreline.vert"
grep -Fq 'vMaterial = 2.0' "$U/Shoreline.vert"
grep -Fq 'vMaterial = 3.0' "$U/Shoreline.vert"

grep -Fq 'FragColor = vec4' "$U/Shoreline.frag"

echo "[4/7] Testing geometry..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    -I. -IGame \
    "$U/Tests/test_geometry.cpp" \
    -o "$U/Tests/test_geometry.exe"

"$U/Tests/test_geometry.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[SHORELINE GEOMETRY] ALL TESTS PASSED' \
    "$U/Tests/results.log"

echo "[5/7] Checking shaders..."

if command -v glslangValidator >/dev/null 2>&1; then
    glslangValidator -l \
        "$U/Shoreline.vert" \
        "$U/Shoreline.frag"
else
    echo "[INFO] GLSL validation deferred to OpenGL driver."
fi

echo "[6/7] Checking C++ integration..."

cp "$U/ShorelineRenderer.hpp" \
    "$O/$G/ShorelineRenderer.hpp"

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only \
    "$U/Main-new.cpp"

echo "[7/7] Installing files..."

for file in \
    "$G/ShorelineRenderer.hpp" \
    "$S/Shoreline.vert" \
    "$S/Shoreline.frag"
do
    if [ -f "$file" ]; then
        cp -n "$file" "$B/$(basename "$file")"
    fi
done

cp "$U/ShorelineRenderer.hpp" \
    "$G/ShorelineRenderer.hpp"

cp "$U/Shoreline.vert" \
    "$S/Shoreline.vert"

cp "$U/Shoreline.frag" \
    "$S/Shoreline.frag"

cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/ShorelineRenderer.hpp" \
    "$G/ShorelineRenderer.hpp"

cmp "$U/Shoreline.vert" "$S/Shoreline.vert"
cmp "$U/Shoreline.frag" "$S/Shoreline.frag"

touch "$U/installed.ok"

echo "=========================================="
echo " UPDATE 021G.2 INSTALLED"
echo " PELAGOS ENGINE v0.0.3-dev.6E.2"
echo " Full build: PENDING"
echo " Runtime shader validation: PENDING"
echo "=========================================="
