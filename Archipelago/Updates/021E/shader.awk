BEGIN {
    inserted = 0
}

/PELAGOS PROCEDURAL CLOVER V1/ {
    while ((getline line < "Updates/021E/wild_geometry.glsl") > 0)
        print line

    close("Updates/021E/wild_geometry.glsl")
    inserted++
}

{
    print
}

END {
    if (inserted != 1) {
        print "[ERROR] Wild vegetation shader integration failed." > "/dev/stderr"
        exit 1
    }
}
