#!/usr/bin/env bash
set -euo pipefail

U=Updates/021G3
TODO=Docs/TODO.md

test -f "$U/installed.ok"

grep -Fq '[DUNE GEOMETRY] ALL TESTS PASSED' \
    "$U/Tests/results.log"

if ! grep -Fq 'UPDATE-021G2-RUNTIME-CONFIRMED' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-021G2-RUNTIME-CONFIRMED -->

### 021G.2 — Living Riverbanks

- [x] Launch Living Riverbanks.
- [x] Confirm freshwater vegetation generation.
- [x] Confirm coastal vegetation rendering.
- [x] Confirm 121 cached shoreline chunks.
- [x] Confirm completed streaming queue.
- [x] Confirm three shoreline LOD batches.
- [x] Confirm shoreline buffer reuse.
- [ ] Review freshwater vegetation appearance.
- [ ] Verify placement on sloped terrain.
- [ ] Measure independent shoreline GPU time.

LIST
fi

if ! grep -Fq 'UPDATE-021G3-COASTAL-VEGETATION' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-021G3-COASTAL-VEGETATION -->

### 021G.3 — Coastal Vegetation Overhaul

- [x] Implement dedicated dune grass geometry.
- [x] Implement procedural blade placement.
- [x] Implement natural blade curvature.
- [x] Implement folded leaf geometry.
- [x] Implement analytic blade tangents.
- [x] Implement individual blade twisting.
- [x] Implement dry tips and straw coloration.
- [x] Implement individual wind deformation.
- [x] Preserve shoreline instance layout.
- [x] Implement three geometry LOD levels.
- [x] Test dune geometry indexing.
- [x] Implement automatic dune preview.
- [ ] Compile Coastal Vegetation Overhaul.
- [ ] Confirm runtime shader compilation.
- [ ] Review close-range dune grass appearance.
- [ ] Review medium-range dune grass appearance.
- [ ] Check dune vegetation LOD transitions.
- [ ] Measure coastal rendering performance.

### Upcoming vegetation updates

- [ ] 021G.4 — Fern and wild herb geometry overhaul.
- [ ] 021G.5 — Vegetation exclusions around rocks and shrubs.
- [ ] 021G.6 — Shrub geometry LOD and optimization.
- [ ] 022A — Procedural tree trunks and branches.
- [ ] 022B — Tree crowns and individual leaves.
- [ ] 022C — Climate-dependent tree species.
- [ ] 022D — Forests, groves and clearings.
- [ ] 022E — Tree collisions and distant rendering.
- [ ] 022F — Physical tree felling foundations.

LIST
fi

echo "[SUCCESS] Things To-Do updated."
