#!/usr/bin/env bash
set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021B3/installed.ok

grep -Fq \
'[BOULDER PHYSICS] ALL TESTS PASSED' \
Updates/021B3/Tests/results.log

sed -i \
-e 's/- \[ \] Implement local obstacle collision queries\./- [x] Implement local obstacle collision queries./' \
-e 's/- \[ \] Implement oriented boulder collision shapes\./- [x] Implement oriented boulder collision shapes./' \
-e 's/- \[ \] Account for individual rock proportions\./- [x] Account for individual rock proportions./' \
-e 's/- \[ \] Integrate collision into fixed physics timestep\./- [x] Integrate collision into fixed physics timestep./' \
-e 's/- \[ \] Implement obstacle sliding\./- [x] Implement obstacle sliding./' \
-e 's/- \[ \] Ignore small decorative stones\./- [x] Ignore small decorative stones./' \
-e 's/- \[ \] Prevent spawning inside boulders\./- [x] Prevent spawning inside boulders./' \
-e 's/- \[ \] Keep collision independent of render visibility\./- [x] Keep collision independent of render visibility./' \
-e 's/- \[ \] Keep collision independent of rendering LOD\./- [x] Keep collision independent of rendering LOD./' \
-e 's/- \[ \] Reset collision cache on world regeneration\./- [x] Reset collision cache on world regeneration./' \
Docs/TODO.md

if ! grep -q 'UPDATE-021B3-BOULDER-PHYSICS' Docs/TODO.md
then
cat >> Docs/TODO.md <<'TODO'

<!-- UPDATE-021B3-BOULDER-PHYSICS -->

## Update 021B.3 — Boulder Physics V1

### Implementation

- [x] Add BoulderShape.hpp.
- [x] Add BoulderCollision.hpp.
- [x] Implement oriented elliptical collision approximations.
- [x] Account for individual rock rotation and scale.
- [x] Integrate collision into Movement V2.
- [x] Implement 120 Hz collision resolution.
- [x] Implement horizontal obstacle sliding.
- [x] Implement boulder landing surfaces.
- [x] Implement shoreline collision queries.
- [x] Implement local 3x3 collision chunk cache.
- [x] Exclude decorative stones from physical collision.
- [x] Make physical collision independent of StoneRenderer.
- [x] Add spawn candidate collision checks.
- [x] Add cache invalidation for seed and terrain revision.

### Automated tests

- [x] Elliptical shape test.
- [x] Direct impact test.
- [x] Sliding velocity test.
- [x] Center recovery test.
- [x] Rotation test.
- [x] Straight sprint collision test.
- [x] Negative chunk coordinates test.
- [x] Compare cached boulders with generator.
- [x] Spawn rejection test.
- [x] Landing support query test.
- [x] Terrain regeneration cleanup test.
- [x] Full Main.cpp syntax validation.

### Runtime verification

- [ ] Compile Boulder Physics V1 game build.
- [ ] Launch v0.0.3-dev.5B.3.
- [ ] Verify walking into boulders.
- [ ] Verify sprint collision in game.
- [ ] Verify diagonal sliding.
- [ ] Verify jumping onto low boulders.
- [ ] Verify walking off boulders.
- [ ] Verify decorative stones remain passable.
- [ ] Verify F8 developer free-flight behavior.
- [ ] Verify F9 safe respawn.
- [ ] Verify F5 world regeneration.
- [ ] Verify F12 collision independence.
- [ ] Verify shoreline swimming collision.
- [ ] Verify Movement V2 regression.
- [ ] Measure collision streaming performance.

### Future physics improvements

- [ ] Rounded boulder top collision surfaces.
- [ ] Better matching of deformed boulder silhouettes.
- [ ] Automatic stepping over medium stones.
- [ ] Continuous collision detection for high velocities.
- [ ] General environment collider registry.
- [ ] Tree trunk collisions.
- [ ] Fallen tree collisions.
- [ ] Movable and destructible environment objects.

TODO
fi

echo "[OK] Boulder Physics V1 Things To-Do updated."
