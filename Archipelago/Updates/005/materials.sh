#!/usr/bin/env bash

set -u

DIR="Assets/Textures/Terrain/Grass"
BASE="https://dl.polyhaven.org/file/ph-assets/Textures/jpg/2k"

mkdir -p "$DIR"

download_group() {
    local output="$1"
    shift

    for asset in "$@"; do

        echo
        echo "[PELAGOS] Trying $asset"

        url="$BASE/$asset/${asset}_diff_2k.jpg"

        if curl -fsSL \
            --retry 1 \
            --connect-timeout 15 \
            --max-time 90 \
            "$url" \
            -o "$DIR/$output.tmp"
        then
            local magic
            magic=$(od -An -tx1 -N2 \
                "$DIR/$output.tmp" | tr -d ' \n')

            if [ "$magic" = "ffd8" ]; then

                mv "$DIR/$output.tmp" \
                   "$DIR/$output"

                echo "[OK] $output <- $asset"

                echo "$output: https://polyhaven.com/a/$asset" \
                    >> "$DIR/SOURCES.txt"

                return 0
            fi
        fi

        rm -f "$DIR/$output.tmp"

    done

    echo "[WARNING] No material found for $output"

    return 1
}

echo "Poly Haven - CC0" > "$DIR/SOURCES.txt"

download_group "Meadow.jpg" \
    grass_bermuda_01 \
    grass_field_01 \
    grass_01 \
    grass_path_2

download_group "Wild.jpg" \
    grass_bermuda_02 \
    grass_field_02 \
    grass_path_3 \
    forest_floor_01

download_group "Dry.jpg" \
    dry_grass \
    dry_grass_01 \
    grass_dry_01 \
    aerial_grass_rock

echo
echo "========== MATERIALS =========="

ls -lh "$DIR"

echo
cat "$DIR/SOURCES.txt"
