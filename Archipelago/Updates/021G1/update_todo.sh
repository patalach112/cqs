#!/usr/bin/env bash

set -euo pipefail

T="Docs/TODO.md"
L="Updates/021F/runtime.log"

test -s "$L"

grep -Fq '[GRASS STREAMING V3]' "$L"
grep -Fq '[GRASS V3 DIAGNOSTICS]' "$L"
grep -Fq 'Instance accounting: PASSED' "$L"
grep -Fq 'Buffer reuse: 100 %' "$L"
grep -Fq 'Streaming spikes above 4 ms: 0' "$L"
grep -Fq 'Geology:' "$L"
grep -Fq 'Grass:' "$L"
grep -Fq 'Meadow:' "$L"

sed -i \
's/- \[ \] Verify streaming performance\./- [x] Verify streaming performance./' \
"$T"

if ! grep -Fq 'UPDATE-021F-RUNTIME-CONFIRMED' "$T"; then
cat >> "$T" <<'TODO'

<!-- UPDATE-021F-RUNTIME-CONFIRMED -->

## Update 021F — Runtime Validation

- [x] Launch Grass Renderer V3.
- [x] Validate instance accounting.
- [x] Confirm three grass draw calls.
- [x] Confirm unchanged selection buffer reuse.
- [x] Confirm zero uploads in stationary sample.
- [x] Confirm 313 grass chunks cached.
- [x] Confirm initial streaming without spikes above 4 ms.
- [x] Confirm separate GPU rendering stage timings.
- [x] Confirm GTX 970 compatibility.
- [ ] Benchmark focused gameplay without FPS cap.
- [ ] Measure moving camera instance transfer cost.
- [ ] Add window focus information to profiling.
- [ ] Optimize terrain rendering materials.

<!-- UPDATE-021G-SHORELINES -->

## Update 021G — Living Shorelines

### 021G.1 — Shoreline Ecology
- [ ] Implement shoreline habitat classification.
- [ ] Differentiate freshwater and marine habitats.
- [ ] Implement local water elevation sampling.
- [ ] Implement shoreline proximity approximation.
- [ ] Implement environmental suitability.
- [ ] Implement deterministic shoreline patch distribution.
- [ ] Validate synthetic freshwater river.
- [ ] Validate synthetic coastal terrain.
- [ ] Validate dry inland terrain.
- [ ] Validate deterministic generation.
- [ ] Compile Shoreline Ecology.

### 021G.2 — Freshwater Vegetation
- [ ] Procedural reed stalk geometry.
- [ ] Curved reed leaves.
- [ ] Cattail seed heads.
- [ ] Shoreline wind animation.
- [ ] Natural reed clusters.
- [ ] Vegetation LOD and culling.

### 021G.3 — Coastal Vegetation
- [ ] Dune grass.
- [ ] Salt tolerant coastal plants.
- [ ] Dry and humid shoreline variations.

### 021G.4 — Wild Vegetation Improvements
- [ ] Improve fern fronds.
- [ ] Improve wild herbs.
- [ ] Improve seed grass geometry.

### 021G.5 — Vegetation Exclusion
- [ ] Reduce grass growing through boulders.
- [ ] Reduce overlapping vegetation.
- [ ] Reduce grass beneath dense shrubs.

### 021G.6 — Vegetation Optimization
- [ ] Shrub geometry LOD.
- [ ] Shoreline vegetation performance benchmark.

TODO
fi

echo "[TODO] Update 021F validated."
echo "[TODO] Update 021G registered."
