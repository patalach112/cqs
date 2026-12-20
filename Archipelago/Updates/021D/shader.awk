BEGIN {
    inserted = 0
}

/^[[:space:]]*if \(id < 12\)/ {
    while ((getline line < "Updates/021D/clover.glsl") > 0)
        print line

    close("Updates/021D/clover.glsl")
    inserted++
}

{
    print
}

END {
    if (inserted != 1) {
        print "[ERROR] Clover shader marker mismatch." > "/dev/stderr"
        exit 1
    }
}
