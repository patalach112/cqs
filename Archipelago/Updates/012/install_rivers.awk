function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    skipBed = 0
}

{
    if (skipBed)
    {
        if ($0 ~ /;/)
            skipBed = 0

        next
    }

    if ($0 ~ /bool hasMarineChannel = false;/)
    {
        print
        print "            std::vector<glm::vec2> marineCenterline;"
        centerline++
        next
    }

    if ($0 ~ /const float phase =/)
    {
        insertFile("Updates/012/navigation_profiles.txt")
        profiles++
    }

    if ($0 ~ /const float entrance =/)
    {
        insertFile("Updates/012/channel_depth_control.txt")
        depthControl++
    }

    if ($0 ~ /const float bedShape =/)
    {
        insertFile("Updates/012/channel_bed.txt")

        if ($0 !~ /;/)
            skipBed = 1

        bed++
        next
    }

    if ($0 ~ /for \(int k = 1; k <= 6; \+\+k\)/)
    {
        sub(/k <= 6/, "k <= 24")
        extension++
    }

    if ($0 ~ /extension.push_back\(candidate\);/)
    {
        print
        insertFile("Updates/012/ocean_approach.txt")
        approach++
        next
    }

    if ($0 ~ /std::vector<Point> points\(route.size\(\)\);/)
    {
        print "                if (crossing)"
        print "                    marineCenterline = route;"
        print ""

        saveRoute++
    }

    if ($0 ~ /auto appendTriangle =/)
    {
        insertFile("Updates/012/navigation_analysis.txt")
        analysis++
    }

    gsub(/RIVER GENERATOR V3/, "RIVER GENERATOR V4")

    print
}

END {
    if (centerline != 1 || profiles != 1 || depthControl != 1 || bed != 1 || extension != 1 || approach != 1 || saveRoute != 1 || analysis != 1 || skipBed)
    {
        print "[ERROR] Navigation patch markers failed." > "/dev/stderr"
        print "Centerline: " centerline > "/dev/stderr"
        print "Profiles: " profiles > "/dev/stderr"
        print "Depth control: " depthControl > "/dev/stderr"
        print "Bed: " bed > "/dev/stderr"
        print "Extension: " extension > "/dev/stderr"
        print "Approach: " approach > "/dev/stderr"
        print "Route: " saveRoute > "/dev/stderr"
        print "Analysis: " analysis > "/dev/stderr"
        exit 1
    }
}
