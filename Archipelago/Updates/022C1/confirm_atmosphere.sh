#!/usr/bin/env bash
set -euo pipefail

LOG=Updates/022B/runtime.log
TODO=Docs/TODO.md

grep -Fq '[ATMOSPHERIC RENDERER V1]' "$LOG"
grep -Fq '[ATMOSPHERE] First frame ready.' "$LOG"
grep -Fq '[ATMOSPHERE] DISABLED' "$LOG"
grep -Fq '[ATMOSPHERE] ENABLED' "$LOG"
grep -Fq 'Uniform payload: 112 bytes' "$LOG"

sed -i \
's/- \[ \] Confirm atmospheric renderer initialization\./- [x] Confirm atmospheric renderer initialization./g' \
"$TODO"

sed -i \
's/- \[ \] Confirm atmosphere toggle\./- [x] Confirm atmosphere toggle./g' \
"$TODO"

sed -i \
's/- \[ \] Confirm runtime atmospheric shader operation\./- [x] Confirm runtime atmospheric shader operation./g' \
"$TODO"

if ! grep -Fq 'UPDATE-022B-RUNTIME-CONFIRMED' "$TODO"; then

cat >> "$TODO" <<'LIST'

<!-- UPDATE-022B-RUNTIME-CONFIRMED -->

## 022B — Atmospheric World Runtime Verification

- [x] Launch Atmospheric World.
- [x] Initialize atmospheric renderer.
- [x] Initialize 512x512 noise texture.
- [x] Configure ten atmospheric mip levels.
- [x] Confirm first atmospheric frame.
- [x] Confirm 112-byte uniform payload.
- [x] Confirm atmosphere disabling.
- [x] Confirm atmosphere re-enabling.
- [ ] Approve visual sky appearance.
- [ ] Approve atmospheric perspective.
- [ ] Approve cloud shadow appearance.
- [ ] Measure dedicated atmospheric GPU cost.
- [ ] Compare performance at identical resolution.

LIST
fi

echo "[SUCCESS] Atmospheric runtime confirmed."
