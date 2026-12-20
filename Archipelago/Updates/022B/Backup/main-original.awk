BEGIN {
    versions = 0
    declarations = 0
    updates = 0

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

    if ($0 ~ /worldShader[.]setMat4[[:space:]]*[(][[:space:]]*"uProjection"/) {
        print ""
        print "        // PELAGOS ATMOSPHERIC WORLD V1"
        print "        atmosphereRenderer.update("
        print "            visibilityView,"
        print "            visibilityProjection,"
        print "            camera.position"
        print "        );"
        print ""
        updates++
    }

    print
}

END {
    print "[INTEGRATION] Versions: " versions > "/dev/stderr"
    print "[INTEGRATION] Atmosphere declarations: " declarations > "/dev/stderr"
    print "[INTEGRATION] Atmosphere updates: " updates > "/dev/stderr"

    if (versions < 1 || declarations != 1 || updates != 1) {
        print "[ERROR] Atmosphere integration markers failed." > "/dev/stderr"
        exit 1
    }
}
