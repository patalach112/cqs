#!/usr/bin/env bash
set -euo pipefail

U=Updates/021G3
S=Assets/Shaders/Vegetation/Shoreline

rm -f "$U/installed.ok"

echo
echo "=========================================="
echo " ARCHIPELAGO - UPDATE 021G.3"
echo " Coastal Vegetation Overhaul"
echo "=========================================="

if ! grep -Fq 'v0.0.3-dev.6E.2' "$U/Backup/Main.cpp"; then
    echo "[ERROR] Expected version 6E.2."
    exit 1
fi

echo "[1/6] Checking shader interface..."

for name in \
aRootHeight \
aAppearance \
aVariation \
uCameraPosition \
uView \
uProjection \
uTime \
uLOD \
vColor \
vNormal \
vAmbient \
vDistance \
vLeaf \
vMaterial
do
    if ! grep -Fq "$name" "$U/Backup/Shoreline.vert"; then
        echo "[ERROR] Missing shader interface: $name"
        exit 1
    fi
done

echo "[2/6] Generating shader..."

awk -f "$U/shader.awk" \
    "$U/Backup/Shoreline.vert" \
    > "$U/Shoreline.vert"

cat "$U/dunes.glsl" >> "$U/Shoreline.vert"

cp "$U/Backup/Shoreline.frag" "$U/Shoreline.frag"

grep -Fq 'void pgOriginalShoreline' \
    "$U/Shoreline.vert"

grep -Fq 'void pgRenderDuneGrass' \
    "$U/Shoreline.vert"

test "$(grep -Ec '^[[:space:]]*void main[[:space:]]*[(]' "$U/Shoreline.vert")" = 1

echo "[3/6] Generating Main.cpp..."

awk -f "$U/main.awk" \
    "$U/Backup/Main.cpp" \
    > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.6E.3' "$U/Main-new.cpp"

test "$(grep -Fc 'PELAGOS DUNE PREVIEW V1' "$U/Main-new.cpp")" = 1

echo "[4/6] Testing geometry..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    "$U/Tests/test_dunes.cpp" \
    -o "$U/Tests/test_dunes.exe"

"$U/Tests/test_dunes.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[DUNE GEOMETRY] ALL TESTS PASSED' \
    "$U/Tests/results.log"

if command -v glslangValidator >/dev/null 2>&1; then

    echo "[GLSL] Validating shaders..."

    glslangValidator -l \
        "$U/Shoreline.vert" \
        "$U/Shoreline.frag"

else
    echo "[GLSL] Runtime driver validation required."
fi

echo "[5/6] Checking C++ integration..."

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I. -IGame \
    -fsyntax-only "$U/Main-new.cpp"

echo "[6/6] Installing..."

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then
    echo "[ERROR] Main.cpp changed since backup."
    exit 1
fi

if ! cmp -s "$S/Shoreline.vert" "$U/Backup/Shoreline.vert" &&
   ! cmp -s "$S/Shoreline.vert" "$U/Shoreline.vert"; then
    echo "[ERROR] Shoreline.vert changed since backup."
    exit 1
fi

cmp "$S/Shoreline.frag" "$U/Backup/Shoreline.frag"

cp "$U/Shoreline.vert" "$S/Shoreline.vert"
cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Shoreline.vert" "$S/Shoreline.vert"
cmp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo
echo "[SUCCESS] Update 021G.3 installed."
echo "[VERSION] v0.0.3-dev.6E.3"
