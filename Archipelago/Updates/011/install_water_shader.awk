BEGIN {
    oceanFunction = 0
    mainFunction = 0
    collecting = 0
    riverCall = 0
    oceanCall = ""
}

{
    lines[NR] = $0

    if ($0 ~ /^void main\(\)/)
        mainFunction = 1

    if (mainFunction && $0 ~ /color = renderOcean\(/)
    {
        collecting = 1
        oceanCall = $0
        sub(/color = renderOcean/, "vec3 oceanAtMouth = renderOcean", oceanCall)
        next
    }

    if (collecting)
    {
        oceanCall = oceanCall "\n" $0

        if ($0 ~ /\);/)
        {
            collecting = 0
            callFound++
        }
    }
}

END {
    if (callFound != 1)
    {
        print "[ERROR] Ocean call not found." > "/dev/stderr"
        exit 1
    }

    mainFunction = 0

    for (i = 1; i <= NR; ++i)
    {
        line = lines[i]

        if (line ~ /^in vec3 vRiverData;/)
        {
            print line
            print "in float vEstuary;"
            varying++
            continue
        }

        if (line ~ /^vec3 renderOcean\(/)
            oceanFunction = 1

        if (line ~ /^float sampleLandHeight\(/)
            oceanFunction = 0

        if (oceanFunction && line ~ /discard;/)
        {
            gsub(/discard;/, "{ if (uOcean == 1) discard; }", line)
            protectedDiscard++
        }

        if (line ~ /^void main\(\)/)
            mainFunction = 1

        if (mainFunction && line ~ /color = renderRiver\(/)
            riverCall = 1

        print line

        if (riverCall && line ~ /\);/)
        {
            print ""
            print "        float mouthBlend ="
            print "            smoothstep(0.0, 1.0, vEstuary);"
            print ""
            print "        if (mouthBlend > 0.001)"
            print "        {"
            print oceanCall
            print ""
            print "            if (!any(isnan(oceanAtMouth)) &&"
            print "                !any(isinf(oceanAtMouth)))"
            print "            {"
            print "                color = mix("
            print "                    color,"
            print "                    oceanAtMouth,"
            print "                    mouthBlend"
            print "                );"
            print "            }"
            print "        }"

            riverCall = 0
            inserted++
        }
    }

    if (varying != 1 || inserted != 1 || protectedDiscard < 1)
    {
        print "[ERROR] Estuary fragment patch failed." > "/dev/stderr"
        exit 1
    }
}
