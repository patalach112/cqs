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
    fields = 0
    report = 0
}

{
    if ($0 ~ /^[[:space:]]*void prepare\(/) {
        insertFile("Updates/016/visibility_prepare.txt")
        skip = 1
        start++
        next
    }

    if (skip && $0 ~ /^[[:space:]]*void draw\(GLuint vao\) const/) {
        skip = 0
        end++
    }

    if (skip)
        next

    if ($0 ~ /std::cout << out.str\(\) << std::flush;/) {
        insertFile("Updates/016/visibility_report.txt")
        report++
    }

    if ($0 ~ /^[[:space:]]*bool active = false;/) {
        print
        print ""
        print "        bool adaptiveLOD = false;"
        print "        std::vector<std::uint8_t> lodHistory;"
        print ""
        print "        std::size_t fullDetailChunks = 0;"
        print "        std::size_t reducedDetailChunks = 0;"
        print ""
        print "        std::uint32_t culledIndices = 0;"
        print "        std::uint32_t lodSavedIndices = 0;"
        fields++
        next
    }

    print
}

END {
    print "[CHECK] Visibility start: " start > "/dev/stderr"
    print "[CHECK] Visibility end: " end > "/dev/stderr"
    print "[CHECK] LOD fields: " fields > "/dev/stderr"
    print "[CHECK] LOD report: " report > "/dev/stderr"

    if (start != 1 || end != 1 || fields != 1 || report != 1 || skip) {
        print "[ERROR] Visibility LOD integration failed." > "/dev/stderr"
        exit 1
    }
}
