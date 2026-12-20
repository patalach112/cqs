function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    print "#include \"Game/World/Hydrology/RiverGenerator.hpp\""
    print "#include <thread>"

    skipGeneration = 0
    skipMask = 0
    pending = 0
}

{
    if (skipGeneration)
    {
        if ($0 ~ /^[[:space:]]*if \(!ocean\)/)
        {
            skipGeneration = 0
            print
        }

        next
    }

    if (skipMask)
    {
        if ($0 ~ /\);/)
            skipMask = 0

        next
    }

    if ($0 ~ /IslandGenerator generator\(seed\);/)
    {
        print

        insertFile("Updates/009/parallel_generation.txt")

        skipGeneration = 1
        generationInstalled++

        next
    }

    if ($0 ~ /const auto oceanMask =/)
    {
        skipMask = 1
        removedMask++

        next
    }

    if ($0 ~ /Terrain::~Terrain\(\)/)
    {
        print

        getline
        print

        print "        if (riverVAO != 0)"
        print "        {"
        print "            glDeleteVertexArrays(1, &riverVAO);"
        print "            glDeleteBuffers(1, &riverVBO);"
        print "            glDeleteBuffers(1, &riverEBO);"
        print "        }"

        destructorInstalled++

        next
    }

    if ($0 ~ /^[[:space:]]*if \(!ocean\)/)
    {
        first = $0

        getline
        second = $0

        getline
        third = $0

        if (third ~ /auto getHeight/)
        {
            insertFile("Updates/009/river_integration.txt")
            riversInstalled++
        }

        print first
        print second
        print third

        next
    }

    if ($0 ~ /void Terrain::draw\(\) const/)
    {
        print "    void Terrain::drawRivers() const"
        print "    {"
        print "        if (riverIndexCount <= 0)"
        print "            return;"
        print ""
        print "        glBindVertexArray(riverVAO);"
        print "        glDrawElements("
        print "            GL_TRIANGLES,"
        print "            riverIndexCount,"
        print "            GL_UNSIGNED_INT,"
        print "            nullptr"
        print "        );"
        print "        glBindVertexArray(0);"
        print "    }"
        print ""

        drawInstalled++
    }

    gsub(/ISLAND GENERATOR V4/, "ISLAND GENERATOR V5")

    print
}

END {
    if (generationInstalled != 1 || riversInstalled != 1 || removedMask != 1 || destructorInstalled != 1 || drawInstalled != 1)
    {
        print "[ERROR] Terrain patch markers failed." > "/dev/stderr"
        exit 1
    }
}
