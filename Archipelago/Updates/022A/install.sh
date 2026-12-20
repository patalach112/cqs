#!/usr/bin/env bash
set -euo pipefail

U=Updates/022A

H=Engine/Renderer/PostProcessing
S=Assets/Shaders/PostProcessing

O="$U/Overlay"

mkdir -p "$H" "$S" "$O/$H"

rm -f "$U/installed.ok"

echo
echo "=========================================="
echo " ARCHIPELAGO - UPDATE 022A.1"
echo " Natural Color Pipeline"
echo " Compatibility Hotfix"
echo "=========================================="

echo "[1/7] Checking source compatibility..."

if ! grep -Eq 'v0[.]0[.]3-dev[.]6E[.][23]' \
    "$U/Backup/Main.cpp"; then

    echo "[ERROR] Unsupported source version."

    grep -n 'v0.0.3-dev' \
        "$U/Backup/Main.cpp" || true

    exit 1
fi

grep -n 'v0.0.3-dev' "$U/Backup/Main.cpp"

for marker in \
    'Archipelago::ShorelineRenderer' \
    'performance.beginFrame' \
    'performance.beforeSwap' \
    'performance.riversFinished'
do
    if ! grep -Fq "$marker" "$U/Backup/Main.cpp"; then
        echo "[ERROR] Missing integration marker: $marker"
        exit 1
    fi
done

if grep -Eq 'pgRenderDuneGrass|renderDuneVegetation' \
    Assets/Shaders/Vegetation/Shoreline/Shoreline.vert; then

    echo "[INFO] Coastal Vegetation V2 detected."

else
    echo "[INFO] Original shoreline geometry detected."
    echo "[INFO] Coastal Vegetation deferred to 022F."
fi

echo "[2/7] Generating integration..."

awk -f "$U/main.awk" \
    "$U/Backup/Main.cpp" \
    > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.7A' \
    "$U/Main-new.cpp"

test "$(grep -Fc 'naturalColor.draw();' "$U/Main-new.cpp")" = 1

test "$(grep -Fc 'naturalColor.update();' "$U/Main-new.cpp")" = 1

test "$(grep -Fc 'Pelagos::NaturalColor naturalColor;' "$U/Main-new.cpp")" = 1

echo "[3/7] Testing color mathematics..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    "$U/Tests/test_color.cpp" \
    -o "$U/Tests/test_color.exe"

"$U/Tests/test_color.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[COLOR TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

echo "[4/7] Validating shader files..."

grep -Fq '#version 450 core' \
    "$U/NaturalColor.vert"

grep -Fq '#version 450 core' \
    "$U/NaturalColor.frag"

grep -Fq 'adaptiveSharpen' \
    "$U/NaturalColor.frag"

grep -Fq 'naturalContrast' \
    "$U/NaturalColor.frag"

if command -v glslangValidator >/dev/null 2>&1; then

    glslangValidator -l \
        "$U/NaturalColor.vert" \
        "$U/NaturalColor.frag"

else
    echo "[GLSL] Runtime driver validation required."
fi

echo "[5/7] Checking C++ integration..."

cp "$U/NaturalColor.hpp" \
    "$O/$H/NaturalColor.hpp"

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only "$U/Main-new.cpp"

echo "[6/7] Checking existing source files..."

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then

    echo "[ERROR] Main.cpp differs from backup."
    echo "[ERROR] Installation stopped to protect your changes."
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

echo "[7/7] Installing Natural Color Pipeline..."

cp "$U/NaturalColor.hpp" \
    "$H/NaturalColor.hpp"

cp "$U/NaturalColor.vert" \
    "$S/NaturalColor.vert"

cp "$U/NaturalColor.frag" \
    "$S/NaturalColor.frag"

cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Main-new.cpp" \
    Game/Main.cpp

cmp "$U/NaturalColor.hpp" \
    "$H/NaturalColor.hpp"

cmp "$U/NaturalColor.vert" \
    "$S/NaturalColor.vert"

cmp "$U/NaturalColor.frag" \
    "$S/NaturalColor.frag"

touch "$U/installed.ok"

echo
echo "=========================================="
echo " [SUCCESS] Update 022A installed."
echo " [VERSION] v0.0.3-dev.7A"
echo "=========================================="
