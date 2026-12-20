
/^uniform sampler2D uSandTexture;/ {
    next
}

/^uniform sampler2D uRockTexture;/ {
    next
}

/^vec3 renderOcean\(/ {
    print "uniform sampler2D uSandTexture;"
    print "uniform sampler2D uRockTexture;"

    while ((getline line < "Updates/008/ocean_shader.txt") > 0)
        print line

    close("Updates/008/ocean_shader.txt")

    skipping = 1
    starts++
    next
}

/^float sampleLandHeight\(/ && skipping {
    skipping = 0
    ends++
}

!skipping {
    print
}

END {
    if (starts != 1 || ends != 1 || skipping) {
        print "[ERROR] Ocean shader markers missing" > "/dev/stderr"
        exit 1
    }

    print "[OK] Ocean shader installed" > "/dev/stderr"
}
