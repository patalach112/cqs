{
    gsub(/2560\.0/, "3456.0")

    if ($0 ~ /^in vec3 vWorldPosition;/)
    {
        print
        print "in vec3 vRiverData;"
        varyingInstalled++
        next
    }

    if ($0 ~ /^void main\(\)/)
    {
        while ((getline line < "Updates/009/river_shader.txt") > 0)
            print line

        close("Updates/009/river_shader.txt")

        mainFound = 1
        functionInstalled++
    }

    if (mainFound && $0 ~ /if \(uOcean == 1\)/)
    {
        print "    if (uOcean == 3)"
        print "    {"
        print "        color = renderRiver("
        print "            vWorldPosition,"
        print "            vRiverData"
        print "        );"
        print "    }"
        print "    else if (uOcean == 1)"

        branchInstalled++
        next
    }

    print
}

END {
    if (functionInstalled != 1 || branchInstalled != 1 || varyingInstalled != 1)
    {
        print "[ERROR] Shader installation failed." > "/dev/stderr"
        exit 1
    }
}
