/const float smallNoise =/ {
    while ((getline line < "Updates/007/geography.txt") > 0)
        print line

    close("Updates/007/geography.txt")

    skipping = 1
    starts++
    next
}

/^[[:space:]]*private:/ && skipping {
    skipping = 0
    ends++
}

!skipping {
    print
}

END {
    if (starts != 1 || ends != 1 || skipping) {
        print "[ERROR] Geography installation failed" > "/dev/stderr"
        exit 1
    }

    print "[OK] Geography generator installed" > "/dev/stderr"
}
