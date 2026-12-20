#!/usr/bin/env bash
set -euo pipefail

U=Updates/022B
G="$U/Generated"
O="$U/Overlay"

H=Engine/Renderer/Atmosphere

rm -f "$U/installed.ok"

mkdir -p "$G" "$O/$H" "$H"

echo
echo "=========================================="
echo " ARCHIPELAGO - UPDATE 022B"
echo " Atmospheric World Overhaul"
echo "=========================================="

echo "[1/8] Checking source version..."

grep -Fq 'v0.0.3-dev.7A' "$U/Backup/Main.cpp" || {
    echo "[ERROR] Expected v0.0.3-dev.7A."
    exit 1
}

echo "[2/8] Testing atmospheric noise..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    -I. \
    "$U/Tests/test_atmosphere.cpp" \
    -o "$U/Tests/test_atmosphere.exe"

"$U/Tests/test_atmosphere.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[ATMOSPHERE TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

echo "[3/8] Preparing shader list..."

cat > "$U/shaders.txt" <<'LIST'
Assets/Shaders/World.frag
Assets/Shaders/Vegetation/Grass.frag
Assets/Shaders/Vegetation/Meadow/Meadow.frag
Assets/Shaders/Vegetation/Shoreline/Shoreline.frag
LIST

find Assets/Shaders -type f -iname 'Stone.frag' \
    >> "$U/shaders.txt"

sort -u "$U/shaders.txt" -o "$U/shaders.txt"

cat "$U/shaders.txt"

echo "[4/8] Generating atmospheric shaders..."

while IFS= read -r file; do

    test -f "$file" || {
        echo "[ERROR] Missing shader: $file"
        exit 1
    }

    mkdir -p "$U/Backup/$(dirname "$file")"
    mkdir -p "$G/$(dirname "$file")"

    cp -n "$file" "$U/Backup/$file"

    world=0

    if test "$file" = "Assets/Shaders/World.frag"; then
        world=1
    fi

    echo "[PATCH] $file"

    awk -v world="$world" \
        -f "$U/patch_shader.awk" \
        "$U/Backup/$file" \
        > "$G/$file"

    grep -Fq 'pgBeforeAtmosphereMain' \
        "$G/$file"

    grep -Fq 'PgAtmosphereBlock' \
        "$G/$file"

    test "$(grep -Ec '^[[:space:]]*void main[[:space:]]*[(]' "$G/$file")" = 1

    if command -v glslangValidator >/dev/null 2>&1; then

        vertex="${file%.frag}.vert"

        if test -f "$vertex"; then
            glslangValidator -l \
                "$vertex" \
                "$G/$file"
        else
            glslangValidator "$G/$file"
        fi
    fi

done < "$U/shaders.txt"

echo "[5/8] Generating Main.cpp..."

awk -f "$U/main.awk" \
    "$U/Backup/Main.cpp" \
    > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.7B' \
    "$U/Main-new.cpp"

echo "[6/8] Checking C++ integration..."

cp "$U/AtmosphereNoise.hpp" \
    "$O/$H/AtmosphereNoise.hpp"

cp "$U/AtmosphereRenderer.hpp" \
    "$O/$H/AtmosphereRenderer.hpp"

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only "$U/Main-new.cpp"

echo "[7/8] Checking source consistency..."

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then

    echo "[ERROR] Main.cpp changed since backup."
    exit 1
fi

while IFS= read -r file; do

    if ! cmp -s "$file" "$U/Backup/$file" &&
       ! cmp -s "$file" "$G/$file"; then

        echo "[ERROR] Shader changed since backup: $file"
        exit 1
    fi

done < "$U/shaders.txt"

echo "[8/8] Installing atmospheric renderer..."

for name in AtmosphereNoise.hpp AtmosphereRenderer.hpp; do

    if test -f "$H/$name"; then
        cp -n "$H/$name" "$U/Backup/$name"
    fi

    cp "$U/$name" "$H/$name"

    cmp "$U/$name" "$H/$name"

done

while IFS= read -r file; do

    cp "$G/$file" "$file"

    cmp "$G/$file" "$file"

done < "$U/shaders.txt"

cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo
echo "=========================================="
echo " [SUCCESS] Atmospheric renderer installed."
echo " [VERSION] v0.0.3-dev.7B"
echo "=========================================="
