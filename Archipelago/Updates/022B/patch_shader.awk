BEGIN {
    mains = 0
    outputs = 0
    outputName = ""
}

{
    if ($0 ~ /^[[:space:]]*(layout[[:space:]]*[(][^)]*[)][[:space:]]*)?out[[:space:]]+vec4[[:space:]]+[A-Za-z_][A-Za-z0-9_]*[[:space:]]*;/) {
        temp = $0

        sub(/^.*out[[:space:]]+vec4[[:space:]]+/, "", temp)
        sub(/[[:space:]]*;.*/, "", temp)

        outputName = temp
        outputs++
    }

    if ($0 ~ /^[[:space:]]*void[[:space:]]+main[[:space:]]*[(]/) {
        sub(/void[[:space:]]+main/, "void pgBeforeAtmosphereMain")
        mains++
    }

    print
}

END {
    if (mains != 1 || outputs != 1) {
        print "[ERROR] Shader interface mismatch." > "/dev/stderr"
        print "Main functions: " mains > "/dev/stderr"
        print "Color outputs: " outputs > "/dev/stderr"
        exit 1
    }

    while ((getline line < "Updates/022B/Atmosphere.glsl") > 0)
        print line

    close("Updates/022B/Atmosphere.glsl")

    print ""
    print "void main()"
    print "{"

    if (world == 1) {
        print "    if (pgAtmosphereSettings.x > 0.5 && uOcean == 2)"
        print "    {"
        print "        vec3 direction = normalize(pgAtmosphereRay());"
        print "        " outputName " = vec4(pgCloudSky(direction), 1.0);"
        print "        return;"
        print "    }"
    }

    print "    pgBeforeAtmosphereMain();"
    print ""

    if (world == 1) {
        print "    if (uOcean != 2)"
        print "    {"
        print "        float strength = uOcean == 0 ? 1.0 : 0.46;"
        print "        " outputName ".rgb = pgApplyAtmosphere(" outputName ".rgb, strength);"
        print "    }"
    } else {
        print "    " outputName ".rgb = pgApplyAtmosphere(" outputName ".rgb, 1.0);"
    }

    print "}"
}
