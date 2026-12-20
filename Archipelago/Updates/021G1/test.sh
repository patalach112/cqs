#!/usr/bin/env bash

set -euo pipefail

U="Updates/021G1"

rm -f "$U/tests.ok"

echo "========================================="
echo " ARCHIPELAGO - SHORELINE ECOLOGY TESTS"
echo "========================================="

g++ \
    -std=c++20 \
    -O2 \
    -Wall \
    -Wextra \
    -Wpedantic \
    -I. \
    -IGame \
    "$U/Tests/test_shoreline.cpp" \
    -o "$U/Tests/test_shoreline.exe"

"$U/Tests/test_shoreline.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[SHORELINE ECOLOGY] ALL TESTS PASSED' \
    "$U/Tests/results.log"

touch "$U/tests.ok"

echo "[OK] Shoreline ecology regression tests complete."
