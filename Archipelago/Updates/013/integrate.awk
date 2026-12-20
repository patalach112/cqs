BEGIN {
    camera = 0
    viewport = 0
    terrain = 0
    ocean = 0
    rivers = 0
    swap = 0
    version = 0
}

{
    version += gsub(/v0\.0\.2-dev\.7E/, "v0.0.2-dev.8A")

    if ($0 ~ /Pelagos::Camera[[:space:]]+camera[[:space:]]*;/) {
        print
        print ""
        print "        Pelagos::PerformanceMonitor performance;"
        camera++
        next
    }

    if ($0 ~ /^[[:space:]]*glViewport[[:space:]]*\(/) {
        print "            performance.beginFrame();"
        print ""
        viewport++
    }

    if ($0 ~ /^[[:space:]]*terrain\.draw\(\);/) {
        print "            performance.skyFinished();"
        print
        print "            performance.terrainFinished();"
        terrain++
        next
    }

    if ($0 ~ /^[[:space:]]*ocean\.draw\(\);/) {
        print
        print "            performance.oceanFinished();"
        ocean++
        next
    }

    if ($0 ~ /^[[:space:]]*terrain\.drawRivers\(\);/) {
        print
        print "            performance.riversFinished();"
        rivers++
        next
    }

    if ($0 ~ /^[[:space:]]*SDL_GL_SwapWindow\(window\);/) {
        print "            performance.beforeSwap();"
        print
        print "            performance.afterSwap(seed);"
        swap++
        next
    }

    print
}

END {
    print "[CHECK] Camera: " camera > "/dev/stderr"
    print "[CHECK] Viewport: " viewport > "/dev/stderr"
    print "[CHECK] Terrain: " terrain > "/dev/stderr"
    print "[CHECK] Ocean: " ocean > "/dev/stderr"
    print "[CHECK] Rivers: " rivers > "/dev/stderr"
    print "[CHECK] Swap: " swap > "/dev/stderr"
    print "[CHECK] Version replacements: " version > "/dev/stderr"

    if (camera != 1 || viewport != 1 || terrain != 1 || ocean != 1 || rivers != 1 || swap != 1 || version < 1) {
        print "[ERROR] Integration markers do not match." > "/dev/stderr"
        exit 1
    }

    print "[OK] All integration markers verified." > "/dev/stderr"
}
