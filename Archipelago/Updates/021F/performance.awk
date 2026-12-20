{
    sub(/\r$/, "")
}

 /gpuTerrain[[:space:]]*\+=[[:space:]]*result[.]terrain/ {
    print
    print "                gpuGeology += result.geology;"
    print "                gpuGrass += result.grass;"
    print "                gpuMeadow += result.meadow;"
    accumulated++
    next
}

 /void[[:space:]]+oceanFinished[[:space:]]*\(/ {
    print "        void geologyFinished()"
    print "        {"
    print "            if (enabled)"
    print "                gpu.mark(GpuProfiler::GeologyEnd);"
    print "        }"
    print ""
    print "        void grassFinished()"
    print "        {"
    print "            if (enabled)"
    print "                gpu.mark(GpuProfiler::GrassEnd);"
    print "        }"
    print ""
    print "        void meadowFinished()"
    print "        {"
    print "            if (enabled)"
    print "                gpu.mark(GpuProfiler::MeadowEnd);"
    print "        }"
    print ""
    methods++
}

 /^[[:space:]]*gpuTerrain[[:space:]]*=[[:space:]]*0[.]0;/ {
    print
    print "            gpuGeology = 0.0;"
    print "            gpuGrass = 0.0;"
    print "            gpuMeadow = 0.0;"
    reset++
    next
}

 /double[[:space:]]+gpuTerrain[[:space:]]*=/ {
    print
    print "        double gpuGeology = 0.0;"
    print "        double gpuGrass = 0.0;"
    print "        double gpuMeadow = 0.0;"
    members++
    next
}

 /<<[[:space:]]*"Ocean: / {
    print "                    << \"Geology: \""
    print "                    << gpuGeology / count << \" ms  (\""
    print "                    << gpuGeology / total * 100.0 << \"%)\\n\""
    print "                    << \"Grass: \""
    print "                    << gpuGrass / count << \" ms  (\""
    print "                    << gpuGrass / total * 100.0 << \"%)\\n\""
    print "                    << \"Meadow: \""
    print "                    << gpuMeadow / count << \" ms  (\""
    print "                    << gpuMeadow / total * 100.0 << \"%)\\n\""
    report++
}

{
    gsub(/Version: 1[.]0/, "Version: 2.0")
    print
}

END {
    if (accumulated != 1 || methods != 1 || reset != 1 || members != 1 || report != 1) {
        print "[ERROR] Performance Monitor marker mismatch." > "/dev/stderr"
        print "accumulated=" accumulated " methods=" methods " reset=" reset " members=" members " report=" report > "/dev/stderr"
        exit 1
    }
}
