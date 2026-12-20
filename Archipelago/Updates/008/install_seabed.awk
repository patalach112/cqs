/if \(inland < -42\.0f\)/ {
    while ((getline line < "Updates/008/seabed.txt") > 0)
        print line

    close("Updates/008/seabed.txt")

    skipping = 1
    seabed++
    next
}

/const float continental =/ && skipping == 1 {
    skipping = 0
    continental++
}

/const float underwater =/ {
    skipping = 2
    oldWater++
    next
}

/const float beach =/ && skipping == 2 {
    skipping = 0
    beach++
}

!skipping {
    print
}

END {
    if (seabed != 1 || continental != 1 || oldWater != 1 || beach != 1 || skipping) {
        print "[ERROR] Seabed markers missing" > "/dev/stderr"
        exit 1
    }

    print "[OK] Procedural seabed installed" > "/dev/stderr"
}
