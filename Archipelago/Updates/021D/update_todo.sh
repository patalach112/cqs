#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021D/installed.ok

grep -Fq \
'[MEADOW] ALL TESTS PASSED' \
Updates/021D/Tests/results.log

sed -i \
-e 's/- \[ \] Verify M debug toggle\./- [x] Verify M debug toggle./' \
-e 's/- \[ \] Verify flowers coexist with Grass V3\./- [x] Verify flowers coexist with Grass V3./' \
-e 's/- \[ \] Add clover\./- [x] Add clover./' \
Docs/TODO.md

if ! grep -q 'UPDATE-021D-VEGETATION-STREAMING' Docs/TODO.md
then
cat >> Docs/TODO.md <<'TODO'

<!-- UPDATE-021D-VEGETATION-STREAMING -->

## Update 021C — Runtime verification

- [x] Launch Living Meadows V1.
- [x] Confirm meadow shader compilation.
- [x] Confirm rendering alongside grass and geology.
- [x] Confirm 49-chunk streaming.
- [x] Confirm meadow toggle M.
- [x] Collect preliminary meadow performance diagnostics.
- [x] Identify repeated streaming stalls around 14-15 ms.
- [ ] Verify flower appearance across different climates.
- [ ] Complete detailed visual acceptance.

## Update 021D — Vegetation Streaming V2

### Implementation

- [x] Separate meadow generation from OpenGL uploads.
- [x] Store generated chunk instances on CPU.
- [x] Replace per-chunk meadow GPU buffers.
- [x] Implement shared streaming instance buffer.
- [x] Implement single draw call for visible meadow plants.
- [x] Implement individual plant distance rejection.
- [x] Implement individual plant frustum rejection.
- [x] Implement geology lookup timing.
- [x] Implement plant generation timing.
- [x] Implement queue refresh timing.
- [x] Implement GPU upload CPU timing.
- [x] Implement render submission timing.
- [x] Implement procedural clover.
- [x] Implement clover climate distribution.
- [x] Prepare five-variant vegetation regression tests.
- [x] Run CPU-only synthetic generation benchmark.
- [x] Validate full Main.cpp C++ syntax.

### Runtime verification

- [ ] Compile Vegetation Streaming V2.
- [ ] Launch v0.0.3-dev.6B.
- [ ] Verify updated vertex shader compilation.
- [ ] Verify clover appearance.
- [ ] Verify single meadow draw call.
- [ ] Compare meadow streaming V1 and V2.
- [ ] Identify remaining streaming stalls.
- [ ] Compare VSync ON and OFF behavior.
- [ ] Compare F3 frame time and 1 percent lows.
- [ ] Verify F5 cache regeneration.
- [ ] Confirm no visible vegetation regression.

### Next environment work

- [ ] Investigate grass streaming stalls.
- [ ] Optimize grass draw call count.
- [ ] Add shared environmental spatial data.
- [ ] Add background CPU generation jobs.
- [ ] Add separate GPU vegetation timings.
- [ ] Add persistent mapped streaming buffers if justified.
- [ ] Add procedural weeds.
- [ ] Add ferns.
- [ ] Add low shrubs.
- [ ] Add riverbank vegetation.
- [ ] Add coastal vegetation.
- [ ] Add forest ecosystem generation.

TODO
fi

echo "[OK] Things To-Do updated."
