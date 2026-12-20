#!/usr/bin/env bash

set -euo pipefail

echo
echo "=============================="
echo " ARCHIPELAGO UPDATE 009"
echo " v0.0.2-dev.7B"
echo "=============================="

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

check Updates/009/Main-new.cpp 'dev\.7B' 2
check Updates/009/Main-new.cpp '3456\.0f' 2
check Updates/009/Main-new.cpp 'terrain\.drawRivers' 1

check Updates/009/Terrain-new.hpp 'void drawRivers' 1
check Updates/009/Terrain-new.hpp 'riverVAO' 1

check Updates/009/Terrain-new.cpp 'RiverGenerator::generate' 1
check Updates/009/Terrain-new.cpp 'OceanConnectivity::generate' 1
check Updates/009/Terrain-new.cpp 'void Terrain::drawRivers' 1
check Updates/009/Terrain-new.cpp 'std::vector<std::jthread>' 1
check Updates/009/Terrain-new.cpp 'ISLAND GENERATOR V5' 1

check Updates/009/World-new.frag 'vec3 renderRiver' 1
check Updates/009/World-new.frag 'uOcean == 3' 1
check Updates/009/World-new.frag '2560\.0' 0

check Updates/009/World-new.vert 'height \*= shoreAttenuation' 1
check Updates/009/World-new.vert 'out vec3 vRiverData' 1

check Updates/009/IslandGenerator-new.hpp '1252\.8f' 1
check Updates/009/IslandGenerator-new.hpp '1177\.2f' 1
check Updates/009/IslandGenerator-new.hpp '1706\.4f' 1

check Game/World/Hydrology/RiverGenerator.hpp 'class RiverGenerator' 1
check Game/World/Hydrology/RiverGenerator.hpp 'RIVER SUMMARY' 1

echo
echo "[INSTALLING]"

cp Updates/009/Main-new.cpp Game/Main.cpp
cp Updates/009/Terrain-new.hpp Game/World/Terrain.hpp
cp Updates/009/Terrain-new.cpp Game/World/Terrain.cpp

cp Updates/009/IslandGenerator-new.hpp \
Game/World/IslandGenerator.hpp

cp Updates/009/World-new.vert Assets/Shaders/World.vert
cp Updates/009/World-new.frag Assets/Shaders/World.frag

echo
echo "[OK] Update 009 files installed."
echo "[INFO] Compilation and gameplay tests are still required."
