{
    if ($0 ~ /const float density =/)
    {
        print "                    // PELAGOS GRASS DISTRIBUTION V2"
        print "                    const float wetCoverage ="
        print "                        smooth(0.35f, 0.85f, localMoisture);"
        print ""
        print "                    const float naturalCoverage ="
        print "                        (0.08f + localMoisture * 0.98f) *"
        print "                        (0.50f + patch * 0.96f);"
        print ""
        print "                    const float denseCoverage ="
        print "                        0.90f + patch * 0.18f;"
        print ""
        print "                    const float coverage ="
        print "                        naturalCoverage +"
        print "                        (denseCoverage - naturalCoverage) *"
        print "                        wetCoverage;"
        print ""
        print "                    const float density ="
        print "                        coverage *"
        print "                        beachFactor *"
        print "                        slopeFactor *"
        print "                        temperatureFactor;"

        replacing = 1
        changed++
        next
    }

    if (replacing)
    {
        if ($0 ~ /temperatureFactor[[:space:]]*;/)
        {
            replacing = 0
        }

        next
    }

    gsub(/0[.]98f[)][)]/, "0.995f))")

    print
}
END {
    if (changed != 1 || replacing)
    {
        print "[ERROR] Grass density marker failed." > "/dev/stderr"
        exit 1
    }
}
