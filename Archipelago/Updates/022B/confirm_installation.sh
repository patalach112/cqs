#!/usr/bin/env bash
set -euo pipefail

U=Updates/022B
TODO=Docs/TODO.md

test -f "$U/installed.ok"

grep -Fq '[ATMOSPHERE TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

grep -Fq 'v0.0.3-dev.7B' Game/Main.cpp

grep -Fq 'atmosphereRenderer.update(' Game/Main.cpp

test "$(grep -Fc 'atmosphereRenderer.update(' Game/Main.cpp)" = 1

cmp "$U/Main-new.cpp" Game/Main.cpp

if test -f "$U/update_todo.sh"; then
    bash "$U/update_todo.sh"
fi

if ! grep -Fq 'UPDATE-022B2-INTEGRATION' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-022B2-INTEGRATION -->

### Update 022B.2 — Atmospheric Renderer Integration

- [x] Confirm existing camera matrix assignment format.
- [x] Locate sky rendering pass.
- [x] Validate camera view integration.
- [x] Validate camera projection integration.
- [x] Insert atmospheric update before sky rendering.
- [x] Validate C++ syntax.
- [x] Generate atmospheric noise texture data.
- [x] Validate deterministic noise generation.
- [x] Validate seamless periodic noise.
- [x] Integrate World atmospheric shader.
- [x] Integrate Stone atmospheric shader.
- [x] Integrate Grass atmospheric shader.
- [x] Integrate Meadow atmospheric shader.
- [x] Integrate Shoreline atmospheric shader.
- [x] Install Atmospheric Renderer.
- [ ] Compile Atmospheric World Overhaul.
- [ ] Confirm runtime shader compilation.
- [ ] Confirm atmospheric renderer initialization.
- [ ] Confirm atmosphere toggle.
- [ ] Review sky and sun appearance.
- [ ] Review atmospheric perspective.
- [ ] Review cloud shadow coverage.
- [ ] Review cloud movement.
- [ ] Measure atmospheric rendering performance.

LIST
fi

echo "[SUCCESS] Things To-Do updated."
