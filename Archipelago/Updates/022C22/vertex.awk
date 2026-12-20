function appendFile(path, text)
{
    while ((getline text < path) > 0)
        print text

    close(path)
}

{
    if ($0 ~ /^void main\(\)/)
    {
        appendFile("Updates/022C22/distribution.glsl")
        mainCount++
    }

    if ($0 ~ /vec2 rootOffset = vec2\(0.0\)/)
    {
        geometryCount++
        skipGeometry = 1

        appendFile("Updates/022C22/geometry.glsl")
    }

    if (skipGeometry && $0 ~ /root.xz \+= rootOffset;/)
    {
        skipGeometry = 0
        geometryEnd++
    }

    if (skipGeometry)
        next

    if ($0 ~ /PELagOS NEVER MATCH/)
        next

    if ($0 ~ /PE[L]AGOS NATURAL GRASS LIGHTING V3/)
    {
        lightingCount++
        skipLighting = 1

        appendFile("Updates/022C22/lighting.glsl")
    }

    if (skipLighting && $0 ~ /vBladeHeight = bladeHeight;/)
    {
        skipLighting = 0
        lightingEnd++
    }

    if (skipLighting)
        next

    print
}

END
{
    if (mainCount != 1 || geometryCount != 1 || geometryEnd != 1 || lightingCount != 1 || lightingEnd != 1)
    {
        print "[ERROR] Grass vertex integration failed." > "/dev/stderr"

        print "Main:", mainCount > "/dev/stderr"
        print "Geometry:", geometryCount > "/dev/stderr"
        print "Geometry end:", geometryEnd > "/dev/stderr"
        print "Lighting:", lightingCount > "/dev/stderr"
        print "Lighting end:", lightingEnd > "/dev/stderr"

        exit 1
    }
}
