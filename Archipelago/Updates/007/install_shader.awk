function insertFile(file, line) {
    while ((getline line < file) > 0)
        print line

    close(file)
}

/^vec3 distantGround\(/ {
    insertFile("Updates/007/distant_ground.txt")
    skipping = 1
    distant++
    next
}

/^vec3 renderTerrain\(/ && skipping {
    skipping = 0
    renderer++
}

!skipping {
    if (/float nearWeight =/)
        nearSection = 1

    if (nearSection) {
        if (/45\.0,/) {
            sub(/45\.0,/, "80.0,")
            nearStart++
        }

        if (/110\.0,/) {
            sub(/110\.0,/, "220.0,")
            nearEnd++
            nearSection = 0
        }
    }

    if (/vec3 rock = mix\(/)
        rockSection = 1

    if (rockSection && /if \(d < 650\.0\)/) {
        insertFile("Updates/007/rock_detail.txt")
        rockSection = 0
        rocks++
    }

    print
}

END {
    if (distant != 1 || renderer != 1 || rocks != 1 || nearStart != 1 || nearEnd != 1 || skipping) {
        print "[ERROR] Terrain shader markers missing" > "/dev/stderr"
        exit 1
    }

    print "[OK] Long-distance materials installed" > "/dev/stderr"
}
