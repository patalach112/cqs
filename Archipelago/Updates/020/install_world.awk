{
    line = $0

    if (line ~ /out[[:space:]]+vec4[[:space:]]+[A-Za-z_][A-Za-z_0-9]*[[:space:]]*;/)
    {
        outputName = line

        sub(/^.*out[[:space:]]+vec4[[:space:]]+/, "", outputName)
        sub(/[[:space:]]*;.*/, "", outputName)

        outputCount++
    }

    if (line ~ /void[[:space:]]+main[[:space:]]*[(][[:space:]]*(void)?[[:space:]]*[)]/)
    {
        while ((getline material < "Updates/020/grass_ground.glsl") > 0)
        {
            print material
        }

        close("Updates/020/grass_ground.glsl")

        sub(/void[[:space:]]+main[[:space:]]*[(]/, "void pgOriginalWorldMain(", line)

        mainCount++
    }

    print line
}
END {
    if (mainCount != 1 || outputCount != 1 || outputName == "")
    {
        print "[ERROR] World shader integration marker mismatch." > "/dev/stderr"
        exit 1
    }

    print ""
    print "// PELAGOS MULTILAYER GRASS INTEGRATION"
    print "void main()"
    print "{"
    print "    pgOriginalWorldMain();"
    print ""
    print "    if (uOcean == 0 && uGrassGroundEnabled != 0)"
    print "    {"
    print "        float pgDistance = length("
    print "            uCameraPosition - vWorldPosition"
    print "        );"
    print ""
    print "        " outputName ".rgb = pgGrassGround("
    print "            " outputName ".rgb,"
    print "            vWorldPosition,"
    print "            vNormal,"
    print "            pgDistance"
    print "        );"
    print "    }"
    print "}"

    print "[WORLD] Fragment output: " outputName > "/dev/stderr"
}
