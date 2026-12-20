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
echo "===== ARCHIPELAGO DEV.7C ====="

check Updates/010/Main-new.cpp 'dev\.7C' 2

check Updates/010/CrossIslandChannel.hpp \
'class CrossIslandChannel' 1

check Updates/010/RiverGenerator-new.hpp \
'RIVER GENERATOR V2' 1

check Updates/010/RiverGenerator-new.hpp \
'CrossIslandChannel::find' 1

check Updates/010/RiverGenerator-new.hpp \
'HYDROCLIMATE V2' 1

check Updates/010/RiverGenerator-new.hpp \
'const float dischargeIndex' 1

check Updates/010/RiverGenerator-new.hpp \
'std::vector<glm::vec2> route;' 1

check Updates/010/RiverGenerator-new.hpp \
'CROSS-ISLAND TIDAL CHANNEL' 1

check Updates/010/RiverGenerator-new.hpp \
'sample.tidal = crossing' 1

check Updates/010/RiverGenerator-new.hpp \
'const float baseRadius =' 0

check Updates/010/World-new.frag \
'bool tidal = riverData.x' 1

check Updates/010/World-new.frag \
'float displacement = tidal' 1

check Updates/010/World-new.frag \
'float flowSpeed =' 0

echo
echo "[INSTALLING]"

cp Updates/010/CrossIslandChannel.hpp \
Game/World/Hydrology/CrossIslandChannel.hpp

cp Updates/010/RiverGenerator-new.hpp \
Game/World/Hydrology/RiverGenerator.hpp

cp Updates/010/World-new.frag \
Assets/Shaders/World.frag

cp Updates/010/Main-new.cpp Game/Main.cpp

echo "[OK] dev.7C source files installed."
