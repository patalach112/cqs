BEGIN {
    versions = 0
    declarations = 0
    renders = 0

    print "#include \"Engine/Renderer/Shadows/ShadowRenderer.hpp\""
}

{
    versions += gsub(/v0[.]0[.]3-dev[.]7B/, "v0.0.3-dev.7C.2")

    if ($0 ~ /Pelagos::AtmosphereRenderer[[:space:]]+atmosphereRenderer[[:space:]]*;/) {
        print
        print "        Pelagos::ShadowRenderer shadowRenderer;"
        declarations++

        print "[MARKER] Shadow renderer declaration: " NR > "/dev/stderr"
        next
    }

    if ($0 ~ /performance[.]skyFinished[[:space:]]*[(][[:space:]]*[)][[:space:]]*;/) {
        print

        print ""
        print "            // PELAGOS DYNAMIC SHADOW RENDERER V1"
        print "            shadowRenderer.render("
        print "                terrain,"
        print "                visibilityView,"
        print "                visibilityProjection,"
        print "                camera.position,"
        print "                wireframe"
        print "            );"
        print ""
        print "            worldShader.use();"
        print ""

        renders++

        print "[MARKER] Shadow pass insertion: " NR > "/dev/stderr"
        next
    }

    print
}

END {
    print "[INTEGRATION] Version markers: " versions > "/dev/stderr"
    print "[INTEGRATION] Shadow declarations: " declarations > "/dev/stderr"
    print "[INTEGRATION] Shadow passes: " renders > "/dev/stderr"

    if (versions != 2 || declarations != 1 || renders != 1) {
        print "[ERROR] Main.cpp shadow integration failed." > "/dev/stderr"
        exit 1
    }

    print "[SUCCESS] Shadow integration markers verified." > "/dev/stderr"
}
