BEGIN {
    includeCount = 0
    prepareCount = 0
    walkCount = 0
    swimCount = 0
    spawnCount = 0
    memberCount = 0
    logCount = 0
    swimGroundCount = 0
    inSimulate = 0
    inSwim = 0
    inSpawn = 0
    replaceGround = 0
}

/^#pragma once/ {
    print
    print "#include \"Game/World/Physics/BoulderCollision.hpp\""
    includeCount++
    next
}

/^[[:space:]]*void simulate\(/ {
    inSimulate = 1
}

/^[[:space:]]*void constrainBoundary\(/ {
    inSimulate = 0
}

/^[[:space:]]*void swim\(/ {
    inSwim = 1
}

/^[[:space:]]*void updateCamera\(/ {
    inSwim = 0
}

/^[[:space:]]*void spawn\(/ {
    inSpawn = 1
}

inSimulate && /const auto water =/ {
    print "            boulderCollision.prepare("
    print "                surface, physicsSeed, position"
    print "            );"
    print ""
    prepareCount++
}

inSimulate && /^[[:space:]]*position.x = candidate.x;/ {
    print "            // PELAGOS BOULDER PHYSICS V1"
    print "            const float bodyHeight = input.crouch"
    print "                ? BoulderCollision::crouchingHeight"
    print "                : BoulderCollision::playerHeight;"
    print ""
    print "            boulderCollision.resolveHorizontal("
    print "                position,"
    print "                candidate,"
    print "                velocity,"
    print "                bodyHeight"
    print "            );"
    print ""
    print "            constrainBoundary(surface, candidate);"
    print ""
    print "            ground = surface.heightAt("
    print "                candidate.x, candidate.z"
    print "            );"
    print ""
    print "            ground = boulderCollision.supportHeight("
    print "                position,"
    print "                candidate,"
    print "                ground"
    print "            );"
    print ""
    walkCount++
}

inSwim && /^[[:space:]]*const float actualGround =/ {
    print "            // PELAGOS SHORELINE BOULDER COLLISION"
    print "            boulderCollision.resolveHorizontal("
    print "                position,"
    print "                candidate,"
    print "                velocity,"
    print "                settings.swimmingEyeHeight + 0.14f"
    print "            );"
    print ""
    print "            constrainBoundary(surface, candidate);"
    print ""
    print "            const float actualGround ="
    print "                boulderCollision.supportHeight("
    print "                    position,"
    print "                    candidate,"
    print "                    surface.heightAt("
    print "                        candidate.x,"
    print "                        candidate.z"
    print "                    )"
    print "                );"
    print ""
    swimCount++
    replaceGround = 1
    next
}

replaceGround {
    if ($0 ~ /^[[:space:]]*\);/) {
        replaceGround = 0
        swimGroundCount++
    }
    next
}

inSpawn && /const auto start = Clock::now\(\);/ {
    print
    print ""
    print "            physicsSeed = seed;"
    print "            boulderCollision.clear();"
    print ""
    spawnCount++
    next
}

inSpawn && /^[[:space:]]*position = result.position;/ {
    print
    print ""
    print "            boulderCollision.prepare("
    print "                surface, physicsSeed, position"
    print "            );"
    print ""
    print "            std::cout"
    print "                << \"[BOULDER PHYSICS V1]\""
    print "                << \" Chunks: \""
    print "                << boulderCollision.chunkCount()"
    print "                << \" | Local boulders: \""
    print "                << boulderCollision.boulderCount()"
    print "                << \" | Player radius: \""
    print "                << BoulderCollision::playerRadius"
    print "                << \" m | 120 Hz\""
    print "                << std::endl;"
    print ""
    logCount++
    next
}

/^[[:space:]]*Settings settings;/ {
    print "        BoulderCollision boulderCollision;"
    print "        std::uint32_t physicsSeed = 0;"
    print ""
    memberCount++
    inSpawn = 0
}

{
    print
}

END {
    if (includeCount != 1 || prepareCount != 1 || walkCount != 1 || swimCount != 1 || spawnCount != 1 || memberCount != 1 || logCount != 1 || swimGroundCount != 1 || replaceGround != 0) {
        print "[ERROR] PlayerController collision marker mismatch." > "/dev/stderr"
        print "include=" includeCount " prepare=" prepareCount " walk=" walkCount " swim=" swimCount > "/dev/stderr"
        print "spawn=" spawnCount " member=" memberCount " log=" logCount " swimGround=" swimGroundCount > "/dev/stderr"
        exit 1
    }
}
