#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

UPDATE="Updates/013"

echo "======================================"
echo " ARCHIPELAGO v0.0.2-dev.8A"
echo " PERFORMANCE AND DIAGNOSTICS"
echo "======================================"

test -s "$UPDATE/Backup/Main.cpp"
test -s "$UPDATE/GpuProfiler.hpp"
test -s "$UPDATE/PerformanceMonitor.hpp"
test -s "$UPDATE/integrate.awk"

grep -q 'class GpuProfiler' \
"$UPDATE/GpuProfiler.hpp"

grep -q 'class PerformanceMonitor' \
"$UPDATE/PerformanceMonitor.hpp"

if ! grep -q 'v0.0.2-dev.7E' "$UPDATE/Backup/Main.cpp"; then
    echo "[ERROR] Expected dev.7E source code."
    exit 1
fi

if grep -q 'PerformanceMonitor performance' "$UPDATE/Backup/Main.cpp"; then
    echo "[ERROR] Backup already contains profiler."
    exit 1
fi

awk -f "$UPDATE/integrate.awk" \
"$UPDATE/Backup/Main.cpp" \
> "$UPDATE/Main-body.cpp"

{
    echo '#include "Engine/Diagnostics/PerformanceMonitor.hpp"'
    echo ''
    cat "$UPDATE/Main-body.cpp"
} > "$UPDATE/Main-new.cpp"

check_one()
{
    local marker="$1"
    local count

    count=$(grep -Fc "$marker" "$UPDATE/Main-new.cpp" || true)

    if [ "$count" != "1" ]; then
        echo "[ERROR] Invalid marker: $marker"
        echo "[ERROR] Count: $count"
        exit 1
    fi
}

check_one 'Pelagos::PerformanceMonitor performance;'
check_one 'performance.beginFrame();'
check_one 'performance.skyFinished();'
check_one 'performance.terrainFinished();'
check_one 'performance.oceanFinished();'
check_one 'performance.riversFinished();'
check_one 'performance.beforeSwap();'
check_one 'performance.afterSwap(seed);'

grep -q 'v0.0.2-dev.8A' "$UPDATE/Main-new.cpp"

mkdir -p Engine/Diagnostics

cp "$UPDATE/GpuProfiler.hpp" \
Engine/Diagnostics/GpuProfiler.hpp

cp "$UPDATE/PerformanceMonitor.hpp" \
Engine/Diagnostics/PerformanceMonitor.hpp

cp "$UPDATE/Main-new.cpp" Game/Main.cpp

echo "[OK] GPU profiler installed."
echo "[OK] Performance monitor installed."
echo "[OK] Main loop integration installed."
echo "[OK] Version updated."
echo "[OK] Installation completed."
