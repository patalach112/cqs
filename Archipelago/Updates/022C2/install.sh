#!/usr/bin/env bash
set -euo pipefail

U=Updates/022C2
G="$U/Generated"
O="$U/Overlay"

H=Engine/Renderer/Shadows
S=Assets/Shaders/Shadows

mkdir -p "$H" "$S"
mkdir -p "$G" "$O/$H" "$O/Game/World"

rm -f "$U/installed.ok"

echo
echo "=========================================="
echo " ARCHIPELAGO - UPDATE 022C.2"
echo " Dynamic Shadow Renderer"
echo "=========================================="

echo "[1/9] Checking previous updates..."

grep -Fq 'v0.0.3-dev.7B' \
    "$U/Backup/Main.cpp"

grep -Fq '[CSM TEST] ALL TESTS PASSED' \
    Updates/022C1/Tests/results.log

test -s "$H/ShadowCascades.hpp"
test -s "$H/ShadowSettings.hpp"

echo "[2/9] Checking shadow headers..."

for file in \
    ShadowRenderer.hpp \
    ShadowGpuTimer.hpp \
    ShadowReceiver.glsl \
    TerrainDepth.vert \
    TerrainDepth.frag
do
    test -s "$U/$file" || {
        echo "[ERROR] Missing file: $U/$file"
        exit 1
    }
done

echo "[3/9] Generating Terrain.hpp..."

awk -f "$U/terrain.awk" \
    "$U/Backup/Terrain.hpp" \
    > "$U/Terrain-new.hpp"

grep -Fq 'drawShadowCasters(' \
    "$U/Terrain-new.hpp"

grep -Fq 'ChunkVisibility shadowVisibility;' \
    "$U/Terrain-new.hpp"

echo "[4/9] Generating Main.cpp..."

awk -f "$U/main.awk" \
    "$U/Backup/Main.cpp" \
    > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.7C.2' \
    "$U/Main-new.cpp"

echo "[5/9] Preparing shader receivers..."

cat > "$U/shaders.txt" <<'LIST'
Assets/Shaders/World.frag
Assets/Shaders/Environment/Stone.frag
Assets/Shaders/Vegetation/Grass.frag
Assets/Shaders/Vegetation/Meadow/Meadow.frag
Assets/Shaders/Vegetation/Shoreline/Shoreline.frag
LIST

while IFS= read -r file; do

    test -f "$file" || {
        echo "[ERROR] Shader missing: $file"
        exit 1
    }

    mkdir -p "$U/Backup/$(dirname "$file")"
    mkdir -p "$G/$(dirname "$file")"

    cp -n "$file" "$U/Backup/$file"

    grep -Fq 'pgAtmosphereRay' "$U/Backup/$file" || {
        echo "[ERROR] Atmosphere integration missing: $file"
        exit 1
    }

    kind=vegetation

    if test "$file" = "Assets/Shaders/World.frag"; then
        kind=world
    fi

    if test "$file" = "Assets/Shaders/Environment/Stone.frag"; then
        kind=stone
    fi

    echo "[PATCH] $file"

    awk -v kind="$kind" \
        -f "$U/shader.awk" \
        "$U/Backup/$file" \
        > "$G/$file"

    grep -Fq 'PgShadowBlock' "$G/$file"

    grep -Fq 'pgReceiveDynamicShadow' "$G/$file"

    test "$(grep -Ec '^[[:space:]]*void main[[:space:]]*[(]' "$G/$file")" = 1

done < "$U/shaders.txt"

echo "[6/9] Checking GLSL..."

if command -v glslangValidator >/dev/null 2>&1; then

    glslangValidator -l \
        "$U/TerrainDepth.vert" \
        "$U/TerrainDepth.frag"

    while IFS= read -r file; do

        vertex="${file%.frag}.vert"

        glslangValidator -l \
            "$vertex" \
            "$G/$file"

    done < "$U/shaders.txt"

else

    echo "[GLSL] NVIDIA driver validation required at runtime."

fi

echo "[7/9] Checking C++ integration..."

cp "$U/ShadowRenderer.hpp" \
    "$O/$H/ShadowRenderer.hpp"

cp "$U/ShadowGpuTimer.hpp" \
    "$O/$H/ShadowGpuTimer.hpp"

cp "$U/Terrain-new.hpp" \
    "$O/Game/World/Terrain.hpp"

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only "$U/Main-new.cpp"

echo "[8/9] Checking source consistency..."

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then

    echo "[ERROR] Main.cpp changed since backup."
    exit 1
fi

if ! cmp -s Game/World/Terrain.hpp "$U/Backup/Terrain.hpp" &&
   ! cmp -s Game/World/Terrain.hpp "$U/Terrain-new.hpp"; then

    echo "[ERROR] Terrain.hpp changed since backup."
    exit 1
fi

while IFS= read -r file; do

    if ! cmp -s "$file" "$U/Backup/$file" &&
       ! cmp -s "$file" "$G/$file"; then

        echo "[ERROR] Shader changed: $file"
        exit 1
    fi

done < "$U/shaders.txt"

echo "[9/9] Installing Dynamic Shadow Renderer..."

for name in ShadowRenderer.hpp ShadowGpuTimer.hpp; do

    if test -f "$H/$name"; then
        cp -n "$H/$name" "$U/Backup/$name"
    fi

    cp "$U/$name" "$H/$name"

    cmp "$U/$name" "$H/$name"

done

for name in TerrainDepth.vert TerrainDepth.frag; do

    if test -f "$S/$name"; then
        cp -n "$S/$name" "$U/Backup/$name"
    fi

    cp "$U/$name" "$S/$name"

    cmp "$U/$name" "$S/$name"

done

while IFS= read -r file; do

    cp "$G/$file" "$file"

    cmp "$G/$file" "$file"

done < "$U/shaders.txt"

cp "$U/Terrain-new.hpp" Game/World/Terrain.hpp
cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Terrain-new.hpp" Game/World/Terrain.hpp
cmp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo
echo "=========================================="
echo " [SUCCESS] Dynamic Shadow Renderer installed."
echo " [VERSION] v0.0.3-dev.7C.2"
echo "=========================================="
