{
    line = $0

    if (line ~ /mix[(]0[.]040, 0[.]110, randomA[)]/)
    {
        sub(/0[.]040, 0[.]110/, "0.035, 0.090", line)
        microHeight++
    }

    if (line ~ /mix[(]0[.]100, 0[.]230, randomA[)]/)
    {
        sub(/0[.]100, 0[.]230/, "0.080, 0.190", line)
        mediumHeight++
    }

    if (line ~ /mix[(]0[.]0023, 0[.]0058, randomB[)]/)
    {
        sub(/0[.]0023, 0[.]0058/, "0.0030, 0.0056", line)
        microWidth++
    }

    if (line ~ /mix[(]0[.]0035, 0[.]0080, randomB[)]/)
    {
        sub(/0[.]0035, 0[.]0080/, "0.0042, 0.0074", line)
        mediumWidth++
    }

    if (line ~ /mix[(]0[.]005, 0[.]012, randomB[)]/)
    {
        sub(/0[.]005, 0[.]012/, "0.0055, 0.0095", line)
        tallWidth++
    }

    if (line ~ /mix[(]0[.]68, 1[.]12, randomA[)]/)
    {
        sub(/0[.]68, 1[.]12/, "0.60, 0.98", line)
        tallHeight++
    }

    if (line ~ /randomA [*] 1[.]45;/)
    {
        sub(/1[.]45/, "2.05", line)
        directions++
    }

    if (line ~ /0[.]14 [+]/)
    {
        sub(/0[.]14/, "0.095", line)
        wind++
    }

    if (line ~ /windWave [*] 0[.]085/)
    {
        sub(/0[.]085/, "0.065", line)
    }

    if (line ~ /gust [*] 0[.]065/)
    {
        sub(/0[.]065/, "0.055", line)
    }

    if (line ~ /flutter [*] 0[.]022/)
    {
        sub(/0[.]022/, "0.018", line)
    }

    if (line ~ /width [*]= 1[.]0 [+] 0[.]52/)
    {
        sub(/0[.]52/, "0.78", line)
        distanceWidth++
    }

    print line
}
END {
    if (microHeight != 1 || mediumHeight != 1 || microWidth != 1 || mediumWidth != 1 || tallWidth != 1 || tallHeight != 1 || directions != 1 || wind != 1 || distanceWidth != 1)
    {
        print "[ERROR] Grass geometry marker mismatch." > "/dev/stderr"

        print "Micro height: " microHeight > "/dev/stderr"
        print "Medium height: " mediumHeight > "/dev/stderr"
        print "Micro width: " microWidth > "/dev/stderr"
        print "Medium width: " mediumWidth > "/dev/stderr"
        print "Tall width: " tallWidth > "/dev/stderr"
        print "Tall height: " tallHeight > "/dev/stderr"
        print "Directions: " directions > "/dev/stderr"
        print "Wind: " wind > "/dev/stderr"
        print "Distance width: " distanceWidth > "/dev/stderr"

        exit 1
    }
}
