BEGIN {
    variants = 0
    sphere = 0
    sphereFound = 0
    lower = 0
    upper = 0
    version = 0
}

{
    variants += gsub(/Plant variants: 5/, "Plant variants: 9")

    version += gsub(/MEADOW SYSTEM V2/, "MEADOW SYSTEM V2.1")

    if ($0 ~ /frustum\.intersectsSphere\(/)
        sphereFound = 1

    if (sphereFound && $0 ~ /^[[:space:]]*1\.0f\)\)/) {
        sub(/1\.0f/, "2.60f")
        sphere++
        sphereFound = 0
    }

    if ($0 ~ /0\.70f, 0\.12f, 0\.70f/) {
        sub(/0\.70f, 0\.12f, 0\.70f/, "2.30f, 0.20f, 2.30f")
        lower++
    }

    if ($0 ~ /^[[:space:]]*0\.70f,$/) {
        sub(/0\.70f/, "2.30f")
        upper++
    }

    if ($0 ~ /^[[:space:]]*0\.70f[[:space:]]*$/) {
        sub(/0\.70f/, "2.30f")
        upper++
    }

    gsub(/plant\.rootHeight\.w \+ 0\.25f/, "plant.rootHeight.w + 0.55f")

    print
}

END {
    if (variants != 1 || sphere != 1 || lower != 1 || upper != 2 || version != 1) {
        print "[ERROR] MeadowRenderer bounds integration failed." > "/dev/stderr"
        print "variants=" variants " sphere=" sphere " lower=" lower " upper=" upper " version=" version > "/dev/stderr"
        exit 1
    }
}
