function insertFile(path, line)
{
    while ((getline line < path) > 0)
        print line

    close(path)
}

BEGIN {
    version = 0
    state = 0
    view = 0
    projection = 0
    terrain = 0
    ocean = 0
    report = 0
}

{
    version += gsub(/v0\.0\.2-dev\.8B/, "v0.0.2-dev.8C")

    if ($0 ~ /Pelagos::PerformanceMonitor performance;/) {
        print
        insertFile("Updates/015/visibility_state.txt")
        state++
        next
    }

    if ($0 ~ /camera\.view[[:space:]]*\([[:space:]]*\)/) {
        view += gsub(/camera\.view[[:space:]]*\([[:space:]]*\)/, "(visibilityView = camera.view())")
    }

    if ($0 ~ /camera\.projection[[:space:]]*\(/) {
        if ($0 ~ /camera\.projection[[:space:]]*\([^()]*\)/) {
            projection += gsub(/camera\.projection[[:space:]]*\([^()]*\)/, "(visibilityProjection = &)")
        }
    }

    if ($0 ~ /^[[:space:]]*performance\.skyFinished\(\);/) {
        if (view != 1 || projection != 1) {
            print "[ERROR] Camera matrices not captured before rendering." > "/dev/stderr"
            exit 1
        }

        insertFile("Updates/015/visibility_prepare.txt")
        print
        next
    }

    if ($0 ~ /^[[:space:]]*terrain\.draw\(\);/) {
        print "            terrain.drawVisible();"
        terrain++
        next
    }

    if ($0 ~ /^[[:space:]]*ocean\.draw\(\);/) {
        print "            ocean.drawVisible();"
        ocean++
        next
    }

    if ($0 ~ /^[[:space:]]*performance\.afterSwap\(seed\);/) {
        print
        insertFile("Updates/015/visibility_report.txt")
        report++
        next
    }

    print
}

END {
    print "[CHECK] State: " state > "/dev/stderr"
    print "[CHECK] Camera view: " view > "/dev/stderr"
    print "[CHECK] Camera projection: " projection > "/dev/stderr"
    print "[CHECK] Terrain renderer: " terrain > "/dev/stderr"
    print "[CHECK] Ocean renderer: " ocean > "/dev/stderr"
    print "[CHECK] Visibility report: " report > "/dev/stderr"
    print "[CHECK] Version: " version > "/dev/stderr"

    if (state != 1 || view != 1 || projection != 1 || terrain != 1 || ocean != 1 || report != 1 || version < 1) {
        print "[ERROR] Main integration markers failed." > "/dev/stderr"
        exit 1
    }
}
