function appendFile(path, text)
{
    while ((getline text < path) > 0)
        print text

    close(path)
}

{
    if ($0 ~ /PELAGOS GRASS DISTRIBUTION V2/)
    {
        distributionCount++

        skipping = 1

        appendFile("Updates/022C22/habitat.cpp")
    }

    if (skipping && $0 ~ /temperatureFactor;/)
    {
        skipping = 0
        distributionEnd++

        next
    }

    if (skipping)
        next

    if ($0 ~ /height = std::clamp\(/)
    {
        print "                    height *= 0.78f + habitat * 0.44f;"
        print ""

        heightCount++
    }

    if ($0 ~ /instance.surface = glm::vec4\(/)
    {
        inSurface = 1
    }

    if (inSurface && $0 ~ /^[[:space:]]*1\.0f[[:space:]]*$/)
    {
        print "                        habitat"

        surfaceCount++
        next
    }

    if (inSurface && $0 ~ /\);/)
    {
        inSurface = 0
    }

    print
}

END
{
    if (distributionCount != 1 || distributionEnd != 1 || heightCount != 1 || surfaceCount != 1)
    {
        print "[ERROR] Grass generator integration failed." > "/dev/stderr"

        print "Distribution:", distributionCount > "/dev/stderr"
        print "Distribution end:", distributionEnd > "/dev/stderr"
        print "Height:", heightCount > "/dev/stderr"
        print "Surface:", surfaceCount > "/dev/stderr"

        exit 1
    }
}
