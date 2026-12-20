BEGIN {
    print "#include \"Game/World/Generation/WorldSeed.hpp\""
}

{
    if ($0 ~ /std::uint32_t seed[[:space:]]*=/)
    {
        if ($0 ~ /84729513/)
        {
            print "        std::uint32_t seed ="
            print "            Archipelago::WorldSeed::initial();"

            initial++
            next
        }
    }

    if ($0 ~ /\+\+seed;/)
    {
        print "                            seed ="
        print "                                Archipelago::WorldSeed::next(seed);"

        reload++
        next
    }

    gsub(/dev\.7C/, "dev.7D")

    print
}

END {
    if (initial != 1 || reload != 1)
    {
        print "[ERROR] Seed patch markers failed." > "/dev/stderr"
        print "Initial: " initial > "/dev/stderr"
        print "Reload: " reload > "/dev/stderr"
        exit 1
    }
}
