function insertFile(file, line) {
    while ((getline line < file) > 0) {
        print line
    }
    close(file)
}

/^vec2 materialHash\(/ {
    insertFile("Updates/006/terrain_lod.txt")
    skipping = 1
    startCount++
    next
}

/^void main\(\)/ && skipping {
    skipping = 0
    endCount++
}

!skipping {
    print
}

END {
    if (startCount != 1 || endCount != 1 || skipping) {
        print "[ERROR] Shader markers not found" > "/dev/stderr"
        exit 1
    }

    print "[OK] New terrain renderer generated" > "/dev/stderr"
}
