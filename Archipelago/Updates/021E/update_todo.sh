#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021E/installed.ok

grep -Fq \
'[MEADOW] ALL TESTS PASSED' \
Updates/021E/Tests/results.log

sed -i \
-e 's/- \[ \] Launch v0.0.3-dev.6B\./- [x] Launch v0.0.3-dev.6B./' \
-e 's/- \[ \] Verify single meadow draw call\./- [x] Verify single meadow draw call./' \
-e 's/- \[ \] Add ferns\./- [x] Add ferns./' \
-e 's/- \[ \] Add wild herbs\./- [x] Add wild herbs./' \
-e 's/- \[ \] Add meadow weeds\./- [x] Add meadow weeds./' \
-e 's/- \[ \] Add procedural weeds\./- [x] Add procedural weeds./' \
-e 's/- \[ \] Add low shrubs\./- [x] Add low shrubs./' \
Docs/TODO.md

if ! grep -q 'UPDATE-021E-WILD-VEGETATION' Docs/TODO.md
then
cat >> Docs/TODO.md <<'TODO'

<!-- UPDATE-021E-WILD-VEGETATION -->

## Update 021D — Runtime results

- [x] Confirm Vegetation Streaming V2 launch.
- [x] Confirm 49 cached meadow chunks.
- [x] Confirm single meadow draw call.
- [x] Confirm CPU-only chunk generation path.
- [x] Observe peak complete chunk CPU cost of 0.2022 ms.
- [x] Observe peak geology lookup of 0.1665 ms.
- [x] Observe peak plant generation of 0.0988 ms.
- [x] Confirm coexistence with grass and geological objects.
- [ ] Investigate occasional CPU submission stalls.
- [ ] Investigate grass streaming peak of 15.4275 ms.
- [ ] Complete controlled FPS and frame-time comparison.

## Update 021E — Wild Vegetation V1

### Generation

- [x] Implement wild vegetation generator.
- [x] Implement independent random stream.
- [x] Implement regional vegetation variation.
- [x] Implement local vegetation patches.
- [x] Implement procedural ferns.
- [x] Implement tall wild herbs.
- [x] Implement seed-bearing wild grasses.
- [x] Implement low procedural shrubs.
- [x] Implement moisture-dependent distribution.
- [x] Implement temperature-dependent distribution.
- [x] Implement local shrub spacing.
- [x] Implement boulder exclusion.
- [x] Implement underwater exclusion.

### Rendering

- [x] Add fern geometry.
- [x] Add herb stems and leaves.
- [x] Add wild grass seed heads.
- [x] Add shrub branches.
- [x] Add shrub leaf clusters.
- [x] Integrate wind animation.
- [x] Extend instance visibility bounds.
- [x] Preserve shared meadow streaming buffer.
- [x] Preserve single instanced draw command.
- [x] Preserve existing 108-vertex instance format.

### Automated verification

- [x] Verify generation of nine plant variants.
- [x] Verify deterministic generation.
- [x] Verify climate distribution.
- [x] Verify rock footprint exclusion.
- [x] Verify submerged terrain exclusion.
- [x] Run CPU-only vegetation benchmark.
- [x] Verify Main.cpp C++ integration.

### Runtime verification

- [ ] Compile Wild Vegetation V1.
- [ ] Launch v0.0.3-dev.6C.
- [ ] Verify GLSL compilation.
- [ ] Verify fern appearance.
- [ ] Verify herb appearance.
- [ ] Verify seed grass appearance.
- [ ] Verify shrub appearance.
- [ ] Verify vegetation density.
- [ ] Verify vegetation scale relative to player.
- [ ] Verify wind behavior.
- [ ] Verify visibility transitions.
- [ ] Verify one meadow draw call.
- [ ] Verify F5 regeneration.
- [ ] Measure streaming and rendering performance.
- [ ] Obtain player visual acceptance.

### Upcoming environment improvements

- [ ] Higher-detail near-field shrubs.
- [ ] Improved fern frond curvature.
- [ ] Vegetation contact shadows.
- [ ] Vegetation bending around player.
- [ ] Cross-chunk shrub spacing.
- [ ] Grass suppression under shrubs.
- [ ] Grass suppression under boulders.
- [ ] Coastal plants.
- [ ] Riverbank vegetation.
- [ ] Reeds and wetland vegetation.
- [ ] Shared environmental chunk data.
- [ ] Grass streaming optimization.
- [ ] Procedural 3D forest ecosystem.

TODO
fi

echo "[OK] Things To-Do updated."
