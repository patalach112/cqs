BEGIN {
    waiting = 0
    inserted = 0
}

{
    if ($0 ~ /RiverGenerator::generate[[:space:]]*\(/) {
        waiting = 1
    }

    print

    if (waiting && $0 ~ /;/) {
        print ""
        print "            // PLAYER WATER COLLISION V1"
        print "            collisionSurface.rebuildWater("
        print "                oceanMask,"
        print "                rivers,"
        print "                row,"
        print "                step"
        print "            );"
        print ""

        waiting = 0
        inserted++
    }
}

END {
    print "[CHECK] Water integration: " inserted > "/dev/stderr"

    if (inserted != 1 || waiting) {
        print "[ERROR] Hydrology integration failed." > "/dev/stderr"
        exit 1
    }
}
