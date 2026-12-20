function insertFile(file, line) {
    while ((getline line < file) > 0) {
        print line
    }
    close(file)
}

/^vec3 renderTerrain\(/ {
    insertFile("Updates/005/grass_shader.txt")
    terrain++
    inside = 1
}

inside && /vec3 grass = sampleGroundMaterial\(/ {
    insertFile("Updates/005/ground_call.txt")
    skipping = 1
    replaced++
    next
}

inside && /vec3 sand = sampleGroundMaterial\(/ {
    skipping = 0
    sand++
}

!skipping {
    print
}

END {
    if (terrain != 1 || replaced != 1 || sand != 1 || skipping) {
        print "ERROR: Shader integration failed" > "/dev/stderr"
        exit 1
    }

    print "[OK] Shader integration completed" > "/dev/stderr"
}
