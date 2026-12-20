#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021B/installed.ok

grep -Fq 'v0.0.3-dev.5B.1' Game/Main.cpp

sed -i \
's/- \[ \] Confirm stone shader compilation\./- [x] Confirm stone shader compilation./' \
Docs/TODO.md

sed -i \
's/- \[ \] Confirm visible stones\./- [x] Confirm visible stones./' \
Docs/TODO.md

sed -i \
's/- \[ \] Confirm visible boulders\./- [x] Confirm visible boulders./' \
Docs/TODO.md

sed -i \
's/- \[ \] Verify grass and stone coexistence\./- [x] Verify grass and stone coexistence./' \
Docs/TODO.md

if ! grep -q 'UPDATE-021B-GRASS-REALISM' Docs/TODO.md; then

cat >> Docs/TODO.md <<'TODO'

---

## UPDATE-021B-GRASS-REALISM

### Previous milestone - Geological Environment

- [x] Geological Environment compilation.
- [x] Stone shaders working at runtime.
- [x] Visible stones confirmed by screenshot.
- [x] Visible boulders confirmed by screenshot.
- [x] Grass and stone rendering coexistence.

### 021B.1 - Grass Realism V3

- [x] Reduce micro grass height.
- [x] Reduce medium grass height.
- [x] Adjust individual blade proportions.
- [x] Improve distance-dependent blade width.
- [x] Reduce excessive wind bending.
- [x] Spatially correlated grass color variation.
- [x] Reduce grass lighting contrast.
- [x] Improve grass root lighting.
- [x] Reduce distant blade contrast.
- [x] Configurable MSAA implementation.
- [x] MSAA runtime diagnostics.
- [ ] Compile Grass Realism V3.
- [ ] Confirm updated shaders at runtime.
- [ ] Verify actual MSAA sample count.
- [ ] Evaluate grass aliasing.
- [ ] Evaluate grass appearance during movement.
- [ ] Benchmark MSAA OFF versus 2x versus 4x.

### 021B.2 - Boulder Collision System

- [ ] Implement independent geological collision queries.
- [ ] Implement large stone collision.
- [ ] Implement boulder collision.
- [ ] Match collision bounds to stone proportions.
- [ ] Match collision orientation to stone rotation.
- [ ] Player sliding along obstacles.
- [ ] Prevent sprint penetration.
- [ ] Support landing on low boulders.
- [ ] Keep free-flight mode collision-free.
- [ ] Reset geological collisions after F5.
- [ ] Keep collision independent of render LOD.
- [ ] Avoid spawning inside boulders.
- [ ] Collision regression tests.

### Further realism

- [ ] Curved grass blade geometry.
- [ ] Temporal anti-aliasing.
- [ ] Grass bending under player movement.
- [ ] Grass exclusion underneath large rocks.
- [ ] Rock contact shadows.
- [ ] Dynamic vegetation shadows.
- [ ] More realistic ground materials.
- [ ] Small plants and shrubs.
- [ ] Procedural forests.

TODO

fi

echo "=== THINGS TO-DO UPDATED ==="
