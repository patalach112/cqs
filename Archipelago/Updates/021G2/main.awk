function insertFile(path, line) {
    while ((getline line < path) > 0) {
        print line
    }

    close(path)
}

BEGIN {
    print "#include \"Game/World/Vegetation/Shoreline/ShorelineRenderer.hpp\""
    print "#include <cstdlib>"
    print "#include <algorithm>"
    print "#include <cmath>"
}

{
    sub(/\r$/, "")

    versions += gsub(/v0[.]0[.]3-dev[.]6E[.]1/, "v0.0.3-dev.6E.2")
    versions += gsub(/v0[.]0[.]3-dev[.]6D/, "v0.0.3-dev.6E.2")
}

/Archipelago::MeadowRenderer[[:space:]]+meadowRenderer[[:space:]]*;/ {
    print
    print "        Archipelago::ShorelineRenderer shorelineRenderer;"
    declaration++
    next
}

/player[.]update[[:space:]]*\(/ {
    insertFile("Updates/021G2/preview.txt")
    preview++
}

/performance[.]beginFrame[[:space:]]*\(/ {
    print ""
    print "            shorelineRenderer.update("
    print "                terrain.surface(),"
    print "                seed,"
    print "                climate.temperature,"
    print "                climate.humidity,"
    print "                camera.position);"
    print ""
    updates++
}

/performance[.]meadowFinished[[:space:]]*\(/ {
    print ""
    print "            // PELAGOS SHORELINE VEGETATION V1"
    print "            if (!wireframe)"
    print "            {"
    print "                glDisable(GL_CULL_FACE);"
    print ""
    print "                shorelineRenderer.draw("
    print "                    visibilityView,"
    print "                    visibilityProjection,"
    print "                    camera.position,"
    print "                    cameraFrustum);"
    print ""
    print "                worldShader.use();"
    print "                glEnable(GL_CULL_FACE);"
    print "            }"
    print ""
    draws++
}

{
    print
}

END {
    if (versions < 1 || declaration != 1 || updates != 1 || draws != 1 || preview != 1) {
        print "[ERROR] Shoreline integration marker mismatch." > "/dev/stderr"
        print "versions=" versions " declaration=" declaration " updates=" updates " draws=" draws " preview=" preview > "/dev/stderr"
        exit 1
    }
}
