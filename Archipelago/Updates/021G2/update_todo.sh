#!/usr/bin/env bash
set -euo pipefail

U="Updates/021G2"
T="Docs/TODO.md"

test -f "$U/installed.ok"

grep -Fq '[SHORELINE ECOLOGY] ALL TESTS PASSED' \
    Updates/021G1/Tests/results.log

grep -Fq '[SHORELINE GEOMETRY] ALL TESTS PASSED' \
    "$U/Tests/results.log"

sed -i '/### 021G.1 /,/### 021G.2 / {
    /Implement /s/- \[ \]/- [x]/
    /Differentiate /s/- \[ \]/- [x]/
    /Validate /s/- \[ \]/- [x]/
}' "$T"

if ! grep -Fq 'UPDATE-021G2-LIVING-RIVERBANKS' "$T"; then
cat >> "$T" <<'TODO'

<!-- UPDATE-021G2-LIVING-RIVERBANKS -->

## Update 021G.2 — Living Riverbanks

- [x] Validate shoreline ecological generator.
- [x] Validate 720 synthetic chunk benchmark.
- [x] Implement procedural reed geometry.
- [x] Implement curved leaf geometry.
- [x] Implement cattail seed heads.
- [x] Implement wet grass geometry.
- [x] Implement dune grass geometry.
- [x] Implement plant wind animation.
- [x] Implement three geometry LOD levels.
- [x] Implement shoreline streaming.
- [x] Implement shared GPU instance buffer.
- [x] Implement frustum and distance culling.
- [x] Implement shoreline diagnostics.
- [x] Implement optional developer shoreline preview.
- [x] Validate synthetic geometry addressing.
- [ ] Compile Living Riverbanks.
- [ ] Validate shoreline shader compilation on GTX 970.
- [ ] Validate freshwater vegetation rendering.
- [ ] Validate coastal vegetation rendering.
- [ ] Validate vegetation height and ground attachment.
- [ ] Verify N visibility toggle.
- [ ] Verify F5 shoreline cache reset.
- [ ] Measure shoreline streaming performance.
- [ ] Visually approve reeds and cattails.
- [ ] Visually approve wet grass and dune grass.
- [ ] Separate shoreline GPU profiler stage.
- [ ] Exclude shoreline vegetation from boulders.
- [ ] Improve distant shoreline LOD transitions.

TODO
fi

echo "[TODO] Living Riverbanks registered."
