#!/usr/bin/env bash

ERRORS=0

check() {
    local file="$1"
    local pattern="$2"
    local name="$3"

    if grep -Fq "$pattern" "$file"; then
        echo "[OK] $name"
    else
        echo "[ERROR] $name"
        ERRORS=$((ERRORS + 1))
    fi
}

echo
echo "======================================"
echo " ARCHIPELAGO UPDATE VERIFICATION"
echo " v0.0.2-dev.4"
echo "======================================"

check Game/Main.cpp \
"v0.0.2-dev.4" \
"Game version"

check Game/Main.cpp \
"Climate::generate" \
"Climate generator"

check Game/Main.cpp \
"meadowTexture.load" \
"Meadow texture loader"

check Game/Main.cpp \
"wildTexture.load" \
"Wild texture loader"

check Game/Main.cpp \
"dryTexture.load" \
"Dry texture loader"

check Game/Main.cpp \
"uTemperature" \
"Temperature uniform"

check Game/Main.cpp \
"uHumidity" \
"Humidity uniform"

check Game/World/Climate/Climate.hpp \
"struct Climate" \
"Climate module"

check Assets/Shaders/World.frag \
"vec3 stochasticMaterial" \
"Stochastic texture sampling"

check Assets/Shaders/World.frag \
"vec3 climateGround" \
"Climate material shader"

check Assets/Shaders/World.frag \
"vec3 ground = climateGround" \
"Climate rendering integration"

check Assets/Shaders/World.frag \
"uMeadowTexture" \
"Meadow shader sampler"

check Assets/Shaders/World.frag \
"uWildTexture" \
"Wild shader sampler"

check Assets/Shaders/World.frag \
"uDryTexture" \
"Dry shader sampler"

check Assets/Shaders/World.frag \
"distanceBlend" \
"Distance-based blending"

for name in Meadow Wild Dry; do
    if [ -s "Assets/Textures/Terrain/Grass/$name.jpg" ]; then
        echo "[OK] $name.jpg"
    else
        echo "[ERROR] $name.jpg missing"
        ERRORS=$((ERRORS + 1))
    fi
done

echo "======================================"

if [ "$ERRORS" -ne 0 ]; then
    echo "VERIFICATION FAILED: $ERRORS errors"
    exit 1
fi

echo "SOURCE VERIFICATION SUCCESSFUL"
echo "Ready for compilation."
echo "======================================"
