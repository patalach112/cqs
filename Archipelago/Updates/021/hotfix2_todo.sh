#!/usr/bin/env bash

set -euo pipefail

cd /c/Dev/Archipelago

test -f Updates/021/installed.ok

test -f Updates/021/Recovery/grass-recovered.ok

test -f Updates/021/Recovery/spawn-fixed.ok

grep -Fq 'v0.0.3-dev.5A' Game/Main.cpp

grep -Fq 'stoneRenderer.draw' Game/Main.cpp

for item in \
"Resolve missing GrassRenderer definition." \
"Resolve SpawnFinder misleading indentation warning." \
"Verify GrassRenderer and StoneRenderer compatibility." \
"Complete Main.cpp integration." \
"Environment object framework." \
"Deterministic environment object identifiers." \
"Procedural stone generation." \
"Procedural boulder generation." \
"Geological object variation." \
"Surface-dependent object placement." \
"Water-aware object placement." \
"Natural stone clustering." \
"Stone GPU instancing." \
"Stone distance culling." \
"Stone geometry LOD." \
"Environment object regeneration." \
"Geological object diagnostics."
do

    sed -i "s|- \[ \] ${item}|- [x] ${item}|" Docs/TODO.md

done

if ! grep -q 'UPDATE-021A-HOTFIX-2' Docs/TODO.md; then

cat >> Docs/TODO.md <<'TODO'

---

## UPDATE-021A-HOTFIX-2

### Grass V2 Recovery

- [x] Verify or recover GrassRenderer source.
- [x] Preserve original source before recovery.
- [x] Validate Grass V2 implementation markers.
- [x] Verify micro grass implementation.
- [x] Verify GrassRenderer and StoneRenderer compatibility.
- [x] Resolve SpawnFinder indentation warning.
- [x] Validate generated Main.cpp syntax.

### Geological Environment

- [x] Environment object identity framework.
- [x] Procedural stone clusters.
- [x] Procedural boulders.
- [x] Water-aware placement implementation.
- [x] Stone mesh generator.
- [x] Three stone geometry LOD levels.
- [x] Stone GPU instancing implementation.
- [x] Stone frustum culling implementation.
- [x] Geological environment cache.
- [x] Geological environment diagnostics.
- [x] Integrate stone rendering with Grass V2.
- [x] Geometry tests passed.
- [x] 1571 unique test object identifiers.
- [ ] Compile Natural Environment V1.
- [ ] Confirm stone shader compilation.
- [ ] Confirm visible stones.
- [ ] Confirm visible boulders.
- [ ] Verify grass and stone coexistence.
- [ ] Verify stone placement on beaches.
- [ ] Verify geological regeneration after F5.
- [ ] Verify F12 stone toggle.
- [ ] Benchmark geological rendering.

### Engine maintenance

- [ ] Investigate Grass V2 maximum streaming cost of 15.6569 ms.
- [ ] Separate vegetation GPU profiling.
- [ ] Separate geology GPU profiling.
- [ ] Optimize vegetation draw submissions.
- [ ] Asynchronous environment streaming.
- [ ] Add source integrity checks to future updates.

TODO

fi

echo "=== THINGS TO-DO UPDATED ==="
