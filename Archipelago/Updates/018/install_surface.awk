BEGIN {
    includes = 0
    methods = 0
    members = 0
}

{
    if ($0 ~ /^#pragma once/) {
        print
        print ""
        print "#include \"Game/World/Physics/WaterSurface.hpp\""
        includes++
        next
    }

    if ($0 ~ /^[[:space:]]*private:[[:space:]]*$/) {
        print ""
        print "        template<typename RiverMeshType>"
        print "        void rebuildWater("
        print "            const std::vector<std::uint8_t>& oceanMask,"
        print "            const RiverMeshType& rivers,"
        print "            int gridRow,"
        print "            float cellSize)"
        print "        {"
        print "            water.rebuild(oceanMask, rivers, gridRow, cellSize);"
        print "        }"
        print ""
        print "        WaterSurface::Sample waterAt(float x, float z) const"
        print "        {"
        print "            return water.sample(x, z, heightAt(x, z));"
        print "        }"
        print ""
        print
        methods++
        next
    }

    if ($0 ~ /std::vector<float> heights;/) {
        print
        print ""
        print "        WaterSurface water;"
        members++
        next
    }

    print
}

END {
    if (includes != 1 || methods != 1 || members != 1) {
        print "[ERROR] TerrainSurface integration failed." > "/dev/stderr"
        exit 1
    }

    print "[OK] TerrainSurface water queries integrated." > "/dev/stderr"
}
