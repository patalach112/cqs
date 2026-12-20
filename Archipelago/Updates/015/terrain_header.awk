function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    includes = 0
    methods = 0
    members = 0
}

{
    if ($0 ~ /#include "Game\/World\/Rendering\/TerrainChunks.hpp"/) {
        print
        print "#include \"Game/World/Rendering/ChunkVisibility.hpp\""
        includes++
        next
    }

    if ($0 ~ /^[[:space:]]*private:[[:space:]]*$/) {
        insertFile("Updates/015/terrain_public.txt")
        print
        methods++
        next
    }

    if ($0 ~ /TerrainChunkGrid chunkGrid;/) {
        print
        print "        ChunkVisibility visibility;"
        members++
        next
    }

    print
}

END {
    print "[CHECK] Header include: " includes > "/dev/stderr"
    print "[CHECK] Public methods: " methods > "/dev/stderr"
    print "[CHECK] Visibility member: " members > "/dev/stderr"

    if (includes != 1 || methods != 1 || members != 1) {
        print "[ERROR] Terrain header markers failed." > "/dev/stderr"
        exit 1
    }
}
