#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

U=Updates/022C22
TODO=Docs/TODO.md
LOG=Updates/022C2/runtime.log

test -f "$U/installed.ok"

if test -f "$LOG" &&
   grep -Fq '[SHADOW RENDERER] Framebuffer: COMPLETE' "$LOG" &&
   grep -Fq 'Average depth GPU:' "$LOG" &&
   grep -Fq 'Mode: 2' "$LOG" &&
   grep -Fq 'Mode: 1' "$LOG"; then

    if ! grep -Fq 'UPDATE-022C2-RUNTIME-VERIFIED' "$TODO"; then

cat >> "$TODO" <<'MD'

<!-- UPDATE-022C2-RUNTIME-VERIFIED -->

## Update 022C.2 - Dynamic Shadow Renderer Runtime

- [x] Compile and launch dynamic shadow renderer.
- [x] Initialize depth framebuffer successfully.
- [x] Allocate three 1536x1536 D32F cascades.
- [x] Verify 27 MiB depth texture allocation.
- [x] Submit terrain shadow geometry.
- [x] Record normal shadow mode.
- [x] Record cascade debug mode.
- [x] Collect asynchronous depth GPU timings.
- [ ] Verify visual cascade transitions.
- [ ] Verify shadow acne and bias.
- [ ] Verify F5 regeneration.
- [ ] Measure full shadow receiver cost.

MD
    fi
fi

if ! grep -Fq 'UPDATE-022C22-GRASS-V4' "$TODO"; then

cat >> "$TODO" <<'MD'

<!-- UPDATE-022C22-GRASS-V4 -->

## Update 022C.2.2 - Natural Grass Realism V4

### Implementation

- [x] Remove regular 10x10 micro-blade grid.
- [x] Remove regular 5x4 medium-blade grid.
- [x] Implement deterministic disk distribution.
- [x] Implement natural grass tufts.
- [x] Implement local habitat variation.
- [x] Implement local density variation.
- [x] Implement height variation.
- [x] Improve grass lighting and color variation.
- [x] Preserve three geometry LOD levels.
- [x] Preserve maximum blade counts.
- [x] Preserve 48-byte instance format.
- [x] Preserve atmosphere and shadow fragment shader.

### Verification

- [ ] Compile Natural Grass V4.
- [ ] Launch Natural Grass V4.
- [ ] Confirm removal of visible grass rows.
- [ ] Verify grass distribution from first person.
- [ ] Verify grass placement on slopes.
- [ ] Verify LOD transitions.
- [ ] Verify grass streaming performance.
- [ ] Verify GPU performance.

### Remaining environment work

- [ ] Investigate directional shadow artifacts.
- [ ] Implement dynamic boulder shadows.
- [ ] Implement dynamic shrub shadows.
- [ ] Improve ground contact lighting.
- [ ] Implement grass and rock exclusion.
- [ ] Implement grass and shrub exclusion.
- [ ] Improve distant terrain material integration.

MD

fi

echo "[OK] Things To-Do updated."
