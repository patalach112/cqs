{
    sub(/\r$/, "")

    versions += gsub(/v0[.]0[.]3-dev[.]6C[.]1/, "v0.0.3-dev.6D")
}

 /performance[.]terrainFinished[[:space:]]*\(/ {
    print "            performance.meadowFinished();"
    oldTerrain++
    next
}

 /terrain[.]drawVisible[[:space:]]*\(/ {
    waiting = "terrain"
}

 /stoneRenderer[.]draw[[:space:]]*\(/ {
    waiting = "geology"
}

 /grassRenderer[.]draw[[:space:]]*\(/ {
    waiting = "grass"
}

{
    print

    if (waiting != "" && $0 ~ /\)[[:space:]]*;/) {
        if (waiting == "terrain") {
            print "            performance.terrainFinished();"
            terrain++
        }

        if (waiting == "geology") {
            print "                performance.geologyFinished();"
            geology++
        }

        if (waiting == "grass") {
            print "                performance.grassFinished();"
            grass++
        }

        waiting = ""
    }
}

END {
    if (versions < 1 || terrain != 1 || geology != 1 || grass != 1 || oldTerrain != 1 || waiting != "") {
        print "[ERROR] Main integration marker mismatch." > "/dev/stderr"
        print "versions=" versions " terrain=" terrain " geology=" geology " grass=" grass " oldTerrain=" oldTerrain > "/dev/stderr"
        exit 1
    }
}
