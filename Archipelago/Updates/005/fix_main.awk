function insertFile(file, line) {
    while ((getline line < file) > 0) {
        print line
    }
    close(file)
}

NR == 1 {
    print "#include \"Game/World/Climate/Climate.hpp\""
}

{
    gsub(/v0\.0\.2-dev\.3/, "v0.0.2-dev.4")
    print
}

/std::uint32_t seed = 84729513u;/ {
    insertFile("Updates/005/climate_setup.txt")
    setup++
}

/soilTexture.bind\(4\);/ {
    insertFile("Updates/005/grass_setup.txt")
    materials++
}

/\+\+seed;/ {
    print "                            climate ="
    print "                                Archipelago::Climate::generate(seed);"
    print "                            climate.print();"
    regenerate++
}

/worldShader.setInt\("uHeightMap", 0\);/ {
    insertFile("Updates/005/climate_uniforms.txt")
    uniforms++
}

END {
    if (setup != 1 || materials != 1 || regenerate != 1 || uniforms != 1) {
        print "ERROR: Main integration failed" > "/dev/stderr"
        exit 1
    }

    print "[OK] Main integration completed" > "/dev/stderr"
}
