#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/021B3
O="$U/Overlay"
B="$U/Backup"

rm -f "$U/installed.ok"

echo ""
echo "========================================"
echo " ARCHIPELAGO - BOULDER PHYSICS V1"
echo " Update 021B.3"
echo "========================================"

echo "[1/6] Validating generated files..."

test -s "$U/BoulderShape.hpp"
test -s "$U/BoulderCollision.hpp"
test -s "$U/PlayerController.hpp"
test -s "$U/SpawnFinder.hpp"
test -s "$U/Main-new.cpp"

grep -Fq 'struct BoulderShape' "$U/BoulderShape.hpp"
grep -Fq 'class BoulderCollision' "$U/BoulderCollision.hpp"
grep -Fq 'BOULDER PHYSICS V1' "$U/PlayerController.hpp"
grep -Fq 'spawnCollision.canSpawn' "$U/SpawnFinder.hpp"

test "$(grep -Fc 'boulderCollision.resolveHorizontal(' "$U/PlayerController.hpp")" -eq 2

test "$(grep -Fc 'boulderCollision.supportHeight(' "$U/PlayerController.hpp")" -eq 2

test "$(grep -Fc 'v0.0.3-dev.5B.3' "$U/Main-new.cpp")" -eq 2

echo "[2/6] Checking current source version..."

check_source()
{
    local current="$1"
    local backup="$2"
    local generated="$3"

    if cmp -s "$current" "$backup" ||
       cmp -s "$current" "$generated"
    then
        return 0
    fi

    echo "[ERROR] File changed after backup: $current"
    exit 1
}

check_source \
Game/Main.cpp \
"$B/Main.cpp" \
"$U/Main-new.cpp"

check_source \
Game/Player/PlayerController.hpp \
"$B/PlayerController.hpp" \
"$U/PlayerController.hpp"

check_source \
Game/Player/SpawnFinder.hpp \
"$B/SpawnFinder.hpp" \
"$U/SpawnFinder.hpp"

for f in BoulderShape.hpp BoulderCollision.hpp
do
    if test -e "Game/World/Physics/$f" &&
       ! cmp -s "Game/World/Physics/$f" "$U/$f"
    then
        echo "[ERROR] Existing physics header differs: $f"
        exit 1
    fi
done

echo "[3/6] Preparing isolated headers..."

mkdir -p "$O/Game/World/Physics"
mkdir -p "$O/Game/Player"

cp "$U/BoulderShape.hpp" "$O/Game/World/Physics/"
cp "$U/BoulderCollision.hpp" "$O/Game/World/Physics/"
cp "$U/PlayerController.hpp" "$O/Game/Player/"
cp "$U/SpawnFinder.hpp" "$O/Game/Player/"

echo "[4/6] Compiling and running physics tests..."

g++ \
-std=c++20 \
-O2 \
-Wall \
-Wextra \
-Wpedantic \
-I"$O" \
-I. \
-IGame \
"$U/Tests/test_boulders.cpp" \
-o "$U/Tests/test_boulders.exe"

"./$U/Tests/test_boulders.exe" \
| tee "$U/Tests/results.log"

grep -Fq \
'[BOULDER PHYSICS] ALL TESTS PASSED' \
"$U/Tests/results.log"

echo "[5/6] Checking full game C++ integration..."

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

echo "[6/6] Installing validated files..."

cp "$U/BoulderShape.hpp" Game/World/Physics/
cp "$U/BoulderCollision.hpp" Game/World/Physics/
cp "$U/PlayerController.hpp" Game/Player/
cp "$U/SpawnFinder.hpp" Game/Player/
cp "$U/Main-new.cpp" Game/Main.cpp

touch "$U/installed.ok"

echo ""
echo "========================================"
echo " BOULDER PHYSICS V1 INSTALLED"
echo " Version: v0.0.3-dev.5B.3"
echo "========================================"
