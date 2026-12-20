BEGIN {
    versions = 0
    previews = 0

    print "#include <algorithm>"
    print "#include <cmath>"
    print "#include <cstdlib>"
    print "#include <iostream>"
}

{
    versions += gsub(/v0[.]0[.]3-dev[.]6E[.]2/, "v0.0.3-dev.6E.3")

    if ($0 ~ /player[.]update[[:space:]]*[(]/) {
        while ((getline line < "Updates/021G3/preview.txt") > 0)
            print line

        close("Updates/021G3/preview.txt")
        previews++
    }

    print
}

END {
    if (versions < 1 || previews != 1) {
        print "[ERROR] Main.cpp integration failed." > "/dev/stderr"
        exit 1
    }
}
