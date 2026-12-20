BEGIN {
    methods = 0
    members = 0
}

{
    if ($0 ~ /void[[:space:]]+drawVisible[[:space:]]*[(]/) {
        print "        // PELAGOS SHADOW CASTER VISIBILITY V1"
        print "        std::uint32_t drawShadowCasters("
        print "            const Pelagos::Frustum& lightFrustum,"
        print "            const glm::vec3& camera)"
        print "        {"
        print "            shadowVisibility.prepare("
        print "                chunkGrid,"
        print "                lightFrustum,"
        print "                true,"
        print "                false,"
        print "                camera,"
        print "                1.0f,"
        print "                false"
        print "            );"
        print ""
        print "            shadowVisibility.draw(vao);"
        print ""
        print "            return shadowVisibility.submittedTriangles();"
        print "        }"
        print ""

        methods++
    }

    print

    if ($0 ~ /ChunkVisibility[[:space:]]+visibility[[:space:]]*;/) {
        print "        ChunkVisibility shadowVisibility;"
        members++
    }
}

END {
    print "[TERRAIN] Shadow draw methods: " methods > "/dev/stderr"
    print "[TERRAIN] Shadow visibility objects: " members > "/dev/stderr"

    if (methods != 1 || members != 1) {
        print "[ERROR] Terrain integration markers failed." > "/dev/stderr"
        exit 1
    }
}
