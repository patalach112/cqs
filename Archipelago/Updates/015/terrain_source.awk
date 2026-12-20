function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    replacing = 0
    starts = 0
    ends = 0
}

{
    if ($0 ~ /PELAGOS TERRAIN CHUNK SYSTEM V1/) {
        replacing = 1
        starts++
        insertFile("Updates/015/chunk_build.txt")
        next
    }

    if (replacing && $0 ~ /glBufferData[[:space:]]*\(/) {
        replacing = 0
        ends++
    }

    if (!replacing)
        print
}

END {
    print "[CHECK] Chunk block start: " starts > "/dev/stderr"
    print "[CHECK] Chunk block end: " ends > "/dev/stderr"

    if (starts != 1 || ends != 1 || replacing) {
        print "[ERROR] Terrain source markers failed." > "/dev/stderr"
        exit 1
    }
}
