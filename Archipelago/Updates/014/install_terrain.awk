BEGIN {
    count = 0
    upload = 0
}

{
    lines[NR] = $0
}

END {
    for (i = 1; i <= NR; ++i) {
        if (lines[i] ~ /(^|[^[:alnum:]_])indices\.data[[:space:]]*\(/) {
            if (lines[i] ~ /[.>]indices[.]data/) continue;
            count++
            dataLine = i
        }
    }

    if (count != 1) {
        print "[ERROR] Expected one terrain index upload." > "/dev/stderr"
        print "[INFO] Matches: " count > "/dev/stderr"
        exit 1
    }

    for (i = dataLine; i >= 1 && i >= dataLine - 15; --i) {
        if (lines[i] ~ /glBufferData[[:space:]]*\(/) {
            upload = i
            break
        }
    }

    if (upload == 0) {
        print "[ERROR] Cannot find terrain GPU upload." > "/dev/stderr"
        exit 1
    }

    statement = ""

    for (i = upload; i <= dataLine; ++i) {
        statement = statement " " lines[i]
    }

    if (statement !~ /GL_ELEMENT_ARRAY_BUFFER/) {
        print "[ERROR] Unexpected terrain GPU buffer target." > "/dev/stderr"
        exit 1
    }

    if (statement ~ /rivers\.indices/) {
        print "[ERROR] River buffer detected instead of terrain." > "/dev/stderr"
        exit 1
    }

    for (i = 1; i <= NR; ++i) {
        if (i == upload) {
            print ""
            print "        // PELAGOS TERRAIN CHUNK SYSTEM V1"
            print "        if (!ocean)"
            print "        {"
            print "            chunkGrid.build("
            print "                vertices,"
            print "                indices,"
            print "                resolution,"
            print "                24"
            print "            );"
            print "        }"
            print "        else"
            print "        {"
            print "            chunkGrid.clear();"
            print "        }"
            print ""
        }

        print lines[i]
    }

    print "[CHECK] Terrain index data line: " dataLine > "/dev/stderr"
    print "[CHECK] GPU upload line: " upload > "/dev/stderr"
    print "[OK] Chunk integration prepared." > "/dev/stderr"
}
