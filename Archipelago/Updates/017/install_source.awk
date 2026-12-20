BEGIN {
    markers = 0
}

{
    if ($0 ~ /PELAGOS TERRAIN AND OCEAN CHUNKS V2/) {
        print ""
        print "        // PLAYER TERRAIN COLLISION SURFACE V1"
        print "        if (!ocean)"
        print "        {"
        print "            collisionSurface.rebuild("
        print "                vertices,"
        print "                resolution,"
        print "                size"
        print "            );"
        print "        }"
        print ""
        markers++
    }

    print
}

END {
    print "[CHECK] Surface generation: " markers > "/dev/stderr"

    if (markers != 1) {
        print "[ERROR] Terrain surface source integration failed." > "/dev/stderr"
        exit 1
    }
}
