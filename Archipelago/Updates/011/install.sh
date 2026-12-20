#!/usr/bin/env bash

set -euo pipefail

check()
{
    local file="$1"
    local pattern="$2"
    local expected="$3"

    local actual

    actual=$(grep -Ec "$pattern" "$file" || true)

    if [ "$actual" != "$expected" ]; then
        echo "[ERROR] $file"
        echo "Pattern: $pattern"
        echo "Expected: $expected"
        echo "Found: $actual"
        exit 1
    fi

    echo "[OK] $pattern"
}

echo
echo "======================================"
echo " ARCHIPELAGO v0.0.2-dev.7D"
echo " WATER INTEGRATION & RANDOM WORLDS"
echo "======================================"

check Updates/011/WorldSeed.hpp \
'class WorldSeed' 1

check Updates/011/Main-new.cpp \
'WorldSeed::initial' 1

check Updates/011/Main-new.cpp \
'WorldSeed::next' 1

check Updates/011/Main-new.cpp \
'\+\+seed;' 0

check Updates/011/Main-new.cpp \
'dev\.7D' 2

check Updates/011/RiverGenerator-release.hpp \
'RIVER GENERATOR V3' 1

check Updates/011/RiverGenerator-release.hpp \
'CHANNEL DISTRIBUTION' 1

check Updates/011/RiverGenerator-release.hpp \
'Surface: UNIFIED OCEAN' 1

check Updates/011/RiverGenerator-release.hpp \
'oceanMask.swap' 1

check Updates/011/RiverGenerator-release.hpp \
'bool hasMarineChannel' 1

check Updates/011/RiverGenerator-release.hpp \
'const float crossProbability' 1

check Updates/011/RiverGenerator-release.hpp \
'extendEntrance\(true\)' 1

check Updates/011/RiverGenerator-release.hpp \
'extendEntrance\(false\)' 1

check Updates/011/RiverGenerator-release.hpp \
'float estuary = 0.0f;' 1

check Updates/011/RiverGenerator-release.hpp \
'sample.estuary =' 1

check Updates/011/World-new.vert \
'out float vEstuary;' 1

check Updates/011/World-new.frag \
'in float vEstuary;' 1

check Updates/011/World-new.frag \
'vec3 oceanAtMouth = renderOcean' 1

check Updates/011/World-new.frag \
'float mouthBlend =' 1

echo
echo "[INSTALLING]"

cp Updates/011/WorldSeed.hpp \
Game/World/Generation/WorldSeed.hpp

cp Updates/011/Main-new.cpp \
Game/Main.cpp

cp Updates/011/RiverGenerator-release.hpp \
Game/World/Hydrology/RiverGenerator.hpp

cp Updates/011/World-new.vert \
Assets/Shaders/World.vert

cp Updates/011/World-new.frag \
Assets/Shaders/World.frag

echo
echo "[OK] Update 011 source files installed."
echo "[INFO] Compilation and runtime tests required."
