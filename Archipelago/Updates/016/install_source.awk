BEGIN {
    build = 0
    waiting = 0
    reset = 0
    upload = 0
    buffer = 0
    collecting = 0
}

{
    if ($0 ~ /chunkGrid\.build\(/) {
        waiting = 1
        build++
    }

    if (waiting && $0 ~ /^[[:space:]]*\);/) {
        print
        print ""
        print "        visibility.resetLODHistory();"
        print ""
        print "        indexCount = static_cast<GLsizei>("
        print "            chunkGrid.indexCount()"
        print "        );"
        reset++
        waiting = 0
        next
    }

    if (reset && $0 ~ /glBufferData[[:space:]]*\(/ && !upload) {
        collecting = 1
    }

    if (collecting) {
        buffer++
        statement = statement " " $0

        if ($0 ~ /;/) {
            if (statement !~ /GL_ELEMENT_ARRAY_BUFFER/ || statement !~ /indices\.data/) {
                print "[ERROR] Unexpected index upload block." > "/dev/stderr"
                exit 1
            }

            print "        glBufferData("
            print "            GL_ELEMENT_ARRAY_BUFFER,"
            print "            static_cast<GLsizeiptr>("
            print "                indices.size() * sizeof(std::uint32_t)"
            print "            ),"
            print "            indices.data(),"
            print "            GL_STATIC_DRAW"
            print "        );"

            collecting = 0
            upload++
        }

        next
    }

    print
}

END {
    print "[CHECK] Chunk build: " build > "/dev/stderr"
    print "[CHECK] LOD reset: " reset > "/dev/stderr"
    print "[CHECK] EBO upload: " upload > "/dev/stderr"
    print "[CHECK] Original upload lines: " buffer > "/dev/stderr"

    if (build != 1 || reset != 1 || upload != 1 || collecting || waiting) {
        print "[ERROR] GPU index buffer integration failed." > "/dev/stderr"
        exit 1
    }
}
