#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021/Recovery/grass-recovered.ok

SOURCE="Updates/021/Backup/SpawnFinder.hpp"
TARGET="Game/Player/SpawnFinder.hpp"

awk -f Updates/021/fix_spawn.awk \
"$SOURCE" \
> Updates/021/SpawnFinder-new.hpp

echo
echo "=== SPAWN FINDER CHANGES ==="

diff -u "$SOURCE" Updates/021/SpawnFinder-new.hpp || true

OLD_COUNT=$(grep -Fc 'surface.waterAt(x, z).present' "$SOURCE")

NEW_COUNT=$(grep -Fc 'surface.waterAt(x, z).present' \
Updates/021/SpawnFinder-new.hpp)

test "$OLD_COUNT" -eq "$NEW_COUNT"

cp "$TARGET" Updates/021/Recovery/SpawnFinder-current.hpp

cp Updates/021/SpawnFinder-new.hpp "$TARGET"

if ! g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -Werror=misleading-indentation \
    -I. -IGame \
    -fsyntax-only \
    Updates/021/Main-new.cpp
then
    cp Updates/021/Recovery/SpawnFinder-current.hpp "$TARGET"

    echo "[ERROR] SpawnFinder validation failed."
    echo "[RESTORED] Previous SpawnFinder."

    exit 1
fi

touch Updates/021/Recovery/spawn-fixed.ok

echo
echo "=== SPAWN FINDER WARNING FIX VERIFIED ==="
