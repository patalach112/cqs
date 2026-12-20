{
    line = $0

    gsub(/v0[.]0[.]3-dev[.]4/, "v0.0.3-dev.5A", line)

    gsub(/ARCHIPELAGO GRASS OVERHAUL V2/, "ARCHIPELAGO NATURAL ENVIRONMENT V1", line)

    if (line ~ /#include.*GrassRenderer[.]hpp/)
    {
        print line

        print "#include \"Game/World/Environment/Geology/StoneRenderer.hpp\""

        includes++
        next
    }

    if (line ~ /Archipelago::GrassRenderer[[:space:]]+grassRenderer[[:space:]]*;/)
    {
        print line
        print ""
        print "        Archipelago::StoneRenderer stoneRenderer;"

        renderers++
        next
    }

    if (line ~ /performance[.]beginFrame[[:space:]]*[(]/)
    {
        print "            stoneRenderer.update("
        print "                terrain.surface(),"
        print "                seed,"
        print "                camera.position"
        print "            );"
        print ""

        updates++
    }

    if (line ~ /terrain[.]drawVisible[[:space:]]*[(][[:space:]]*[)][[:space:]]*;/)
    {
        print line
        print ""
        print "            // PELAGOS GEOLOGICAL ENVIRONMENT V1"
        print "            if (!wireframe)"
        print "            {"
        print "                stoneRenderer.draw("
        print "                    visibilityView,"
        print "                    visibilityProjection,"
        print "                    camera.position,"
        print "                    cameraFrustum"
        print "                );"
        print ""
        print "                worldShader.use();"
        print "            }"
        print ""

        draws++
        next
    }

    print line
}
END {
    if (includes != 1 || renderers != 1 || updates != 1 || draws != 1)
    {
        print "[ERROR] Geological environment integration failed." > "/dev/stderr"
        print "Includes: " includes > "/dev/stderr"
        print "Renderers: " renderers > "/dev/stderr"
        print "Updates: " updates > "/dev/stderr"
        print "Draws: " draws > "/dev/stderr"

        exit 1
    }
}
