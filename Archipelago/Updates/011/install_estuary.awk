{
    if ($0 ~ /struct WaterSample/)
        waterStruct = 1

    if (waterStruct && $0 ~ /float metric = 100000.0f;/)
    {
        print
        print "            float estuary = 0.0f;"

        field++
        waterStruct = 0
        next
    }

    if ($0 ~ /sample.tidal = crossing;/)
    {
        print

        print ""
        print "                            sample.estuary ="
        print "                                (!terminal && !crossing)"
        print "                                ? 1.0f - glm::smoothstep("
        print "                                    25.0f,"
        print "                                    115.0f,"
        print "                                    totalLength - sample.along"
        print "                                )"
        print "                                : 0.0f;"

        assignment++
        next
    }

    if ($0 ~ /surface.normal = glm::vec3\(/)
    {
        print

        getline

        if ($0 !~ /0.0f, 1.0f, 0.0f/)
        {
            print "[ERROR] Unexpected water vertex normal." > "/dev/stderr"
            exit 1
        }

        print "                    sample.estuary, 1.0f, 0.0f"

        normal++
        next
    }

    print
}

END {
    if (field != 1 || assignment != 1 || normal != 1)
    {
        print "[ERROR] Estuary data patch failed." > "/dev/stderr"
        exit 1
    }
}
