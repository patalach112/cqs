#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/020/installed.ok

grep -Fq 'v0.0.3-dev.4' Game/Main.cpp

sed -i \
's/- \[ \] Confirm grass shader compilation at runtime\./- [x] Confirm grass shader compilation at runtime./' \
Docs/TODO.md

sed -i \
's/- \[ \] Confirm visible 3D vegetation\./- [x] Confirm visible 3D vegetation./' \
Docs/TODO.md

if ! grep -q 'UPDATE-020-GRASS-OVERHAUL' Docs/TODO.md; then

cat >> Docs/TODO.md <<'TODO'

---

## UPDATE-020-GRASS-OVERHAUL

### v0.0.3-dev.4 - Realistic Grass Overhaul V2

### Vegetation V1 - Confirmed results

- [x] Grass V1 compilation confirmed.
- [x] Grass shaders working in game.
- [x] Visible geometric grass confirmed.
- [x] Vegetation streaming operational.
- [x] Tropical climate vegetation confirmed.
- [x] First runtime diagnostics received.

Reference hardware:
- NVIDIA GeForce GTX 970
- Intel Core i5-3470
- 24 GB DDR3

Reference seed: 84729521
Grass V1 initial streaming:
- 109 chunks
- 35775 instances
- 178875 blades submitted
- 1.63765 MiB instance buffer
- 10.5434 ms initial streaming CPU cost

### Grass Overhaul V2 - Implementation

- [x] Micro grass geometry.
- [x] Medium grass geometry.
- [x] Wild grass geometry.
- [x] Increase near grass blade count to 125 per instance.
- [x] Reduce individual blade width.
- [x] Improve irregular grass placement.
- [x] Increase wet climate coverage.
- [x] Independent grass layer heights.
- [x] Independent wind responses.
- [x] Updated grass colors.
- [x] Updated grass lighting.
- [x] GPU vegetation LOD selection by CPU chunk distance.
- [x] Three vegetation geometry levels.
- [x] Extend maximum geometry distance to 70 m.
- [x] Smooth geometry layer transitions.
- [x] Vegetation frustum culling.
- [x] Separate GPU buffers for vegetation chunks.
- [x] Recycle unused vegetation buffers.
- [x] Incremental vegetation streaming.
- [x] Prioritize nearby vegetation chunks.
- [x] Add streaming CPU budget.
- [x] Procedural ground grass material.
- [x] Distance-dependent grass ground compensation.
- [x] Fine ground detail filtering.
- [x] F10 geometry and material toggle.
- [x] Detailed Grass V2 diagnostics.
- [x] Standalone C++ generator tests.
- [x] Main.cpp syntax verification.

### Grass V2 - Runtime verification

- [ ] Compile Grass Overhaul V2.
- [ ] Confirm Grass V2 shader compilation.
- [ ] Confirm micro grass visibility.
- [ ] Confirm realistic near grass density.
- [ ] Confirm middle distance grass coverage.
- [ ] Verify distant vegetation transition.
- [ ] Verify grass colors match terrain.
- [ ] Verify no obvious grass rendering boundary.
- [ ] Check grass placement on slopes.
- [ ] Check grass placement near freshwater.
- [ ] Check grass placement near beaches.
- [ ] Check F5 regeneration.
- [ ] Check F10 visibility toggle.
- [ ] Benchmark Grass V2 enabled versus disabled.
- [ ] Benchmark vegetation CPU draw submission.
- [ ] Benchmark grass streaming frame-time spikes.

### Further improvements

- [ ] Individual grass blade curvature.
- [ ] Advanced grass self-shadowing.
- [ ] Grass bending under player movement.
- [ ] Grass flattening and persistent tracks.
- [ ] Detailed soil material replacement.
- [ ] Terrain normal maps.
- [ ] Terrain roughness maps.
- [ ] Rock and stone distribution.
- [ ] Procedural small flowers.
- [ ] Procedural bushes.
- [ ] Procedural forests.
- [ ] Distant forest impostors.
- [ ] Dynamic vegetation shadows.
- [ ] Separate GPU grass profiler.
- [ ] Vegetation quality presets.
- [ ] Asynchronous vegetation generation.
- [ ] GPU-driven vegetation multi-draw.

TODO

fi

echo "=== THINGS TO-DO UPDATED ==="
