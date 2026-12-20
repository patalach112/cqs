#!/usr/bin/env bash
set -euo pipefail

U=Updates/022A
TODO=Docs/TODO.md

test -f "$U/installed.ok"

grep -Fq '[COLOR TEST] ALL TESTS PASSED' \
    "$U/Tests/results.log"

if test -f "$U/update_todo.sh"; then

    sed -i \
    's/- \[x\] Confirm coastal geometry source integration\./- [ ] Confirm coastal geometry source integration./' \
    "$U/update_todo.sh"

    bash "$U/update_todo.sh"
fi

sed -i \
's/- \[x\] Confirm coastal geometry source integration\./- [ ] Confirm coastal geometry source integration./' \
"$TODO"

if ! grep -Fq 'UPDATE-022A1-COMPATIBILITY' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-022A1-COMPATIBILITY -->

### 022A.1 — Source compatibility

- [x] Confirm actual source version.
- [x] Support Living Riverbanks 6E.2.
- [x] Remove unnecessary dependency on Coastal Vegetation V2.
- [x] Integrate Natural Color Pipeline.
- [x] Validate color mathematics.
- [x] Validate C++ integration.
- [ ] Compile Natural Color Pipeline.
- [ ] Confirm runtime framebuffer operation.
- [ ] Confirm original image comparison.
- [ ] Confirm visual quality.
- [ ] Measure additional rendering cost.

### Deferred coastal vegetation work — 022F

- [ ] Verify installed dune grass geometry.
- [ ] Complete dedicated coastal grass geometry if missing.
- [ ] Repair automatic coastal vegetation preview.
- [ ] Validate close-range dune appearance.
- [ ] Validate freshwater vegetation appearance.

LIST
fi

echo "[SUCCESS] Things To-Do updated."
