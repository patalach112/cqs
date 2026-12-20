BEGIN {
    species = 0
    height = 0
    replacing = 0
}

/if \(speciesRoll < 0.31f\)/ {
    print "                if (speciesRoll < 0.27f)"
    print "                    species = 0;"
    print "                else if (speciesRoll < 0.50f)"
    print "                    species = 1;"
    print "                else if (speciesRoll < 0.63f)"
    print "                    species = 2;"
    print "                else if (speciesRoll < 0.81f)"
    print "                    species = 3;"
    print "                else"
    print "                    species = 4;"
    print ""
    print "                if (species == 4 &&"
    print "                    (humidity < 0.40f ||"
    print "                     localTemperature > 31.0f))"
    print "                {"
    print "                    species = 3;"
    print "                }"
    species++
    replacing = 1
    next
}

replacing {
    if ($0 ~ /^[[:space:]]*species = 3;/) {
        replacing = 0
    }
    next
}

/height \*= patchScale \* randomHeight;/ {
    print "                    if (plantSpecies == 4)"
    print "                        height = 0.155f;"
    print ""
    height++
}

{
    print
}

END {
    if (species != 1 || height != 1 || replacing != 0) {
        print "[ERROR] Clover generator integration failed." > "/dev/stderr"
        exit 1
    }
}
