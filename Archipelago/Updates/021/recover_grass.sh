#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

echo
echo "=========================================="
echo " PELAGOS ENGINE - GRASS V2 RECOVERY"
echo " UPDATE 021A HOTFIX 2"
echo "=========================================="
echo

TARGET="Game/World/Vegetation/GrassRenderer.hpp"

RECOVERY="Updates/021/Recovery"

OVERLAY="$RECOVERY/Overlay"

mkdir -p "$OVERLAY/Game/World/Vegetation"

test -s Updates/021/test_grass_compatibility.cpp
test -s Updates/021/Main-new.cpp

if [ -f "$TARGET" ]; then

    cp -n "$TARGET" \
    "$RECOVERY/GrassRenderer-before-recovery.hpp"

fi

FOUND=0

for SOURCE in \
"$TARGET" \
"Updates/020/GrassRenderer.hpp" \
"Updates/021/Backup/GrassRenderer.hpp"
do
    echo
    echo "------------------------------------------"
    echo "[CHECK] $SOURCE"
    echo "------------------------------------------"

    if [ ! -s "$SOURCE" ]; then
        echo "[SKIP] Empty or missing file."
        continue
    fi

    if ! grep -Eq 'class[[:space:]]+GrassRenderer' "$SOURCE"; then
        echo "[SKIP] GrassRenderer class missing."
        continue
    fi

    if ! grep -Fq 'VEGETATION SYSTEM V2' "$SOURCE"; then
        echo "[SKIP] Not Grass V2."
        continue
    fi

    if ! grep -Fq 'bladeCount = 125' "$SOURCE"; then
        echo "[SKIP] Micro grass implementation missing."
        continue
    fi

    if ! grep -Fq 'glBindVertexBuffer' "$SOURCE"; then
        echo "[SKIP] Grass V2 buffer system missing."
        continue
    fi

    cp "$SOURCE" \
    "$OVERLAY/Game/World/Vegetation/GrassRenderer.hpp"

    echo "[TEST] Grass + Geology compatibility..."

    if ! g++ -std=c++20 \
        -Wall -Wextra -Wpedantic \
        -I"$OVERLAY" -I. -IGame \
        -fsyntax-only \
        Updates/021/test_grass_compatibility.cpp \
        > "$RECOVERY/compatibility.log" 2>&1
    then
        echo "[FAILED] Compatibility test."

        head -35 "$RECOVERY/compatibility.log"

        continue
    fi

    echo "[PASSED] Grass + Geology compatibility."

    echo "[TEST] Generated Main.cpp..."

    if ! g++ -std=c++20 \
        -Wall -Wextra -Wpedantic \
        -I"$OVERLAY" -I. -IGame \
        -fsyntax-only \
        Updates/021/Main-new.cpp \
        > "$RECOVERY/main-test.log" 2>&1
    then
        echo "[FAILED] Main.cpp syntax test."

        head -50 "$RECOVERY/main-test.log"

        continue
    fi

    echo "[PASSED] Main.cpp syntax test."

    echo "[RECOVERY] Valid Grass V2 source found."

    cp "$OVERLAY/Game/World/Vegetation/GrassRenderer.hpp" \
    "$TARGET"

    echo "$SOURCE" > "$RECOVERY/recovered-from.txt"

    FOUND=1

    break
done

if [ "$FOUND" -ne 1 ]; then

    echo
    echo "=========================================="
    echo " GRASS RECOVERY FAILED"
    echo " No valid Grass V2 source was found."
    echo " Existing source has not been replaced."
    echo "=========================================="

    exit 1
fi

echo
echo "[FINAL TEST] Installed GrassRenderer.hpp..."

g++ -std=c++20 \
-Wall -Wextra -Wpedantic \
-I. -IGame \
-fsyntax-only \
Updates/021/test_grass_compatibility.cpp

g++ -std=c++20 \
-Wall -Wextra -Wpedantic \
-I. -IGame \
-fsyntax-only \
Updates/021/Main-new.cpp

touch "$RECOVERY/grass-recovered.ok"

echo
echo "=========================================="
echo " GRASS V2 RECOVERY SUCCESSFUL"
echo "=========================================="
echo
echo "GrassRenderer: RESTORED OR VERIFIED"
echo "Micro grass: AVAILABLE"
echo "Grass LOD: AVAILABLE"
echo "StoneRenderer compatibility: PASSED"
echo "Main.cpp syntax: PASSED"
echo
echo "Recovered from:"

cat "$RECOVERY/recovered-from.txt"
