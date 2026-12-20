#!/usr/bin/env bash

set -euo pipefail

U="Updates/021F"
B="$U/Backup"
O="$U/Overlay"

rm -f "$U/installed.ok"

mkdir -p "$O/Game/World/Vegetation"
mkdir -p "$O/Engine/Diagnostics"

echo "======================================"
echo " ARCHIPELAGO UPDATE 021F"
echo " Vegetation Performance Overhaul"
echo "======================================"

echo "[1/7] Checking backup version..."

grep -Fq 'v0.0.3-dev.6C.1' "$B/Main.cpp"

echo "[2/7] Generating integration files..."

awk -f "$U/performance.awk" \
    "$B/PerformanceMonitor.hpp" \
    > "$U/PerformanceMonitor.hpp"

awk -f "$U/main.awk" \
    "$B/Main.cpp" \
    > "$U/Main-new.cpp"

echo "[3/7] Checking implementation markers..."

grep -Fq 'VEGETATION SYSTEM V3' "$U/GrassRenderer.hpp"
grep -Fq 'GRASS STREAMING V3' "$U/GrassRenderer.hpp"
grep -Fq 'GRASS V3 DIAGNOSTICS' "$U/GrassRenderer.hpp"

grep -Fq 'glDrawArraysInstancedBaseInstance(' \
    "$U/GrassRenderer.hpp"

grep -Fq '125, 25, 5' "$U/GrassRenderer.hpp"

grep -Fq 'TimestampCount = 8' "$U/GpuProfiler.hpp"

grep -Fq 'gpuGeology += result.geology' \
    "$U/PerformanceMonitor.hpp"

grep -Fq 'gpuGrass += result.grass' \
    "$U/PerformanceMonitor.hpp"

grep -Fq 'gpuMeadow += result.meadow' \
    "$U/PerformanceMonitor.hpp"

grep -Fq 'performance.terrainFinished();' "$U/Main-new.cpp"
grep -Fq 'performance.geologyFinished();' "$U/Main-new.cpp"
grep -Fq 'performance.grassFinished();' "$U/Main-new.cpp"
grep -Fq 'performance.meadowFinished();' "$U/Main-new.cpp"

grep -Fq 'v0.0.3-dev.6D' "$U/Main-new.cpp"

if grep -Fq 'GL_STATIC_DRAW' "$U/GrassRenderer.hpp"; then
    echo "[ERROR] Old static buffer code detected."
    exit 1
fi

if [ "$(grep -Fc 'glBufferData(' "$U/GrassRenderer.hpp")" -ne 1 ]; then
    echo "[ERROR] Unexpected GPU upload code."
    exit 1
fi

echo "[4/7] Checking local files..."

check_source()
{
    local current="$1"
    local original="$2"
    local replacement="$3"

    if cmp -s "$current" "$original"; then
        return 0
    fi

    if cmp -s "$current" "$replacement"; then
        return 0
    fi

    echo "[ERROR] Local file changed: $current"
    echo "Installation stopped to protect local changes."
    exit 1
}

check_source \
    Game/Main.cpp \
    "$B/Main.cpp" \
    "$U/Main-new.cpp"

check_source \
    Game/World/Vegetation/GrassRenderer.hpp \
    "$B/GrassRenderer.hpp" \
    "$U/GrassRenderer.hpp"

check_source \
    Engine/Diagnostics/GpuProfiler.hpp \
    "$B/GpuProfiler.hpp" \
    "$U/GpuProfiler.hpp"

check_source \
    Engine/Diagnostics/PerformanceMonitor.hpp \
    "$B/PerformanceMonitor.hpp" \
    "$U/PerformanceMonitor.hpp"

cmp Game/World/Vegetation/GrassGenerator.hpp \
    "$B/GrassGenerator.hpp"

echo "[5/7] Running batching tests..."

g++ -std=c++20 -O2 \
    -Wall -Wextra -Wpedantic \
    -I. -IGame \
    "$U/Tests/test_batching.cpp" \
    -o "$U/Tests/test_batching.exe"

"$U/Tests/test_batching.exe" \
    | tee "$U/Tests/results.log"

grep -Fq '[GRASS BATCHING] ALL TESTS PASSED' \
    "$U/Tests/results.log"

echo "[6/7] Checking complete C++ integration..."

cp "$U/GrassRenderer.hpp" \
    "$O/Game/World/Vegetation/GrassRenderer.hpp"

cp "$U/GpuProfiler.hpp" \
    "$O/Engine/Diagnostics/GpuProfiler.hpp"

cp "$U/PerformanceMonitor.hpp" \
    "$O/Engine/Diagnostics/PerformanceMonitor.hpp"

g++ -std=c++20 \
    -Wall -Wextra -Wpedantic \
    -I"$O" -I. -IGame \
    -fsyntax-only "$U/Main-new.cpp"

echo "[7/7] Installing update..."

cp "$U/GrassRenderer.hpp" \
    Game/World/Vegetation/GrassRenderer.hpp

cp "$U/GpuProfiler.hpp" \
    Engine/Diagnostics/GpuProfiler.hpp

cp "$U/PerformanceMonitor.hpp" \
    Engine/Diagnostics/PerformanceMonitor.hpp

cp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/Main-new.cpp" Game/Main.cpp

cmp "$U/GrassRenderer.hpp" \
    Game/World/Vegetation/GrassRenderer.hpp

cmp "$U/GpuProfiler.hpp" \
    Engine/Diagnostics/GpuProfiler.hpp

cmp "$U/PerformanceMonitor.hpp" \
    Engine/Diagnostics/PerformanceMonitor.hpp

sed -i '/<!-- UPDATE-021F-PERFORMANCE -->/,$ {
    /Separate grass generation/s/- \[ \]/- [x]/
    /Implement CPU grass chunk/s/- \[ \]/- [x]/
    /Implement shared GPU/s/- \[ \]/- [x]/
    /Group visible grass/s/- \[ \]/- [x]/
    /Limit grass rendering/s/- \[ \]/- [x]/
    /Avoid redundant instance/s/- \[ \]/- [x]/
    /Measure grass queue/s/- \[ \]/- [x]/
    /Measure grass CPU/s/- \[ \]/- [x]/
    /Measure grass instance/s/- \[ \]/- [x]/
    /Measure grass GPU/s/- \[ \]/- [x]/
    /Separate GPU stage/s/- \[ \]/- [x]/
}' Docs/TODO.md

touch "$U/installed.ok"

echo "======================================"
echo " UPDATE 021F INSTALLED"
echo " PELAGOS ENGINE v0.0.3-dev.6D"
echo " Synthetic tests: PASSED"
echo " C++ syntax: PASSED"
echo " Full build: PENDING"
echo " Runtime verification: PENDING"
echo "======================================"
