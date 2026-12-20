function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    start = 0
    end = 0
    skip = 0
}

{
    if ($0 ~ /^[[:space:]]*void prepareVisibility\(/) {
        insertFile("Updates/016/terrain_methods.txt")
        skip = 1
        start++
        next
    }

    if (skip && $0 ~ /^[[:space:]]*void drawVisible\(\) const/) {
        skip = 0
        end++
    }

    if (!skip)
        print
}

END {
    print "[CHECK] Terrain method start: " start > "/dev/stderr"
    print "[CHECK] Terrain method end: " end > "/dev/stderr"

    if (start != 1 || end != 1 || skip) {
        print "[ERROR] Terrain visibility methods failed." > "/dev/stderr"
        exit 1
    }
}
