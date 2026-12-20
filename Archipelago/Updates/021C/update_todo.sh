#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021C/installed.ok

grep -Fq \
'[MEADOW] ALL TESTS PASSED' \
Updates/021C/Tests/results.log

if ! grep -q 'UPDATE-021C-LIVING-MEADOWS' Docs/TODO.md
then
cat >> Docs/TODO.md <<'TODO'

<!-- UPDATE-021C-LIVING-MEADOWS -->

## Update 021B.3 — Boulder Physics acceptance

- [x] Basic gameplay acceptance by player.
- [x] Boulder collision implementation accepted.
- [ ] Complete detailed movement regression testing.
- [ ] Verify collision performance during extended exploration.

## Update 021C — Living Meadows V1

### Procedural generation

- [x] Implement MeadowGenerator.
- [x] Implement deterministic plant generation.
- [x] Implement clustered vegetation distribution.
- [x] Implement white wildflowers.
- [x] Implement yellow wildflowers.
- [x] Implement purple wildflowers.
- [x] Implement broadleaf meadow plants.
- [x] Implement individual plant height variation.
- [x] Implement plant orientation variation.
- [x] Implement climate-dependent distribution.
- [x] Exclude steep terrain.
- [x] Exclude submerged terrain.
- [x] Exclude boulder footprints.

### Rendering

- [x] Implement MeadowRenderer.
- [x] Implement GPU-generated plant geometry.
- [x] Implement procedural stems.
- [x] Implement procedural leaves.
- [x] Implement procedural flower petals.
- [x] Implement procedural flower centers.
- [x] Implement individual wind animation.
- [x] Implement distance-based visibility fading.
- [x] Implement frustum culling.
- [x] Implement GPU instancing.
- [x] Implement per-chunk static buffers.
- [x] Implement local vegetation streaming.
- [x] Implement world revision cache invalidation.
- [x] Implement M debug toggle.
- [x] Implement meadow diagnostics.

### Automated tests

- [x] Verify deterministic generation.
- [x] Verify climate distribution.
- [x] Verify four plant variants.
- [x] Verify boulder footprint exclusion.
- [x] Verify submerged terrain exclusion.
- [x] Verify Main.cpp C++ syntax.

### Runtime tests

- [ ] Compile Living Meadows V1.
- [ ] Verify shader compilation.
- [ ] Verify wildflower appearance.
- [ ] Verify plant density.
- [ ] Verify flowers coexist with Grass V3.
- [ ] Verify flower height relative to grass.
- [ ] Verify meadow wind animation.
- [ ] Verify M debug toggle.
- [ ] Verify F5 cleanup.
- [ ] Compare M ON and OFF frame times.
- [ ] Verify visual result across different climates.
- [ ] Obtain player visual acceptance.

### Future vegetation

- [ ] Add clover.
- [ ] Add wild herbs.
- [ ] Add meadow weeds.
- [ ] Add ferns.
- [ ] Add low shrubs.
- [ ] Add coastal plants.
- [ ] Add riverbank plants.
- [ ] Add reeds.
- [ ] Add procedural bushes.
- [ ] Add biome-specific flower species.
- [ ] Add vegetation contact shadows.
- [ ] Add player vegetation interaction.
- [ ] Add plant growth and reproduction.
- [ ] Add harvestable plants.
- [ ] Add procedural trees.
- [ ] Add forest ecosystems.

TODO
fi

echo "[OK] Things To-Do updated."
