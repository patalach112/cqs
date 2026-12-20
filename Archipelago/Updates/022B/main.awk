BEGIN {
    versions = 0
    declarations = 0
    updates = 0

    viewFound = 0
    projectionFound = 0
    skyFound = 0

    print "#include \"Engine/Renderer/Atmosphere/AtmosphereRenderer.hpp\""
}

{
    versions += gsub(/v0[.]0[.]3-dev[.]7A/, "v0.0.3-dev.7B")

    if ($0 ~ /Pelagos::NaturalColor[[:space:]]+naturalColor[[:space:]]*;/) {
        print
        print "        Pelagos::AtmosphereRenderer atmosphereRenderer;"
        declarations++

        print "[MARKER] Renderer declaration: line " NR > "/dev/stderr"
        next
    }

    if ($0 ~ /visibilityView[[:space:]]*=[[:space:]]*camera[.]view/) {
        viewFound++

        print "[MARKER] Camera view: line " NR > "/dev/stderr"
    }

    if ($0 ~ /visibilityProjection[[:space:]]*=[[:space:]]*camera[.]projection/) {
        projectionFound++

        print "[MARKER] Camera projection: line " NR > "/dev/stderr"
    }

    if ($0 ~ /worldShader[.]setInt[[:space:]]*[(][[:space:]]*"uOcean"[[:space:]]*,[[:space:]]*2[[:space:]]*[)]/) {
        skyFound++

        print "[MARKER] Sky rendering: line " NR > "/dev/stderr"

        if (viewFound != 1 || projectionFound != 1) {
            print "[ERROR] Camera matrices not ready before sky rendering." > "/dev/stderr"
            exit 1
        }

        print ""
        print "            // PELAGOS ATMOSPHERIC WORLD V1"
        print "            atmosphereRenderer.update("
        print "                visibilityView,"
        print "                visibilityProjection,"
        print "                camera.position"
        print "            );"
        print ""

        updates++

        print "[MARKER] Atmospheric update inserted." > "/dev/stderr"
    }

    print
}

END {
    print "" > "/dev/stderr"
    print "[INTEGRATION] Versions: " versions > "/dev/stderr"
    print "[INTEGRATION] Renderer declarations: " declarations > "/dev/stderr"
    print "[INTEGRATION] Camera views: " viewFound > "/dev/stderr"
    print "[INTEGRATION] Camera projections: " projectionFound > "/dev/stderr"
    print "[INTEGRATION] Sky passes: " skyFound > "/dev/stderr"
    print "[INTEGRATION] Atmosphere updates: " updates > "/dev/stderr"

    if (versions != 2 || declarations != 1 || updates != 1 || viewFound != 1 || projectionFound != 1 || skyFound != 1) {
        print "[ERROR] Atmosphere integration failed." > "/dev/stderr"
        exit 1
    }

    print "[SUCCESS] Atmospheric integration verified." > "/dev/stderr"
}
