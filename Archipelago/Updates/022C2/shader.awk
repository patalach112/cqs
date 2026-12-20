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
        sub(/void[[:space:]]+main/, "void pgBeforeDynamicShadows")
        mains++
    }

    print
}

END {
    if (mains != 1 || outputs != 1) {
        print "[ERROR] Shader integration markers failed." > "/dev/stderr"
        print "Main functions: " mains > "/dev/stderr"
        print "Color outputs: " outputs > "/dev/stderr"
        exit 1
    }

    while ((getline line < "Updates/022C2/ShadowReceiver.glsl") > 0)
        print line

    close("Updates/022C2/ShadowReceiver.glsl")

    print ""
    print "void main()"
    print "{"
    print "    pgBeforeDynamicShadows();"
    print ""
    print "    if (pgShadowSettings.x < 0.5)"
    print "        return;"
    print ""

    if (kind == "world") {
        print "    if (uOcean != 0)"
        print "        return;"
    }

    print ""
    print "    float pgDepth = 1.0 / max(gl_FragCoord.w, 0.000001);"
    print ""

    if (kind == "world") {
        print "    vec3 pgPosition = vWorldPosition;"
        print "    vec3 pgN = normalize(vNormal);"
        print "    vec3 pgL = normalize(vec3(0.394, 0.359, -0.846));"
        print "    float pgSlope = 1.0 - clamp(dot(pgN, pgL), 0.0, 1.0);"
        print "    float pgStrength = 0.88;"
    }
    else if (kind == "stone") {
        print "    vec3 pgPosition = vStonePosition;"
        print "    float pgSlope = 0.50;"
        print "    float pgStrength = 0.90;"
    }
    else {
        print "    vec3 pgPosition = pgCameraTime.xyz + pgAtmosphereRay() * pgDepth;"
        print "    float pgSlope = 0.50;"
        print "    float pgStrength = 0.92;"
    }

    print ""
    print "    " outputName ".rgb = pgReceiveDynamicShadow("
    print "        " outputName ".rgb,"
    print "        pgPosition,"
    print "        pgDepth,"
    print "        pgSlope,"
    print "        pgStrength"
    print "    );"
    print "}"
}
