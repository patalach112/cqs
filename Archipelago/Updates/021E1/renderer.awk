function insertFile(path, line) {
    while ((getline line < path) > 0)
        print line
    close(path)
}

BEGIN {
    partitionCount = 0
    drawCount = 0
    drawEnd = 0
    drawReport = 0
    triangleReport = 0
    shrubReport = 0
    version = 0
    replacing = 0
}

replacing {
    if ($0 ~ /^[[:space:]]*glBindVertexArray\(0\);/) {
        print
        replacing = 0
        drawEnd++
    }
    next
}

/^[[:space:]]*const auto visibilityFinished =/ {
    insertFile("Updates/021E1/partition.txt")
    partitionCount++
}

/^[[:space:]]*glDrawArraysInstanced\(/ {
    insertFile("Updates/021E1/draw_calls.txt")
    replacing = 1
    drawCount++
    next
}

/visiblePlants\.empty\(\) \? 0 : 1/ {
    print "                    << vegetationDrawCalls"
    drawReport++
    next
}

/visiblePlants\.size\(\) \* 36/ {
    print "                    << submittedTriangles"
    triangleReport++
    next
}

/<< "Rejected chunks: "/ {
    print "                    << \"Visible shrubs: \""
    print "                    << shrubCount << std::endl"
    print "                    << \"Other visible plants: \""
    print "                    << regularCount << std::endl"
    shrubReport++
}

{
    version += gsub(/MEADOW SYSTEM V2\.1/, "MEADOW SYSTEM V2.2")
    gsub(/MEADOW DIAGNOSTICS V2/, "MEADOW DIAGNOSTICS V2.2")
    print
}

END {
    if (partitionCount != 1 || drawCount != 1 || drawEnd != 1 || drawReport != 1 || triangleReport != 1 || shrubReport != 1 || version != 1 || replacing != 0) {
        print "[ERROR] Shrub Renderer V2 integration failed." > "/dev/stderr"
        print "partition=" partitionCount " draw=" drawCount " end=" drawEnd > "/dev/stderr"
        print "drawReport=" drawReport " triangleReport=" triangleReport " shrubReport=" shrubReport " version=" version > "/dev/stderr"
        exit 1
    }
}
