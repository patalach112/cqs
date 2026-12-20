BEGIN {
    print "#include <cstdlib>"
    print "#include <string>"
    print ""
}

{
    line = $0

    gsub(/v0[.]0[.]3-dev[.]5A/, "v0.0.3-dev.5B.1", line)

    gsub(/ARCHIPELAGO NATURAL ENVIRONMENT V1/, "ARCHIPELAGO GRASS REALISM V3", line)

    if (line ~ /SDL_Window[[:space:]]*[*][[:space:]]*window[[:space:]]*=/)
    {
        while ((getline code < "Updates/021B/msaa_setup.txt") > 0)
        {
            print code
        }

        close("Updates/021B/msaa_setup.txt")

        setup++
    }

    if (line ~ /Archipelago::GrassRenderer[[:space:]]+grassRenderer[[:space:]]*;/)
    {
        while ((getline code < "Updates/021B/msaa_runtime.txt") > 0)
        {
            print code
        }

        close("Updates/021B/msaa_runtime.txt")

        runtime++
    }

    print line
}
END {
    if (setup != 1 || runtime != 1)
    {
        print "[ERROR] MSAA integration marker mismatch." > "/dev/stderr"

        print "Window setup markers: " setup > "/dev/stderr"
        print "Runtime markers: " runtime > "/dev/stderr"

        exit 1
    }
}
