{
    line = $0

    gsub(/v0[.]0[.]3-dev[.]3/, "v0.0.3-dev.4", line)

    gsub(/ARCHIPELAGO LIVING WORLD V1/, "ARCHIPELAGO GRASS OVERHAUL V2", line)

    if (line ~ /terrain[.]drawVisible[[:space:]]*[(]/)
    {
        print "            // PELAGOS GRASS GROUND MATERIAL V2"
        print "            worldShader.setInt("
        print "                \"uGrassGroundEnabled\","
        print "                grassRenderer.active() && !wireframe ? 1 : 0"
        print "            );"
        print ""

        terrainMarker++
    }

    print line
}
END {
    if (terrainMarker != 1)
    {
        print "[ERROR] Terrain drawing marker mismatch." > "/dev/stderr"
        exit 1
    }
}
