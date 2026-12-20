function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    print "#include \"Game/World/Water/OceanConnectivity.hpp\""
    skipProbability = 0
}

{
    if (skipProbability)
    {
        if ($0 ~ /const float crossRoll =/)
        {
            skipProbability = 0
            print
        }

        next
    }

    if ($0 ~ /const float lowlandFactor =/)
    {
        insertFile("Updates/011/cross_probability.txt")
        skipProbability = 1
        probability++
        next
    }

    if ($0 ~ /const std::vector<std::uint8_t>& oceanMask,/)
    {
        sub(/const std::vector/, "std::vector")
        mutableMask++
    }

    if ($0 ~ /int target = 0;/)
    {
        insertFile("Updates/011/channel_diagnostics.txt")
        diagnostics++
    }

    if ($0 ~ /std::vector<WaterSample> water\(terrain.size\(\)\);/)
    {
        print
        print ""
        print "            bool hasMarineChannel = false;"
        marineFlag++
        next
    }

    if ($0 ~ /crossing = !route.empty\(\);/)
    {
        print
        print ""
        print "                    if (crossing)"
        print "                        hasMarineChannel = true;"
        marineDetected++
        next
    }

    if ($0 ~ /const float visibleMargin =/)
    {
        print ""
        print "                // Tidal water is rendered by the ocean."
        print "                if (sample.tidal)"
        print "                    continue;"
        print ""

        skipMarineMesh++
    }

    if ($0 ~ /auto appendTriangle =/)
    {
        insertFile("Updates/011/marine_connectivity.txt")
        connectivity++
    }

    gsub(/RIVER GENERATOR V2/, "RIVER GENERATOR V3")

    print
}

END {
    if (probability != 1 || mutableMask != 1 || diagnostics != 1 || marineFlag != 1 || marineDetected != 1 || skipMarineMesh != 1 || connectivity != 1 || skipProbability)
    {
        print "[ERROR] Hydrology patch failed." > "/dev/stderr"
        print "Probability: " probability > "/dev/stderr"
        print "Mutable mask: " mutableMask > "/dev/stderr"
        print "Diagnostics: " diagnostics > "/dev/stderr"
        print "Marine flag: " marineFlag > "/dev/stderr"
        print "Marine route: " marineDetected > "/dev/stderr"
        print "Mesh removal: " skipMarineMesh > "/dev/stderr"
        print "Connectivity: " connectivity > "/dev/stderr"
        exit 1
    }
}
