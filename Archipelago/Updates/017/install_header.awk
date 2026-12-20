BEGIN {
    includes = 0
    methods = 0
    members = 0
}

{
    if ($0 ~ /^#pragma once/) {
        print
        print ""
        print "#include \"Game/World/Physics/TerrainSurface.hpp\""
        includes++
        next
    }

    if ($0 ~ /^[[:space:]]*private:[[:space:]]*$/) {
        print ""
        print "        const TerrainSurface& surface() const"
        print "        {"
        print "            return collisionSurface;"
        print "        }"
        print ""
        print
        methods++
        next
    }

    if ($0 ~ /TerrainChunkGrid chunkGrid;/) {
        print
        print ""
        print "        TerrainSurface collisionSurface;"
        members++
        next
    }

    print
}

END {
    print "[CHECK] Surface include: " includes > "/dev/stderr"
    print "[CHECK] Surface getter: " methods > "/dev/stderr"
    print "[CHECK] Surface member: " members > "/dev/stderr"

    if (includes != 1 || methods != 1 || members != 1) {
        print "[ERROR] Terrain surface header integration failed." > "/dev/stderr"
        exit 1
    }
}
