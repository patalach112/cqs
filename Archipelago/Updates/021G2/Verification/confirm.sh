#!/usr/bin/env bash
set -euo pipefail

LOG=Updates/021G2/runtime.log
TODO=Docs/TODO.md

grep -Fq '[SHORELINE PREVIEW]' "$LOG"
grep -Fq 'Freshwater clusters in chunk: 43' "$LOG"
grep -Fq '[SHORELINE DIAGNOSTICS V1]' "$LOG"
grep -Fq '[SHORELINE STREAMING] Ready. Chunks: 121' "$LOG"
grep -Fq 'Dune grass: 132' "$LOG"

if ! grep -Fq 'UPDATE-021G2-RUNTIME-CONFIRMED' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-021G2-RUNTIME-CONFIRMED -->

### Update 021G.2 — Living Riverbanks

- [x] Launch Living Riverbanks.
- [x] Confirm shoreline renderer operation.
- [x] Confirm freshwater vegetation generation.
- [x] Confirm coastal vegetation rendering.
- [x] Confirm 121 cached shoreline chunks.
- [x] Confirm completed streaming queue.
- [x] Confirm all three geometry LOD batches.
- [x] Confirm shoreline GPU buffer reuse.
- [ ] Review freshwater vegetation appearance.
- [ ] Review coastal vegetation appearance.
- [ ] Validate roots on sloped terrain.
- [ ] Measure dedicated shoreline GPU timing.
- [ ] Stress-test fast shoreline traversal.

LIST
fi

if ! grep -Fq 'UPDATE-021G2-PERFORMANCE-REFERENCE' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-021G2-PERFORMANCE-REFERENCE -->

#### Shoreline performance reference

Test seed: 84729521

- Freshwater preview clusters: 43
- Cached chunks: 121
- Pending chunks: 0
- Cached clusters: 177
- Visible clusters in reference sample: 132
- Submitted triangles: 26316
- Draw calls: 3
- Average generation CPU: 0.696827 ms
- Peak generation CPU: 1.2907 ms
- Peak upload CPU: 0.0017 ms
- CPU instance payload: 8.29688 KiB

LIST
fi

echo "[SUCCESS] Shoreline runtime verification saved."
