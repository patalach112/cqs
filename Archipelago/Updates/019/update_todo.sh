#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/019/source-installed.ok

grep -Fq 'grassRenderer.draw' Game/Main.cpp
grep -Fq 'v0.0.3-dev.3' Game/Main.cpp

sed -i 's/- \[ \] Compile Movement V2\./- [x] Compile Movement V2./' Docs/TODO.md

if ! grep -q 'UPDATE-019-LIVING-WORLD' Docs/TODO.md; then

cat >> Docs/TODO.md <<'TODO'

---

## UPDATE-019-LIVING-WORLD

### v0.0.3-dev.3 - Living World / Vegetation V1

### Previous milestone: Movement V2

- [x] Movement V2 implementation.
- [x] Movement V2 compilation.
- [x] General runtime accepted by player.
- [x] Improved walking speed.
- [x] Improved sprint speed.
- [x] Improved acceleration and braking.
- [x] Camera movement interpolation.
- [x] Remove old underwater movement barrier.
- [x] Swimming implementation.
- [x] Diving implementation.
- [x] Water surface collision queries.
- [x] Water-aware player spawning.
- [ ] Dedicated freshwater swimming regression test.
- [ ] Validate steep shoreline exits.
- [ ] Physical interaction with animated waves.
- [ ] Separate free-flight and player input pipelines.

### Vegetation V1 - Implementation

- [x] Procedural grass generator.
- [x] Deterministic vegetation placement.
- [x] Explicit pseudorandom evaluation order.
- [x] Climate-dependent vegetation density.
- [x] Temperature-dependent vegetation growth.
- [x] Grass height variation.
- [x] Dry and moist grass colors.
- [x] Slope restrictions.
- [x] Water exclusion implementation.
- [x] Coastal grass transition.
- [x] Procedural vegetation patches.
- [x] GPU instancing.
- [x] Procedural blade geometry.
- [x] Wind animation implementation.
- [x] Vegetation distance fading.
- [x] Local vegetation chunk caching.
- [x] Vegetation regeneration on world changes.
- [x] Conservative vegetation chunk distance filtering.
- [x] Early vertex shader distance rejection.
- [x] F10 grass visibility toggle.
- [x] Integrate grass rendering into main render loop.
- [x] Standalone vegetation header test.
- [x] Standalone procedural distribution test.
- [x] Main.cpp syntax verification.

### Vegetation V1 - Verification

- [ ] Compile Living World V1.
- [ ] Confirm grass shader compilation at runtime.
- [ ] Confirm visible 3D vegetation.
- [ ] Verify grass alignment with terrain.
- [ ] Verify wind animation.
- [ ] Verify vegetation reset after F5.
- [ ] Verify vegetation exclusion from freshwater.
- [ ] Verify vegetation placement on steep terrain.
- [ ] Verify F10 visibility toggle.
- [ ] Compare tropical and arid vegetation.

### Performance

- [ ] Benchmark GPU vegetation cost.
- [ ] Benchmark CPU vegetation streaming.
- [ ] Profile instance buffer upload stalls.
- [ ] Add separate vegetation GPU profiler.
- [ ] Implement asynchronous vegetation streaming.
- [ ] Implement vegetation quality presets.
- [ ] Implement vegetation frustum culling.
- [ ] Implement multi-distance vegetation LOD.

### Environment roadmap

- [ ] Ground material overhaul.
- [ ] Eliminate noticeable repeating terrain textures.
- [ ] Ground material normal maps.
- [ ] Ground material roughness maps.
- [ ] Small procedural stones.
- [ ] Ground debris and fallen branches.
- [ ] Procedural wildflowers.
- [ ] Procedural shrubs.
- [ ] Procedural trees.
- [ ] Tree species based on climate.
- [ ] Forest generation and density maps.
- [ ] Forest growth and competition.
- [ ] Vegetation LOD and distant impostors.
- [ ] Dynamic vegetation shadows.
- [ ] Grass interaction with player movement.
- [ ] Grass interaction with construction.
- [ ] Physical wind field shared by ocean and vegetation.

### Water and world generation backlog

- [ ] True submerged camera rendering.
- [ ] Underwater light absorption.
- [ ] Underwater fog.
- [ ] Underwater caustics.
- [ ] Oxygen HUD.
- [ ] Water entry and exit sounds.
- [ ] Water splashes.
- [ ] Marine entrance depth validation.
- [ ] Mixed freshwater regeneration stress test.
- [ ] Asynchronous island regeneration.
- [ ] Adaptive geometry LOD for land and ocean.

TODO

fi

echo "=== THINGS TO-DO UPDATED ==="
