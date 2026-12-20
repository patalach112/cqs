function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    version = 0
    state = 0
    start = 0
    end = 0
    skip = 0
    ocean = 0
}

{
    version += gsub(/v0\.0\.2-dev\.8C/, "v0.0.2-dev.8D")

    if ($0 ~ /bool previousCullingKey = false;/) {
        print
        print ""
        print "        bool geometryLOD = true;"
        print "        bool previousLODKey = false;"
        print ""
        print "        std::cout"
        print "            << \"[GEOMETRY LOD] Adaptive terrain LOD enabled.\\n\""
        print "            << \"[GEOMETRY LOD] F7: Toggle geometry LOD.\\n\";"
        state++
        next
    }

    if ($0 ~ /^[[:space:]]*terrain\.prepareVisibility\(/) {
        insertFile("Updates/016/main_lod.txt")
        skip = 1
        start++
        next
    }

    if (skip && $0 ~ /^[[:space:]]*ocean\.prepareVisibility\(/) {
        ocean++
    }

    if (skip && $0 ~ /^[[:space:]]*performance\.skyFinished\(\);/) {
        skip = 0
        end++
    }

    if (!skip)
        print
}

END {
    print "[CHECK] Version: " version > "/dev/stderr"
    print "[CHECK] LOD state: " state > "/dev/stderr"
    print "[CHECK] Terrain prepare: " start > "/dev/stderr"
    print "[CHECK] Ocean prepare: " ocean > "/dev/stderr"
    print "[CHECK] Visibility block end: " end > "/dev/stderr"

    if (version < 1 || state != 1 || start != 1 || ocean != 1 || end != 1 || skip) {
        print "[ERROR] Main LOD integration failed." > "/dev/stderr"
        exit 1
    }
}
