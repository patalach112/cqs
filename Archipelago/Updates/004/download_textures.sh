#!/usr/bin/env bash

set -u

DIR="Assets/Textures/Terrain"
BASE="https://dl.polyhaven.org/file/ph-assets/Textures/jpg/2k"

mkdir -p "$DIR"

download_texture() {
    local asset="$1"
    local output="$2"
    local url="$BASE/$asset/${asset}_diff_2k.jpg"

    echo
    echo "Downloading: $asset"

    if curl -fL --retry 3 \
        "$url" \
        -o "$DIR/$output.tmp"
    then
        if [ "$(od -An -tx1 -N2 "$DIR/$output.tmp" | tr -d ' \n')" = "ffd8" ]
        then
            mv "$DIR/$output.tmp" "$DIR/$output"
            echo "[OK] $output"
        else
            rm -f "$DIR/$output.tmp"
            echo "[ERROR] Invalid JPEG: $asset"
        fi
    else
        rm -f "$DIR/$output.tmp"
        echo "[ERROR] Download failed: $asset"
    fi
}

download_texture "aerial_grass_rock" "Grass.jpg"
download_texture "sand_01" "Sand.jpg"
download_texture "rocky_terrain_02" "Rock.jpg"
download_texture "brown_mud_leaves_01" "Soil.jpg"

echo
echo "Downloaded textures:"
ls -lh "$DIR"
