{
    print

    if ($0 ~ /mouth[[:space:]]*\*[[:space:]]*0\.15f[[:space:]]*;/)
    {
        while ((getline line < "Updates/011/bed_transition.txt") > 0)
        {
            print line
        }

        close("Updates/011/bed_transition.txt")

        installed++
    }
}

END {
    if (installed != 1)
    {
        print "[ERROR] Bed transition marker count: " installed+0 > "/dev/stderr"
        exit 1
    }
}
