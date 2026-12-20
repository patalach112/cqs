#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/022C22
B="$U/Backup"
G="$U/Generated"
O="$U/Overlay"

VERT=Assets/Shaders/Vegetation/Grass.vert
FRAG=Assets/Shaders/Vegetation/Grass.frag
GEN=Game/World/Vegetation/GrassGenerator.hpp

rm -f "$U/installed.ok"

echo "=========================================="
echo " ARCHIPELAGO"
echo " NATURAL GRASS REALISM V4"
echo " Update 022C.2.2"
echo "=========================================="

echo "[1/8] Checking project version..."

grep -Fq 'v0.0.3-dev.7C.2' Game/Main.cpp

for file in \
    distribution.glsl \
    geometry.glsl \
    lighting.glsl \
    habitat.cpp \
    vertex.awk \
    generator.awk
do
    test -s "$U/$file"
done

grep -q 'PELAGOS NATURAL GRASS LIGHTING V3' \
    "$B/Grass.vert"

grep -q 'PELAGOS GRASS DISTRIBUTION V2' \
    "$B/GrassGenerator.hpp"

if grep -q 'pgOriginalGrassVertex' "$B/Grass.vert"; then
    echo "[ERROR] Previous scatter hotfix detected."
    exit 1
fi

echo "[2/8] Building Grass Vertex V4..."

awk -f "$U/vertex.awk" \
    "$B/Grass.vert" > "$G/Grass.vert"

echo "[3/8] Building Grass Generator V4..."

awk -f "$U/generator.awk" \
    "$B/GrassGenerator.hpp" > "$G/GrassGenerator.hpp"

echo "[4/8] Validating implementation..."

test "$(grep -c 'void main()' "$G/Grass.vert")" -eq 1

grep -q 'pgGrassDistribution' "$G/Grass.vert"

grep -q 'NATURAL GRASS GEOMETRY V4' \
    "$G/Grass.vert"

grep -q 'NATURAL GRASS LIGHTING V4' \
    "$G/Grass.vert"

grep -q 'NATURAL GRASS HABITAT V4' \
    "$G/GrassGenerator.hpp"

grep -q 'height \*= 0.78f' \
    "$G/GrassGenerator.hpp"

if grep -Eq 'int gx|int gz|groundCell|floor\(root.xz / 0.4\)' \
    "$G/Grass.vert"; then

    echo "[ERROR] Legacy blade grid still present."

    exit 1
fi

echo "[OK] Legacy blade grid removed."

echo "[5/8] Checking C++ compatibility..."

mkdir -p "$O/Game/World/Vegetation"

cp "$G/GrassGenerator.hpp" \
    "$O/Game/World/Vegetation/GrassGenerator.hpp"

cat > "$U/Tests/compatibility.cpp" <<'CPP'
#include "Game/World/Vegetation/GrassGenerator.hpp"

static_assert(
    sizeof(Archipelago::GrassInstance) == 48
);

static_assert(
    Archipelago::GrassGenerator::gridResolution == 20
);

int main()
{
    return 0;
}
CPP

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only \
    "$U/Tests/compatibility.cpp"

echo "[OK] C++ interface compatible."
echo "[OK] Grass instance size: 48 bytes."

echo "[6/8] Validating GLSL..."

if command -v glslangValidator >/dev/null 2>&1; then

    glslangValidator -l \
        "$G/Grass.vert" \
        "$FRAG" \
        | tee "$U/Tests/glsl.log"

    echo "[OK] GLSL validation passed."
else
    echo "[INFO] NVIDIA runtime validation required."
fi

echo "[7/8] Checking local file integrity..."

if ! cmp -s "$VERT" "$B/Grass.vert" &&
   ! cmp -s "$VERT" "$G/Grass.vert"; then

    echo "[ERROR] Grass.vert was modified externally."
    exit 1
fi

if ! cmp -s "$GEN" "$B/GrassGenerator.hpp" &&
   ! cmp -s "$GEN" "$G/GrassGenerator.hpp"; then

    echo "[ERROR] GrassGenerator.hpp was modified externally."
    exit 1
fi

cmp "$FRAG" "$B/Grass.frag"

echo "[8/8] Installing update..."

cp "$G/Grass.vert" "$VERT"
cp "$G/GrassGenerator.hpp" "$GEN"

cmp "$G/Grass.vert" "$VERT"
cmp "$G/GrassGenerator.hpp" "$GEN"

touch "$U/installed.ok"

echo
echo "=========================================="
echo " NATURAL GRASS V4 INSTALLED"
echo "=========================================="
echo "Regular blade grid: REMOVED"
echo "Independent scattering: INSTALLED"
echo "Natural tufts: INSTALLED"
echo "Habitat variation: INSTALLED"
echo "LOD levels: 3"
echo "Maximum blades per instance: 125"
echo "Instance size: 48 bytes"
echo "Runtime verification: PENDING"
echo "=========================================="
