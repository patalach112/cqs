function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    skipDestructor = 0
}

{
    if (skipDestructor)
    {
        if ($0 ~ /^[[:space:]]*}[[:space:]]*$/)
        {
            skipDestructor = 0
        }

        next
    }

    if ($0 ~ /Terrain::~Terrain\(\)/)
    {
        insertFile("Updates/012/release_buffers.txt")
        destructor = 1
    }

    if (destructor && $0 ~ /if \(riverVAO != 0\)/)
    {
        print "        releaseRiverBuffers();"

        destructor = 0
        skipDestructor = 1
        destructorUpdated++

        next
    }

    if ($0 ~ /std::vector<Vertex> vertices;/)
    {
        print "        ++generationNumber;"
        print ""
        print "        const GLsizei previousRiverIndices ="
        print "            riverIndexCount;"
        print ""
        print "        riverIndexCount = 0;"
        print "        indexCount = 0;"
        print ""
        print "        if (!ocean)"
        print "        {"
        print "            std::cout"
        print "                << \"\\n[WORLD REGENERATION]\\n\""
        print "                << \"Generation number: \""
        print "                << generationNumber << '\\''\\n'\\''"
        print "                << \"Seed: \" << seed << '\\''\\n'\\''"
        print "                << \"Previous river triangles: \""
        print "                << previousRiverIndices / 3 << '\\''\\n'\\''"
        print "                << \"Previous draw counts reset.\\n\";"
        print "        }"
        print ""

        reset++
    }

    if ($0 ~ /const auto riverEnd =/)
    {
        print "            if (riverIndexCount == 0)"
        print "            {"
        print "                releaseRiverBuffers();"
        print ""
        print "                std::cout"
        print "                    << \"[WORLD CLEANUP] \""
        print "                    << \"No freshwater buffers retained.\\n\";"
        print "            }"
        print "            else"
        print "            {"
        print "                std::cout"
        print "                    << \"[WORLD CLEANUP] \""
        print "                    << \"Current freshwater triangles: \""
        print "                    << riverIndexCount / 3 << '\\''\\n'\\'';"
        print "            }"
        print ""

        cleanup++
    }

    if ($0 ~ /indexCount =/ && $0 ~ /^[[:space:]]*indexCount =/ && $0 !~ /0;/)
    {
        print "        if (!ocean)"
        print "        {"
        print "            glActiveTexture(GL_TEXTURE8);"
        print "            glBindTexture(GL_TEXTURE_2D, oceanMaskTexture);"
        print ""
        print "            glActiveTexture(GL_TEXTURE0);"
        print "            glBindTexture(GL_TEXTURE_2D, heightTexture);"
        print ""
        print "            std::cout"
        print "                << \"[WORLD CLEANUP] Current height and ocean maps bound.\\n\";"
        print "        }"
        print ""

        textureBinding++
    }

    print
}

END {
    if (destructorUpdated != 1 || reset != 1 || cleanup != 1 || textureBinding != 1 || skipDestructor)
    {
        print "[ERROR] Cleanup patch markers failed." > "/dev/stderr"
        print "Destructor: " destructorUpdated > "/dev/stderr"
        print "Reset: " reset > "/dev/stderr"
        print "Cleanup: " cleanup > "/dev/stderr"
        print "Textures: " textureBinding > "/dev/stderr"
        exit 1
    }
}
