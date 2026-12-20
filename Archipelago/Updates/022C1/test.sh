#!/usr/bin/env bash
set -euo pipefail

U=Updates/022C1
H=Engine/Renderer/Shadows
O="$U/Overlay"

mkdir -p "$O/$H"
mkdir -p "$H"

rm -f "$U/tests.ok"

echo
echo "=========================================="
echo " PELAGOS ENGINE"
echo " CASCADED SHADOW MAPS V1"
echo "=========================================="

cp "$U/ShadowSettings.hpp" \
    "$O/$H/ShadowSettings.hpp"

cp "$U/ShadowCascades.hpp" \
    "$O/$H/ShadowCascades.hpp"

echo "[1/3] Compiling CSM mathematics..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    "$U/Tests/test_cascades.cpp" \
    -o "$U/Tests/test_cascades.exe"

echo "[2/3] Running cascade stress tests..."

"$U/Tests/test_cascades.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[CSM TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

echo "[3/3] Installing verified shadow headers..."

for name in ShadowSettings.hpp ShadowCascades.hpp; do

    if test -f "$H/$name"; then
        cp -n "$H/$name" "$U/Backup/$name"
    fi

    cp "$U/$name" "$H/$name"

    cmp "$U/$name" "$H/$name"

done

touch "$U/tests.ok"

echo
echo "[SUCCESS] CSM mathematics installed."
echo "[INFO] GPU integration pending."
