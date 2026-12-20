#!/usr/bin/env bash
set -euo pipefail

U=Updates/022C2
TODO=Docs/TODO.md

test -f "$U/installed.ok"

grep -Fq '[CSM TEST] ALL TESTS PASSED' \
    Updates/022C1/Tests/results.log

if test -f Updates/022C1/update_todo.sh &&
   test -f Updates/022C1/tests.ok; then

    bash Updates/022C1/update_todo.sh

fi

sed -i \
's/- \[ \] Allocate depth texture arrays\./- [x] Allocate depth texture arrays./' \
"$TODO"

sed -i \
's/- \[ \] Create depth-only framebuffer\./- [x] Create depth-only framebuffer./' \
"$TODO"

sed -i \
's/- \[ \] Implement shadow rendering passes\./- [x] Implement shadow rendering passes./' \
"$TODO"

sed -i \
's/- \[ \] Implement shadow uniform buffer\./- [x] Implement shadow uniform buffer./' \
"$TODO"

sed -i \
's/- \[ \] Connect shadow quality presets\./- [x] Connect shadow quality presets./' \
"$TODO"

sed -i \
's/- \[ \] Implement shadow renderer diagnostics\./- [x] Implement shadow renderer diagnostics./' \
"$TODO"

sed -i \
's/- \[ \] Implement runtime shadow toggle\./- [x] Implement runtime shadow toggle./' \
"$TODO"

sed -i \
's/- \[ \] Add dedicated GPU timing\./- [x] Add dedicated GPU timing./' \
"$TODO"

if ! grep -Fq 'UPDATE-022C2-DYNAMIC-RENDERER' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-022C2-DYNAMIC-RENDERER -->

## 022C.2 — Dynamic Shadow Renderer

### Confirmed mathematical tests

- [x] Validate 4000 camera configurations.
- [x] Validate 13000 shadow cascades.
- [x] Validate 104000 frustum corners.
- [x] Confirm camera rotation radius stability.
- [x] Confirm maximum measured snapping displacement below 0.80 texels.

### Implementation

- [x] Implement D32F texture array allocation.
- [x] Implement depth-only framebuffer setup.
- [x] Implement terrain depth shader.
- [x] Implement per-cascade caster visibility.
- [x] Implement shadow uniform buffer.
- [x] Implement terrain shadow casting.
- [x] Implement terrain shadow receiving.
- [x] Implement stone shadow receiving.
- [x] Implement grass shadow receiving.
- [x] Implement meadow shadow receiving.
- [x] Implement shoreline shadow receiving.
- [x] Implement initial PCF filtering.
- [x] Implement cascade transition blending.
- [x] Implement initial depth bias.
- [x] Implement cascade visualization.
- [x] Implement asynchronous depth GPU timer.

### Runtime verification

- [ ] Compile Dynamic Shadow Renderer.
- [ ] Confirm runtime GLSL compilation.
- [ ] Confirm depth framebuffer completeness.
- [ ] Confirm first terrain depth pass.
- [ ] Confirm shadow diagnostics.
- [ ] Confirm cascade visualization.
- [ ] Confirm shadow toggle.
- [ ] Validate terrain shadows visually.
- [ ] Validate vegetation shadow receiving.
- [ ] Inspect shadow acne.
- [ ] Inspect detached shadows.
- [ ] Validate shadow stability while moving.
- [ ] Test F5 terrain regeneration.
- [ ] Measure shadow depth GPU time.
- [ ] Measure total shadow receiver cost.
- [ ] Check interaction with legacy terrain shading.

### Remaining shadow work

- [ ] Implement geometry-based boulder shadow casting.
- [ ] Replace redundant artificial stone shadows.
- [ ] Implement shrub shadow casting.
- [ ] Implement shadow-specific vegetation LOD.
- [ ] Implement cascade update scheduling.
- [ ] Implement per-cascade GPU measurements.
- [ ] Integrate directional shadows into PBR lighting.

LIST
fi

echo "[SUCCESS] Things To-Do updated."
