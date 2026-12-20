#!/usr/bin/env bash
set -euo pipefail

echo "========== MAIN RENDER PIPELINE =========="

sed -n '720,990p' Game/Main.cpp

echo
echo "========== TERRAIN HEADER =========="

cat Game/World/Terrain.hpp

echo
echo "========== TERRAIN DRAW FUNCTIONS =========="

grep -n -A 45 -E \
'Terrain::draw\(|Terrain::drawVisible|Terrain::prepareVisibility' \
Game/World/Terrain.cpp || true

echo
echo "========== TERRAIN VERTEX SHADER =========="

cat Assets/Shaders/World.vert

echo
echo "========== WORLD FRAGMENT INTERFACE =========="

grep -nE \
'^(layout|uniform|in |out |const |void |vec[234] |float )' \
Assets/Shaders/World.frag || true

echo
echo "========== STONE RENDERER LOCATION =========="

find Game -name 'StoneRenderer.hpp'

echo
echo "========== STONE RENDERER INTERFACE =========="

find Game -name 'StoneRenderer.hpp' -exec \
grep -nE \
'void |class |struct |GLuint|glDraw|glBind|shader|Shader|visible|instances|mesh|LOD|lod' \
{} \;

echo
echo "========== STONE VERTEX SHADER =========="

cat Assets/Shaders/Environment/Stone.vert

echo
echo "========== SHADER ENGINE =========="

cat Engine/Renderer/Shader.hpp

echo
echo "========== GPU PROFILER =========="

cat Engine/Diagnostics/GpuProfiler.hpp
