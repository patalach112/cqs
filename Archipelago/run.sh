#!/usr/bin/env bash
set -e

cd "$(dirname "$0")"

if [ ! -f build/bin/Archipelago.exe ]; then
    echo "Game not compiled. Run bash build.sh first."
    exit 1
fi

cd build/bin

./Archipelago.exe
