BEGIN {
    includeCount = 0
    rendererCount = 0
    updateCount = 0
    drawCount = 0
    versionCount = 0
    drawingGrass = 0
}

/#include.*StoneRenderer\.hpp/ {
    print
    print "#include \"Game/World/Vegetation/Meadow/MeadowRenderer.hpp\""
    includeCount++
    next
}

/Archipelago::StoneRenderer[[:space:]]+stoneRenderer;/ {
    print
    print "        Archipelago::MeadowRenderer meadowRenderer;"
    rendererCount++
    next
}

/^[[:space:]]*performance\.beginFrame\(\);/ {
    print "            meadowRenderer.update("
    print "                terrain.surface(),"
    print "                seed,"
    print "                climate.temperature,"
    print "                climate.humidity,"
    print "                camera.position"
    print "            );"
    print ""
    updateCount++
}

/grassRenderer\.draw\(/ {
    drawingGrass = 1
}

drawingGrass && /worldShader\.use\(\);/ {
    print ""
    print "                // PELAGOS LIVING MEADOWS V1"
    print "                glDisable(GL_CULL_FACE);"
    print ""
    print "                meadowRenderer.draw("
    print "                    visibilityView,"
    print "                    visibilityProjection,"
    print "                    camera.position,"
    print "                    cameraFrustum"
    print "                );"
    print ""
    drawingGrass = 0
    drawCount++
}

{
    versionCount += gsub(/v0\.0\.3-dev\.5B\.3/, "v0.0.3-dev.6")
    print
}

END {
    if (includeCount != 1 || rendererCount != 1 || updateCount != 1 || drawCount != 1 || versionCount != 2) {
        print "[ERROR] Meadow integration marker mismatch." > "/dev/stderr"
        print "include=" includeCount " renderer=" rendererCount " update=" updateCount " draw=" drawCount " versions=" versionCount > "/dev/stderr"
        exit 1
    }
}
