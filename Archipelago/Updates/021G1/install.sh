#!/usr/bin/env bash

set -euo pipefail

U="Updates/021G1"

test -f "$U/tests.ok"

grep -Fq '[SHORELINE ECOLOGY] ALL TESTS PASSED' \
    "$U/Tests/results.log"

grep -Fq 'v0.0.3-dev.6D' \
    "$U/Backup/Main.cpp"

{
    echo '#include "Game/World/Vegetation/Shoreline/ShorelineGenerator.hpp"'
    sed 's/v0\.0\.3-dev\.6D/v0.0.3-dev.6E.1/g' \
        "$U/Backup/Main.cpp"
} > "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.6E.1' \
    "$U/Main-new.cpp"

if ! cmp -s Game/Main.cpp "$U/Backup/Main.cpp" &&
   ! cmp -s Game/Main.cpp "$U/Main-new.cpp"; then
    echo "[ERROR] Main.cpp changed after backup."
    exit 1
fi

g++ \
    -std=c++20 \
    -Wall \
    -Wextra \
    -Wpedantic \
    -I. \
    -IGame \
    -fsyntax-only \
    "$U/Main-new.cpp"

cp "$U/Main-new.cpp" Game/Main.cpp

sed -i '/### 021G.1 — Shoreline Ecology/,/### 021G.2/ {
    /Implement /s/- \[ \]/- [x]/
    /Differentiate /s/- \[ \]/- [x]/
    /Validate /s/- \[ \]/- [x]/
}' Docs/TODO.md

touch "$U/installed.ok"

echo "[OK] Shoreline ecology foundation installed."
echo "[OK] Version v0.0.3-dev.6E.1"
echo "[INFO] Shoreline rendering remains pending."
