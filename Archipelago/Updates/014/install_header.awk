BEGIN {
    includes = 0
    members = 0
}

{
    if ($0 ~ /^#pragma once/) {
        print
        print ""
        print "#include \"Game/World/Rendering/TerrainChunks.hpp\""
        includes++
        next
    }

    if ($0 ~ /^[[:space:]]*private:[[:space:]]*$/) {
        print
        print ""
        print "        TerrainChunkGrid chunkGrid;"
        print ""
        members++
        next
    }

    print
}

END {
    print "[CHECK] Header includes: " includes > "/dev/stderr"
    print "[CHECK] Chunk grid members: " members > "/dev/stderr"

    if (includes != 1 || members != 1) {
        print "[ERROR] Terrain.hpp structure mismatch." > "/dev/stderr"
        exit 1
    }

    print "[OK] Terrain header prepared." > "/dev/stderr"
}
