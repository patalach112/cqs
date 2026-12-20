function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    print "#include \"Game/World/Hydrology/CrossIslandChannel.hpp\""

    skipClimate = 0
    skipDimensions = 0
    skipProfile = 0
    profileEnd = 0
    mainLoop = 0
    routeDeclared = 0
}

{
    if (skipClimate)
    {
        if ($0 ~ /int target = 0;/)
        {
            skipClimate = 0
            print
        }

        next
    }

    if (skipDimensions)
    {
        if ($0 ~ /float previousLevel =/)
        {
            skipDimensions = 0
            print
        }

        next
    }

    if (skipProfile)
    {
        if ($0 ~ /point.depth \+= pool \* 1.2f;/)
        {
            profileEnd = 1
            next
        }

        if (profileEnd && $0 ~ /^[[:space:]]*}[[:space:]]*$/)
        {
            skipProfile = 0
            profileEnd = 0
        }

        next
    }

    if ($0 ~ /const float probability =/)
    {
        insertFile("Updates/010/climate.txt")
        climateInstalled++
        skipClimate = 1
        next
    }

    if ($0 ~ /const char\* forced =/)
    {
        print "            if (requestCrossing)"
        print "                target = std::max(target, 1);"
        print ""
    }

    if ($0 ~ /for \(int river = 0; river < target; \+\+river\)/)
        mainLoop = 1

    if (mainLoop && $0 ~ /int source = -1;/)
    {
        insertFile("Updates/010/cross_route.txt")
        crossingInstalled++
        routeDeclared = 1
    }

    if (routeDeclared && $0 ~ /std::vector<glm::vec2> route;/)
    {
        oldRouteRemoved++
        next
    }

    if (mainLoop && $0 ~ /if \(route.size\(\) < 8\)/)
    {
        print "                }"
        print ""
        routeClosed++
    }

    if ($0 ~ /bool terminal =/)
    {
        print
        print "                    !crossing &&"
        terminalInstalled++
        next
    }

    if ($0 ~ /terminalTest != nullptr &&/)
    {
        print "                    !crossing &&"
    }

    if (mainLoop && $0 ~ /^[[:space:]]*if \(!terminal\)/)
    {
        insertFile("Updates/010/meanders.txt")
        meandersInstalled++
    }

    if ($0 ~ /const float baseRadius =/)
    {
        insertFile("Updates/010/river_dimensions.txt")
        dimensionsInstalled++
        skipDimensions = 1
        next
    }

    if (dimensionsInstalled && $0 ~ /const float variation =/)
    {
        insertFile("Updates/010/channel_profile.txt")
        profileInstalled++
        skipProfile = 1
        next
    }

    if ($0 ~ /<< \(terminal$/)
    {
        print "                    << (crossing"
        print "                        ? \"CROSS-ISLAND TIDAL CHANNEL\""
        print "                        : terminal"
        typeInstalled++
        next
    }

    if ($0 ~ /float radius = 0.0f;/)
    {
        print
        print "            bool tidal = false;"
        next
    }

    if ($0 ~ /sample.radius = radius;/)
    {
        print
        print "                            sample.tidal = crossing;"
        tidalInstalled++
        next
    }

    if ($0 ~ /^[[:space:]]*sample.along,$/)
    {
        print "                    sample.tidal"
        print "                        ? -10000.0f - sample.along"
        print "                        : sample.along,"
        encoded++
        next
    }

    gsub(/RIVER GENERATOR V1/, "RIVER GENERATOR V2")

    print
}

END {
    if (climateInstalled != 1 || crossingInstalled != 1 || oldRouteRemoved != 1 || routeClosed != 1 || terminalInstalled != 1 || meandersInstalled != 1 || dimensionsInstalled != 1 || profileInstalled != 1 || typeInstalled != 1 || tidalInstalled != 1 || encoded != 1 || skipProfile || skipClimate || skipDimensions)
    {
        print "[ERROR] River patch marker failure." > "/dev/stderr"

        print "Climate: " climateInstalled > "/dev/stderr"
        print "Crossing: " crossingInstalled > "/dev/stderr"
        print "Profile: " profileInstalled > "/dev/stderr"
        print "Dimensions: " dimensionsInstalled > "/dev/stderr"
        print "Type: " typeInstalled > "/dev/stderr"
        print "Encoding: " encoded > "/dev/stderr"

        exit 1
    }
}
