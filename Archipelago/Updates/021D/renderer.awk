function insertFile(path, line) {
    while ((getline line < path) > 0)
        print line
    close(path)
}

BEGIN {
    mode = 0
    constructor = 0
    destructor = 0
    draw = 0
    members = 0
    refresh = 0
    deletion = 0
    generation = 0
    queue = 0
}

mode == 1 {
    if ($0 ~ /^[[:space:]]*private:/) {
        print
        mode = 0
    }
    next
}

mode == 2 {
    if ($0 ~ /^[[:space:]]*void refreshQueue\(/) {
        print
        refresh++
        mode = 0
    }
    next
}

mode == 3 {
    if ($0 ~ /it = chunks.erase\(it\);/) {
        print "                    cachedPlants -= it->second.plants.size();"
        print
        deletion++
        mode = 0
    }
    next
}

mode == 4 {
    next
}

/glGenVertexArrays\(1, &vao\);/ {
    print
    print "            glGenBuffers(1, &streamBuffer);"
    print "            visiblePlants.reserve(2048);"
    constructor++
    next
}

/if \(vao != 0\)/ {
    print "            if (streamBuffer != 0)"
    print "                glDeleteBuffers(1, &streamBuffer);"
    print ""
    print
    destructor++
    next
}

/^[[:space:]]*refreshQueue\(camera\);/ {
    print "                const auto queueStart = Clock::now();"
    print
    print "                const double queueMs ="
    print "                    std::chrono::duration<double, std::milli>("
    print "                        Clock::now() - queueStart"
    print "                    ).count();"
    print "                peakQueueMs = std::max(peakQueueMs, queueMs);"
    queue++
    next
}

/^[[:space:]]*void draw\(/ {
    insertFile("Updates/021D/draw.txt")
    mode = 1
    draw++
    next
}

/^[[:space:]]*struct Chunk[[:space:]]*$/ {
    insertFile("Updates/021D/members.txt")
    mode = 2
    members++
    next
}

/if \(it->second.buffer != 0\)/ {
    mode = 3
    next
}

/^[[:space:]]*void generateChunk\(/ {
    insertFile("Updates/021D/generate.txt")
    generation++
    mode = 4
    next
}

{
    gsub(/MEADOW SYSTEM V1/, "MEADOW SYSTEM V2")
    gsub(/Plant variants: 4/, "Plant variants: 5")
    gsub(/MEADOW STREAMING SPIKE/, "MEADOW CPU STREAMING SPIKE")
    print
}

END {
    if (constructor != 1 || destructor != 1 || draw != 1 || members != 1 || refresh != 1 || deletion != 1 || generation != 1 || queue != 1) {
        print "[ERROR] MeadowRenderer conversion failed." > "/dev/stderr"
        print "constructor=" constructor " destructor=" destructor " draw=" draw " members=" members > "/dev/stderr"
        print "refresh=" refresh " deletion=" deletion " generation=" generation " queue=" queue > "/dev/stderr"
        exit 1
    }
}
