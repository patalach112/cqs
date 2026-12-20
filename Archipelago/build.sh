#!/usr/bin/env bash
set -e

cd "$(dirname "$0")"

echo "======================================"
echo " ARCHIPELAGO - BUILD SYSTEM"
echo " PELAGOS ENGINE"
echo "======================================"

cmake -S . -B build \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release

cmake --build build --parallel

echo ""
echo "======================================"
echo " BUILD SUCCESSFUL"
echo "======================================"
