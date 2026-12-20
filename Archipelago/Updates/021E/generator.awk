function insertFile(path, line) {
    while ((getline line < path) > 0)
        print line
    close(path)
}

BEGIN {
    returns = 0
    privateCount = 0
    callCount = 0
}

{
    lines[NR] = $0

    if ($0 ~ /^[[:space:]]*return plants;/) {
        lastReturn = NR
        returns++
    }
}

END {
    if (returns < 2) {
        print "[ERROR] MeadowGenerator return markers missing." > "/dev/stderr"
        exit 1
    }

    for (i = 1; i <= NR; ++i) {
        if (i == lastReturn) {
            print "            appendWildPlants("
            print "                plants,"
            print "                chunkX,"
            print "                chunkZ,"
            print "                seed,"
            print "                temperature,"
            print "                humidity,"
            print "                terrain,"
            print "                rocks"
            print "            );"
            print ""
            callCount++
        }

        if (lines[i] ~ /^[[:space:]]*private:/) {
            print lines[i]
            insertFile("Updates/021E/wild_generator.txt")
            privateCount++
            continue
        }

        print lines[i]
    }

    if (privateCount != 1 || callCount != 1) {
        print "[ERROR] Wild vegetation integration failed." > "/dev/stderr"
        exit 1
    }
}
