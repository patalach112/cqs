#!/usr/bin/env bash

set -euo pipefail

check()
{
    local file="$1"
    local pattern="$2"
    local expected="$3"

    local found

    found=$(grep -Ec "$pattern" "$file" || true)

    if [ "$found" != "$expected" ]; then
        echo "[ERROR] $file"
        echo "Pattern: $pattern"
        echo "Expected: $expected"
        echo "Found: $found"
        exit 1
    fi

    echo "[OK] $pattern"
}

echo
echo "======================================"
echo " ARCHIPELAGO v0.0.2-dev.7E"
echo " NAVIGABLE WATERWAYS"
echo "======================================"

check Updates/012/Main-new.cpp \
'dev\.7E' 2

check Updates/012/RiverGenerator-new.hpp \
'RIVER GENERATOR V4' 1

check Updates/012/RiverGenerator-new.hpp \
'WATERWAY PROFILE' 1

check Updates/012/RiverGenerator-new.hpp \
'NAVIGATION ANALYSIS' 1

check Updates/012/RiverGenerator-new.hpp \
'MAJOR NATURAL STRAIT' 1

check Updates/012/RiverGenerator-new.hpp \
'DEEP SHIPPING CHANNEL' 1

check Updates/012/RiverGenerator-new.hpp \
'const float deepCore' 1

check Updates/012/RiverGenerator-new.hpp \
'const float bedShape' 1

check Updates/012/RiverGenerator-new.hpp \
'marineCenterline = route;' 1

check Updates/012/RiverGenerator-new.hpp \
'k <= 24' 1

check Updates/012/Terrain-new.hpp \
'void releaseRiverBuffers' 1

check Updates/012/Terrain-new.hpp \
'generationNumber = 0' 1

check Updates/012/Terrain-new.cpp \
'void Terrain::releaseRiverBuffers' 1

check Updates/012/Terrain-new.cpp \
'WORLD REGENERATION' 1

check Updates/012/Terrain-new.cpp \
'No freshwater buffers retained' 1

check Updates/012/Terrain-new.cpp \
'Current height and ocean maps bound' 1

echo
echo "[INSTALLING]"

cp Updates/012/Main-new.cpp \
Game/Main.cpp

cp Updates/012/Terrain-new.hpp \
Game/World/Terrain.hpp

cp Updates/012/Terrain-new.cpp \
Game/World/Terrain.cpp

cp Updates/012/RiverGenerator-new.hpp \
Game/World/Hydrology/RiverGenerator.hpp

echo
echo "[OK] dev.7E source files installed."
echo "[INFO] Compilation and runtime validation required."
