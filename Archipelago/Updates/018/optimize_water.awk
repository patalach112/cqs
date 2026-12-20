BEGIN {
    skipResize = 0
    skipCandidates = 0
    resizeCount = 0
    candidateCount = 0
    mapCount = 0
}

{
    if ($0 ~ /^#include <vector>/) {
        print
        print "#include <unordered_map>"
        next
    }

    if ($0 ~ /bins\.resize\(/) {
        skipResize = 1
        resizeCount++
        next
    }

    if (skipResize) {
        if ($0 ~ /\);/) {
            skipResize = 0
        }
        next
    }

    if ($0 ~ /const auto& candidates =/) {
        skipCandidates = 1
        candidateCount++

        print "            const std::size_t cellIndex ="
        print "                static_cast<std::size_t>(iz)"
        print "                * resolution + ix;"
        print ""
        print "            const auto found = bins.find(cellIndex);"
        print ""
        print "            if (found == bins.end())"
        print "            {"
        print "                if (result.present)"
        print "                    result.depth = result.level - ground;"
        print ""
        print "                return result;"
        print "            }"
        print ""
        print "            const auto& candidates = found->second;"
        next
    }

    if (skipCandidates) {
        if ($0 ~ /\];/) {
            skipCandidates = 0
        }
        next
    }

    if ($0 ~ /std::vector<std::vector<std::uint32_t>> bins;/) {
        print "        std::unordered_map<std::size_t, std::vector<std::uint32_t>> bins;"
        mapCount++
        next
    }

    print
}

END {
    if (resizeCount != 1 || candidateCount != 1 || mapCount != 1 || skipResize || skipCandidates) {
        print "[ERROR] Water optimization failed." > "/dev/stderr"
        exit 1
    }

    print "[OK] Sparse freshwater lookup prepared." > "/dev/stderr"
}
