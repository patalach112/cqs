#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/021E
O="$U/Overlay"
V=Game/World/Vegetation/Meadow
S=Assets/Shaders/Vegetation/Meadow

rm -f "$U/installed.ok"

echo ""
echo "=========================================="
echo " ARCHIPELAGO - WILD VEGETATION V1"
echo " UPDATE 021E"
echo "=========================================="

echo "[1/7] Validating generated source..."

test -s "$U/MeadowRenderer.hpp"
test -s "$U/MeadowGenerator.hpp"
test -s "$U/Meadow.vert"
test -s "$U/Main-new.cpp"
test -s "$U/Tests/test_meadow.cpp"
test -s "$U/Tests/benchmark.cpp"

grep -Fq 'appendWildPlants(' "$U/MeadowGenerator.hpp"
grep -Fq 'PROCEDURAL FERN' "$U/Meadow.vert"
grep -Fq 'TALL WILD HERBS' "$U/Meadow.vert"
grep -Fq 'WILD SEED GRASSES' "$U/Meadow.vert"
grep -Fq 'LOW PROCEDURAL SHRUBS' "$U/Meadow.vert"
grep -Fq 'PROCEDURAL CLOVER V1' "$U/Meadow.vert"

grep -Fq 'Plant variants: 9' "$U/MeadowRenderer.hpp"
grep -Fq 'MEADOW SYSTEM V2.1' "$U/MeadowRenderer.hpp"

grep -Fq 'species[8]' "$U/Tests/test_meadow.cpp"
grep -Fq 'type < 9' "$U/Tests/test_meadow.cpp"
grep -Fq '0.47f' "$U/Tests/test_meadow.cpp"

test "$(grep -Fc 'glDrawArraysInstanced(' "$U/MeadowRenderer.hpp")" -eq 1

test "$(grep -Fc 'v0.0.3-dev.6C' "$U/Main-new.cpp")" -eq 2

echo "[2/7] Checking existing game files..."

check_source()
{
    if cmp -s "$1" "$2" || cmp -s "$1" "$3"
    then
        return 0
    fi

    echo "[ERROR] Existing file changed: $1"
    exit 1
}

check_source \
Game/Main.cpp \
"$U/Backup/Main.cpp" \
"$U/Main-new.cpp"

check_source \
"$V/MeadowGenerator.hpp" \
"$U/Backup/MeadowGenerator.hpp" \
"$U/MeadowGenerator.hpp"

check_source \
"$V/MeadowRenderer.hpp" \
"$U/Backup/MeadowRenderer.hpp" \
"$U/MeadowRenderer.hpp"

check_source \
"$S/Meadow.vert" \
"$U/Backup/Meadow.vert" \
"$U/Meadow.vert"

echo "[3/7] Preparing isolated test headers..."

mkdir -p "$O/$V"

cp "$U/MeadowGenerator.hpp" "$O/$V/"
cp "$U/MeadowRenderer.hpp" "$O/$V/"

echo "[4/7] Testing all nine plant variants..."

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

echo "[5/7] Benchmarking wild vegetation CPU generation..."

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

echo "[6/7] Checking C++ integration..."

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

echo "[7/7] Installing Wild Vegetation V1..."

cp "$U/MeadowGenerator.hpp" "$V/"
cp "$U/MeadowRenderer.hpp" "$V/"
cp "$U/Meadow.vert" "$S/"
cp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo ""
echo "=========================================="
echo " WILD VEGETATION V1 INSTALLED"
echo " ARCHIPELAGO v0.0.3-dev.6C"
echo "=========================================="
