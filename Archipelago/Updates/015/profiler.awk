BEGIN {
    getter = 0
    counter = 0
    member = 0
}

{
    if ($0 ~ /^[[:space:]]*void beginFrame\(\)/) {
        print "        std::uint64_t reportNumber() const"
        print "        {"
        print "            return completedReports;"
        print "        }"
        print ""
        getter++
    }

    if ($0 ~ /^[[:space:]]*printReport\(seed\);/) {
        print
        print "                ++completedReports;"
        counter++
        next
    }

    if ($0 ~ /^[[:space:]]*GpuProfiler gpu;/) {
        print
        print ""
        print "        std::uint64_t completedReports = 0;"
        member++
        next
    }

    print
}

END {
    print "[CHECK] Profiler getter: " getter > "/dev/stderr"
    print "[CHECK] Report counter: " counter > "/dev/stderr"
    print "[CHECK] Report member: " member > "/dev/stderr"

    if (getter != 1 || counter != 1 || member != 1) {
        print "[ERROR] Performance monitor markers failed." > "/dev/stderr"
        exit 1
    }
}
