function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    version = 0
    init = 0
    update = 0
}

{
    version += gsub(/v0\.0\.2-dev\.8D/, "v0.0.3-dev.1")

    if ($0 ~ /Pelagos::PerformanceMonitor performance;/) {
        print
        insertFile("Updates/017/player_init.txt")
        init++
        next
    }

    if ($0 ~ /^[[:space:]]*performance\.beginFrame\(\);/) {
        insertFile("Updates/017/player_update.txt")
        update++
    }

    print
}

END {
    print "[CHECK] Version markers: " version > "/dev/stderr"
    print "[CHECK] Player initialization: " init > "/dev/stderr"
    print "[CHECK] Player update: " update > "/dev/stderr"

    if (version < 1 || init != 1 || update != 1) {
        print "[ERROR] Main player integration failed." > "/dev/stderr"
        exit 1
    }
}
