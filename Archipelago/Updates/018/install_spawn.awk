BEGIN {
    checks = 0
}

{
    print

    if ($0 ~ /surface\.heightAt\(x, z\);/) {
        print ""
        print "                if (surface.waterAt(x, z).present)"
        print "                    continue;"
        checks++
    }
}

END {
    print "[CHECK] Spawn water checks: " checks > "/dev/stderr"

    if (checks != 2) {
        print "[ERROR] Spawn protection markers failed." > "/dev/stderr"
        exit 1
    }
}
