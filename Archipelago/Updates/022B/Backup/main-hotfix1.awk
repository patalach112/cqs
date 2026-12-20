BEGIN {
    versions = 0
    declarations = 0
    updates = 0

    viewReady = 0
    projectionReady = 0

    viewAssignments = 0
    projectionAssignments = 0

    readingView = 0
    readingProjection = 0

    print "#include \"Engine/Renderer/Atmosphere/AtmosphereRenderer.hpp\""
}

{
    versions += gsub(/v0[.]0[.]3-dev[.]7A/, "v0.0.3-dev.7B")

    if ($0 ~ /Pelagos::NaturalColor[[:space:]]+naturalColor[[:space:]]*;/) {
        print
        print "    Pelagos::AtmosphereRenderer atmosphereRenderer;"
        declarations++
        next
    }

    if ($0 ~ /^[[:space:]]*visibilityView[[:space:]]*=/) {
        readingView = 1
        viewAssignments++

        print "[MARKER] Camera view assignment at line " NR > "/dev/stderr"
    }

    if ($0 ~ /^[[:space:]]*visibilityProjection[[:space:]]*=/) {
        readingProjection = 1
        projectionAssignments++

        print "[MARKER] Projection assignment at line " NR > "/dev/stderr"
    }

    print

    if (readingView && $0 ~ /;/) {
        readingView = 0
        viewReady = 1

        print "[MARKER] Camera view ready at line " NR > "/dev/stderr"
    }

    if (readingProjection && $0 ~ /;/) {
        readingProjection = 0
        projectionReady = 1

        print "[MARKER] Projection ready at line " NR > "/dev/stderr"
    }

    if (viewReady && projectionReady && updates == 0) {
        print ""
        print "        // PELAGOS ATMOSPHERIC WORLD V1"
        print "        atmosphereRenderer.update("
        print "            visibilityView,"
        print "            visibilityProjection,"
        print "            camera.position"
        print "        );"
        print ""

        print "[MARKER] Atmospheric update inserted after line " NR > "/dev/stderr"

        updates++
    }
}

END {
    print "[INTEGRATION] Versions: " versions > "/dev/stderr"
    print "[INTEGRATION] Atmosphere declarations: " declarations > "/dev/stderr"
    print "[INTEGRATION] View assignments: " viewAssignments > "/dev/stderr"
    print "[INTEGRATION] Projection assignments: " projectionAssignments > "/dev/stderr"
    print "[INTEGRATION] Atmosphere updates: " updates > "/dev/stderr"

    if (versions < 1 || declarations != 1 || updates != 1 || viewAssignments != 1 || projectionAssignments != 1) {
        print "[ERROR] Atmosphere integration markers failed." > "/dev/stderr"
        exit 1
    }
}
