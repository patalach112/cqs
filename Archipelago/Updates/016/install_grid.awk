function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    includes = 0
    member = 0
    build = 0
    waiting = 0
}

{
    if ($0 ~ /^#pragma once/) {
        print
        print ""
        print "#include \"Game/World/Rendering/TerrainLOD.hpp\""
        includes++
        next
    }

    if ($0 ~ /float boundingRadius = 0.0f;/) {
        print
        print ""
        print "        TerrainLODData lod1;"
        member++
        next
    }

    if ($0 ~ /^[[:space:]]*totalIndices[[:space:]]*=[[:space:]]*$/) {
        waiting = 1
    }

    gsub(/Geometry LOD: NOT ACTIVE/, "Geometry LOD: TERRAIN SUPPORT AVAILABLE")

    print

    if (waiting && $0 ~ /static_cast<std::uint32_t>\(indices.size\(\)\);/) {
        insertFile("Updates/016/build_lod.txt")
        waiting = 0
        build++
    }
}

END {
    print "[CHECK] LOD include: " includes > "/dev/stderr"
    print "[CHECK] LOD metadata: " member > "/dev/stderr"
    print "[CHECK] LOD generation: " build > "/dev/stderr"

    if (includes != 1 || member != 1 || build != 1 || waiting) {
        print "[ERROR] Terrain chunk LOD markers failed." > "/dev/stderr"
        exit 1
    }
}
