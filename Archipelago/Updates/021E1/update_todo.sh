#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021E1/installed.ok

grep -Fq \
'[SHRUBS] ALL TESTS PASSED' \
Updates/021E1/Tests/results.log

sed -i \
-e 's/- \[ \] Launch v0.0.3-dev.6C\./- [x] Launch v0.0.3-dev.6C./' \
-e 's/- \[ \] Verify GLSL compilation\./- [x] Verify GLSL compilation./' \
-e 's/- \[ \] Verify one meadow draw call\./- [x] Verify one meadow draw call./' \
Docs/TODO.md

if ! grep -q 'UPDATE-021E1-SHRUB-REALISM' Docs/TODO.md
then
cat >> Docs/TODO.md <<'TODO'

<!-- UPDATE-021E1-SHRUB-REALISM -->

## Update 021E — Runtime results

- [x] Launch Wild Vegetation V1.
- [x] Confirm all nine generator variants.
- [x] Confirm meadow rendering.
- [x] Confirm single draw call in V1.
- [x] Confirm 6314 cached plants in reference scene.
- [x] Complete 4500-chunk synthetic CPU benchmark.
- [x] Record average CPU generation of 0.0260339 ms.
- [x] Identify unacceptable triangular shrub appearance.
- [ ] Obtain acceptance of improved shrub appearance.

## Update 021E.1 — Shrub Realism Overhaul

### Geometry implementation

- [x] Remove original single-triangle shrub leaves.
- [x] Implement eight primary branches.
- [x] Implement 32 secondary twigs.
- [x] Implement 224 individual leaves.
- [x] Implement eight-triangle leaf surfaces.
- [x] Implement curved leaf surfaces.
- [x] Implement individual leaf orientation.
- [x] Implement leaf size variation.
- [x] Implement leaf flutter.
- [x] Improve branch thickness.
- [x] Attach leaves directly to secondary twigs.

### Materials

- [x] Implement procedural primary leaf veins.
- [x] Implement procedural secondary leaf veins.
- [x] Implement leaf pigmentation variation.
- [x] Implement approximate leaf transmission.
- [x] Implement inner canopy darkening.
- [x] Implement distance-based leaf detail fading.

### Renderer

- [x] Separate shrub geometry from smaller vegetation.
- [x] Preserve existing instance data layout.
- [x] Preserve shared instance streaming buffer.
- [x] Implement base-instance drawing.
- [x] Limit meadow and shrub groups to two draw calls.
- [x] Update triangle diagnostics.
- [x] Implement visible shrub counters.

### Automated testing

- [x] Verify branch index calculations.
- [x] Verify twig index calculations.
- [x] Verify leaf index calculations.
- [x] Verify 5664 vertices per shrub.
- [x] Verify 1888 triangles per shrub.
- [x] Verify regular and shrub instance partition.
- [x] Verify C++ integration.

### Runtime verification

- [ ] Compile Shrub Realism V2.
- [ ] Launch v0.0.3-dev.6C.1.
- [ ] Verify new GLSL shader compilation.
- [ ] Verify shrub geometry in game.
- [ ] Verify leaf appearance.
- [ ] Verify branch attachment.
- [ ] Verify wind animation.
- [ ] Verify two draw calls when shrubs are visible.
- [ ] Verify flowers and clover remain unchanged.
- [ ] Measure shrub GPU cost.
- [ ] Obtain visual acceptance.

### Future realism

- [ ] Implement distance-based shrub geometry LOD.
- [ ] Implement curved woody branches.
- [ ] Implement detailed leaf materials.
- [ ] Improve fern geometry.
- [ ] Improve wild herb geometry.
- [ ] Improve seed grass silhouettes.
- [ ] Implement shrub contact shadows.
- [ ] Implement dynamic vegetation shadows.
- [ ] Implement vegetation interaction.

TODO
fi

echo "[OK] Things To-Do updated."
