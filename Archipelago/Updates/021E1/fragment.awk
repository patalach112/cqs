BEGIN {
    inputCount = 0
    materialCount = 0
}

/^[[:space:]]*in float vDistance;/ {
    print
    print "in vec3 vLeafUV;"
    inputCount++
    next
}

/^[[:space:]]*float distanceBlend =/ {
    while ((getline line < "Updates/021E1/leaf_material.glsl") > 0)
        print line
    close("Updates/021E1/leaf_material.glsl")
    materialCount++
}

{
    print
}

END {
    if (inputCount != 1 || materialCount != 1) {
        print "[ERROR] Leaf material integration failed." > "/dev/stderr"
        exit 1
    }
}
