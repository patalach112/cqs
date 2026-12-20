BEGIN {
    version = 0
    controller = 0
    walking = 0
    running = 0
}

{
    version += gsub(/v0\.0\.3-dev\.1/, "v0.0.3-dev.2")

    if ($0 ~ /ARCHIPELAGO PLAYER CONTROLLER/) {
        gsub(/ARCHIPELAGO PLAYER CONTROLLER/, "ARCHIPELAGO MOVEMENT V2")
        controller++
    }

    if ($0 ~ /Walking speed: 1\.80 m\/s/) {
        gsub(/Walking speed: 1\.80 m\/s/, "Walking speed: 3.40 m/s")
        walking++
    }

    if ($0 ~ /Running speed: 5\.70 m\/s/) {
        gsub(/Running speed: 5\.70 m\/s/, "Running speed: 7.20 m/s")
        print
        print "            << \"Swimming speed: 2.25 m/s\\n\""
        print "            << \"Fast swimming: 3.65 m/s\\n\""
        print "            << \"Water movement: ENABLED\\n\""
        print "            << \"Diving: ENABLED\\n\""
        print "            << \"Movement interpolation: ENABLED\\n\""
        running++
        next
    }

    if (controller > 0 && controller < 2 && $0 ~ /Version: 1\.0/) {
        gsub(/Version: 1\.0/, "Version: 2.0")
        controller++
    }

    print
}

END {
    print "[CHECK] Version: " version > "/dev/stderr"
    print "[CHECK] Controller: " controller > "/dev/stderr"
    print "[CHECK] Walking speed: " walking > "/dev/stderr"
    print "[CHECK] Running speed: " running > "/dev/stderr"

    if (version < 1 || controller < 1 || walking != 1 || running != 1) {
        print "[ERROR] Movement main integration failed." > "/dev/stderr"
        exit 1
    }
}
