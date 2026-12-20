BEGIN {
    includes = 0
    cache = 0
    best = 0
    fallback = 0
}

/^#pragma once/ {
    print
    print "#include \"Game/World/Physics/BoulderCollision.hpp\""
    includes++
    next
}

/^[[:space:]]*Result best;/ {
    print
    print "            BoulderCollision spawnCollision;"
    cache++
    next
}

/^[[:space:]]*bestScore = score;/ {
    print "                    const glm::vec3 spawnFeet(x, h, z);"
    print ""
    print "                    spawnCollision.prepare("
    print "                        surface, seed, spawnFeet"
    print "                    );"
    print ""
    print "                    if (!spawnCollision.canSpawn(spawnFeet))"
    print "                        continue;"
    print ""
    best++
}

/best.position = glm::vec3\(x, h, z\);/ {
    print "                        const glm::vec3 fallbackFeet(x, h, z);"
    print ""
    print "                        spawnCollision.prepare("
    print "                            surface, seed, fallbackFeet"
    print "                        );"
    print ""
    print "                        if (!spawnCollision.canSpawn(fallbackFeet))"
    print "                            continue;"
    print ""
    fallback++
}

{
    print
}

END {
    if (includes != 1 || cache != 1 || best != 1 || fallback != 1) {
        print "[ERROR] SpawnFinder integration marker mismatch." > "/dev/stderr"
        print "include=" includes " cache=" cache " best=" best " fallback=" fallback > "/dev/stderr"
        exit 1
    }
}
