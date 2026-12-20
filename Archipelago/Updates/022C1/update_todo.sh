#!/usr/bin/env bash
set -euo pipefail

U=Updates/022C1
TODO=Docs/TODO.md

test -f "$U/tests.ok"

grep -Fq '[CSM TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

if ! grep -Fq 'UPDATE-022C1-CSM-MATHEMATICS' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-022C1-CSM-MATHEMATICS -->

# 022C — Dynamic Shadows

## 022C.1 — Cascaded Shadow Map Mathematics

- [x] Implement shadow quality presets.
- [x] Implement OFF shadow profile.
- [x] Implement LOW shadow profile.
- [x] Implement MEDIUM shadow profile.
- [x] Implement HIGH shadow profile.
- [x] Implement ULTRA shadow profile.
- [x] Implement shadow memory estimation.
- [x] Implement camera frustum slice reconstruction.
- [x] Implement directional light view matrices.
- [x] Implement orthographic shadow projections.
- [x] Implement stable cascade radii.
- [x] Implement light-space texel snapping.
- [x] Implement cascade overlap.
- [x] Implement cascade selection.
- [x] Test 4000 camera configurations.
- [x] Test 13000 calculated cascades.
- [x] Verify 104000 frustum corners.
- [x] Test full camera rotation.
- [x] Validate invalid sunlight rejection.
- [ ] Verify visual shadow stability in game.

## 022C.2 — Shadow GPU Renderer

- [ ] Allocate depth texture arrays.
- [ ] Create depth-only framebuffer.
- [ ] Implement shadow rendering passes.
- [ ] Implement shadow uniform buffer.
- [ ] Connect shadow quality presets.
- [ ] Implement shadow renderer diagnostics.
- [ ] Implement runtime shadow toggle.
- [ ] Add dedicated GPU timing.

## 022C.3 — Terrain and Geological Shadows

- [ ] Implement terrain shadow casting.
- [ ] Implement terrain shadow receiving.
- [ ] Implement boulder shadow casting.
- [ ] Implement boulder shadow receiving.
- [ ] Implement shadow caster visibility checks.
- [ ] Validate terrain self-shadowing.

## 022C.4 — Vegetation Shadow Receiving

- [ ] Implement grass shadow receiving.
- [ ] Implement meadow shadow receiving.
- [ ] Implement shrub shadow receiving.
- [ ] Implement shoreline shadow receiving.

## 022C.5 — Vegetation Shadow Casting

- [ ] Implement shrub shadow casting.
- [ ] Implement selected vegetation shadow casting.
- [ ] Implement shadow-specific vegetation LOD.
- [ ] Synchronize wind deformation with shadows.

## 022C.6 — Shadow Quality

- [ ] Implement PCF filtering.
- [ ] Implement slope-dependent bias.
- [ ] Implement cascade blending.
- [ ] Reduce shadow acne.
- [ ] Reduce detached shadow artifacts.
- [ ] Validate moving camera stability.

## 022C.7 — Performance

- [ ] Implement cascade update scheduling.
- [ ] Implement forced updates after teleportation.
- [ ] Invalidate shadows on terrain regeneration.
- [ ] Measure per-cascade GPU timing.
- [ ] Benchmark GTX 970.
- [ ] Optimize shadow draw calls.

LIST
fi

echo "[SUCCESS] Shadow roadmap updated."
