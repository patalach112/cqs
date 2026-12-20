#!/usr/bin/env bash
set -euo pipefail

U=Updates/022A

H=Engine/Renderer/PostProcessing
S=Assets/Shaders/PostProcessing

O="$U/Overlay"

rm -f "$U/installed.ok"

echo
echo "=========================================="
echo " ARCHIPELAGO - UPDATE 022A"
echo " Natural Color Pipeline"
echo "=========================================="

echo "[1/7] Checking source version..."

if ! grep -Fq 'v0.0.3-dev.6E.3' "$U/Backup/Main.cpp"; then
    echo "[ERROR] Expected v0.0.3-dev.6E.3."

    grep -n 'v0.0.3-dev' "$U/Backup/Main.cpp" || true

    exit 1
fi

if ! grep -Eq 'pgRenderDuneGrass|renderDuneVegetation' \
    Assets/Shaders/Vegetation/Shoreline/Shoreline.vert; then

    echo "[ERROR] Coastal vegetation geometry not found."
    exit 1
fi

echo "[2/7] Generating integration..."

awk -f "$U/main.awk" \
    "$U/Backup/Main.cpp" \
    > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.7A' "$U/Main-new.cpp"

test "$(grep -Fc 'naturalColor.draw();' "$U/Main-new.cpp")" = 1

test "$(grep -Fc 'naturalColor.update();' "$U/Main-new.cpp")" = 1

echo "[3/7] Testing color mathematics..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    "$U/Tests/test_color.cpp" \
    -o "$U/Tests/test_color.exe"

"$U/Tests/test_color.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[COLOR TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

echo "[4/7] Checking shader files..."

grep -Fq '#version 450 core' \
    "$U/NaturalColor.vert"

grep -Fq '#version 450 core' \
    "$U/NaturalColor.frag"

grep -Fq 'adaptiveSharpen' \
    "$U/NaturalColor.frag"

if command -v glslangValidator >/dev/null 2>&1; then

    glslangValidator -l \
        "$U/NaturalColor.vert" \
        "$U/NaturalColor.frag"

else
    echo "[GLSL] Driver validation required at runtime."
fi

echo "[5/7] Checking C++ integration..."

mkdir -p "$O/$H"

cp "$U/NaturalColor.hpp" \
    "$O/$H/NaturalColor.hpp"

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only "$U/Main-new.cpp"

echo "[6/7] Checking existing files..."

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then

    echo "[ERROR] Main.cpp changed since backup."
    exit 1
fi

for file in \
    "$H/NaturalColor.hpp" \
    "$S/NaturalColor.vert" \
    "$S/NaturalColor.frag"
do
    if test -f "$file"; then
        cp -n "$file" "$U/Backup/"
    fi
done

echo "[7/7] Installing..."

cp "$U/NaturalColor.hpp" \
    "$H/NaturalColor.hpp"

cp "$U/NaturalColor.vert" \
    "$S/NaturalColor.vert"

cp "$U/NaturalColor.frag" \
    "$S/NaturalColor.frag"

cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/NaturalColor.hpp" \
    "$H/NaturalColor.hpp"

cmp "$U/NaturalColor.vert" \
    "$S/NaturalColor.vert"

cmp "$U/NaturalColor.frag" \
    "$S/NaturalColor.frag"

touch "$U/installed.ok"

echo
echo "[SUCCESS] Natural Color Pipeline installed."
echo "[VERSION] v0.0.3-dev.7A"
