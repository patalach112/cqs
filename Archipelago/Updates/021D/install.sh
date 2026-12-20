#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/021D
O="$U/Overlay"
V=Game/World/Vegetation/Meadow
S=Assets/Shaders/Vegetation/Meadow

rm -f "$U/installed.ok"

echo ""
echo "=========================================="
echo " ARCHIPELAGO - VEGETATION STREAMING V2"
echo " UPDATE 021D"
echo "=========================================="

echo "[1/7] Source validation..."

test -s "$U/MeadowRenderer.hpp"
test -s "$U/MeadowGenerator.hpp"
test -s "$U/Meadow.vert"
test -s "$U/Main-new.cpp"

grep -Fq 'MEADOW DIAGNOSTICS V2' "$U/MeadowRenderer.hpp"
grep -Fq 'PROCEDURAL CLOVER V1' "$U/Meadow.vert"
grep -Fq 'species = 4;' "$U/MeadowGenerator.hpp"
grep -Fq 'species[4]' "$U/Tests/test_meadow.cpp"

test "$(grep -Fc 'v0.0.3-dev.6B' "$U/Main-new.cpp")" -eq 2

test "$(grep -Fc 'glGenBuffers(' "$U/MeadowRenderer.hpp")" -eq 1

test "$(grep -Fc 'glBufferData(' "$U/MeadowRenderer.hpp")" -eq 1

test "$(grep -Fc 'glDeleteBuffers(' "$U/MeadowRenderer.hpp")" -eq 1

test "$(grep -Fc 'glDrawArraysInstanced(' "$U/MeadowRenderer.hpp")" -eq 1

if grep -Eq 'chunk\.buffer|second\.buffer|chunk\.count|second\.count' "$U/MeadowRenderer.hpp"
then
    echo "[ERROR] Legacy chunk buffer reference detected."
    exit 1
fi

echo "[2/7] Checking current project..."

check_source()
{
    if cmp -s "$1" "$2" || cmp -s "$1" "$3"
    then
        return 0
    fi

    echo "[ERROR] Existing source changed: $1"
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
"$V/MeadowGenerator.hpp" \
"$U/Backup/MeadowGenerator.hpp" \
"$U/MeadowGenerator.hpp"

check_source \
"$S/Meadow.vert" \
"$U/Backup/Meadow.vert" \
"$U/Meadow.vert"

echo "[3/7] Preparing isolated headers..."

mkdir -p "$O/$V"

cp "$U/MeadowRenderer.hpp" "$O/$V/"
cp "$U/MeadowGenerator.hpp" "$O/$V/"

echo "[4/7] Running vegetation regression tests..."

g++ \
-std=c++20 \
-O2 \
-Wall \
-Wextra \
-Wpedantic \
-I"$O" \
-I. \
-IGame \
"$U/Tests/test_meadow.cpp" \
-o "$U/Tests/test_meadow.exe"

"./$U/Tests/test_meadow.exe" \
| tee "$U/Tests/results.log"

grep -Fq \
'[MEADOW] ALL TESTS PASSED' \
"$U/Tests/results.log"

echo "[5/7] Running CPU-only benchmark..."

g++ \
-std=c++20 \
-O2 \
-Wall \
-Wextra \
-Wpedantic \
-I"$O" \
-I. \
-IGame \
"$U/Tests/benchmark.cpp" \
-o "$U/Tests/benchmark.exe"

"./$U/Tests/benchmark.exe" \
| tee "$U/Tests/benchmark.log"

echo "[6/7] Checking full game integration..."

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

echo "[7/7] Installing update..."

cp "$U/MeadowRenderer.hpp" "$V/"
cp "$U/MeadowGenerator.hpp" "$V/"
cp "$U/Meadow.vert" "$S/"
cp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo ""
echo "=========================================="
echo " VEGETATION STREAMING V2 INSTALLED"
echo " ARCHIPELAGO v0.0.3-dev.6B"
echo "=========================================="
