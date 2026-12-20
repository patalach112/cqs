function insertFile(path, line) {
    while ((getline line < path) > 0)
        print line
    close(path)
}

BEGIN {
    outputs = 0
    init = 0
    shrub = 0
    finish = 0
    replacing = 0
}

replacing {
    if ($0 ~ /^[[:space:]]*vColor = color;/) {
        print "        }"
        print ""
        print
        replacing = 0
        finish++
    }
    next
}

/^[[:space:]]*out float vDistance;/ {
    print
    print "out vec3 vLeafUV;"
    outputs++
    next
}

/^[[:space:]]*vec3 root = aRootHeight.xyz;/ {
    print "    vLeafUV = vec3(0.0);"
    print ""
    init++
}

/LOW PROCEDURAL SHRUBS/ {
    insertFile("Updates/021E1/shrub.glsl")
    replacing = 1
    shrub++
    next
}

{
    print
}

END {
    if (outputs != 1 || init != 1 || shrub != 1 || finish != 1 || replacing != 0) {
        print "[ERROR] Shrub shader replacement failed." > "/dev/stderr"
        print "outputs=" outputs " init=" init " shrub=" shrub " finish=" finish > "/dev/stderr"
        exit 1
    }
}
