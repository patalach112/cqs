BEGIN {
    versions = 0
    declarations = 0
    updates = 0
    draws = 0

    print "#include \"Engine/Renderer/PostProcessing/NaturalColor.hpp\""
}

{
    versions += gsub(/v0[.]0[.]3-dev[.]6E[.]3/, "v0.0.3-dev.7A")

    if ($0 ~ /Archipelago::ShorelineRenderer[[:space:]]+shorelineRenderer[[:space:]]*;/) {
        print
        print "    Pelagos::NaturalColor naturalColor;"
        declarations++
        next
    }

    if ($0 ~ /performance[.]beginFrame[[:space:]]*[(]/) {
        print "        naturalColor.update();"
        print ""
        updates++
    }

    if ($0 ~ /performance[.]beforeSwap[[:space:]]*[(]/) {
        print ""
        print "        // PELAGOS NATURAL COLOR PIPELINE V1"
        print "        if (!wireframe)"
        print "        {"
        print "            naturalColor.draw();"
        print "        }"
        print ""
        draws++
    }

    print
}

END {
    if (versions < 1 || declarations != 1 || updates != 1 || draws != 1) {
        print "[ERROR] Main integration markers failed." > "/dev/stderr"
        print "Versions: " versions > "/dev/stderr"
        print "Declarations: " declarations > "/dev/stderr"
        print "Updates: " updates > "/dev/stderr"
        print "Draws: " draws > "/dev/stderr"
        exit 1
    }
}
