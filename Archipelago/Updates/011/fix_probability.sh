#!/usr/bin/env bash

set -euo pipefail

SOURCE="Updates/011/RiverGenerator-bed.hpp"
TARGET="Updates/011/RiverGenerator-final.hpp"

COUNT=$(grep -Ec 'const float probability[[:space:]]*=' \
"$SOURCE" || true)

if [ "$COUNT" -eq 0 ]; then

    awk '
    {
        if ($0 ~ /const float coastalSuitability =/)
        {
            while ((getline line < "Updates/011/freshwater_probability.txt") > 0)
                print line

            close("Updates/011/freshwater_probability.txt")

            installed++
        }

        print
    }

    END {
        if (installed != 1)
        {
            print "[ERROR] Probability insertion failed." > "/dev/stderr"
            exit 1
        }
    }
    ' "$SOURCE" > "$TARGET.tmp"

    mv "$TARGET.tmp" "$TARGET"

    echo "[OK] Freshwater probability restored."

elif [ "$COUNT" -eq 1 ]; then

    cp "$SOURCE" "$TARGET"

    echo "[OK] Freshwater probability already exists."

else

    echo "[ERROR] Duplicate probability declarations."
    exit 1

fi
