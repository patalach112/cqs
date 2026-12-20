#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/021C
O="$U/Overlay"
V=Game/World/Vegetation/Meadow
S=Assets/Shaders/Vegetation/Meadow

rm -f "$U/installed.ok"

echo ""
echo "======================================="
echo " ARCHIPELAGO - LIVING MEADOWS"
echo " Update 021C"
echo "======================================="

echo "[1/6] Validating source files..."

test -s "$U/MeadowGenerator.hpp"
test -s "$U/MeadowRenderer.hpp"
test -s "$U/Meadow.vert"
test -s "$U/Meadow.frag"
test -s "$U/Main-new.cpp"

grep -Fq 'class MeadowGenerator' "$U/MeadowGenerator.hpp"
grep -Fq 'class MeadowRenderer' "$U/MeadowRenderer.hpp"

grep -Fq 'gl_VertexID' "$U/Meadow.vert"
grep -Fq 'plantOffset' "$U/Meadow.vert"
grep -Fq 'fragColor' "$U/Meadow.frag"

test "$(grep -Fc 'v0.0.3-dev.6' "$U/Main-new.cpp")" -eq 2

test "$(grep -Fc 'meadowRenderer.draw(' "$U/Main-new.cpp")" -eq 1

test "$(grep -Fc 'meadowRenderer.update(' "$U/Main-new.cpp")" -eq 1

echo "[2/6] Checking existing project..."

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"
then
    echo "[ERROR] Main.cpp changed after backup."
    exit 1
fi

test -s Game/World/Physics/BoulderShape.hpp
test -s Game/World/Physics/BoulderCollision.hpp

for f in MeadowGenerator.hpp MeadowRenderer.hpp
do
    if test -e "$V/$f" &&
       ! cmp -s "$V/$f" "$U/$f"
    then
        echo "[ERROR] Existing header differs: $f"
        exit 1
    fi
done

for f in Meadow.vert Meadow.frag
do
    if test -e "$S/$f" &&
       ! cmp -s "$S/$f" "$U/$f"
    then
        echo "[ERROR] Existing shader differs: $f"
        exit 1
    fi
done

echo "[3/6] Preparing isolated headers..."

mkdir -p "$O/$V"

cp "$U/MeadowGenerator.hpp" "$O/$V/"
cp "$U/MeadowRenderer.hpp" "$O/$V/"

echo "[4/6] Running procedural vegetation tests..."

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

echo "[5/6] Checking full C++ integration..."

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

echo "[6/6] Installing Living Meadows..."

mkdir -p "$V"
mkdir -p "$S"

cp "$U/MeadowGenerator.hpp" "$V/"
cp "$U/MeadowRenderer.hpp" "$V/"

cp "$U/Meadow.vert" "$S/"
cp "$U/Meadow.frag" "$S/"

cp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo ""
echo "======================================="
echo " LIVING MEADOWS INSTALLED"
echo " ARCHIPELAGO v0.0.3-dev.6"
echo "======================================="
