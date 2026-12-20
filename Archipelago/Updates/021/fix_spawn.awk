{
    lines[NR] = $0
}
END {
    for (i = 1; i <= NR; ++i)
    {
        if (lines[i] ~ /^[[:space:]]*if[[:space:]]*[(]surface[.]waterAt[(]x, z[)][.]present[)][[:space:]]*$/ && lines[i+1] ~ /^[[:space:]]*continue[[:space:]]*;/)
        {
            indent = ""

            for (j = i - 1; j >= 1 && j >= i - 8; --j)
            {
                if (lines[j] ~ /^[[:space:]]*const[[:space:]]+float[[:space:]]+h[[:space:]]*=/)
                {
                    indent = lines[j]
                    sub(/[^[:space:]].*$/, "", indent)
                    break
                }
            }

            if (indent == "")
            {
                for (j = i + 2; j <= NR && j <= i + 8; ++j)
                {
                    if (lines[j] ~ /^[[:space:]]*if[[:space:]]*[(]h[[:space:]]*</)
                    {
                        indent = lines[j]
                        sub(/[^[:space:]].*$/, "", indent)
                        break
                    }
                }
            }

            if (indent == "")
            {
                print "[ERROR] Cannot determine spawn indentation." > "/dev/stderr"
                exit 1
            }

            print indent "if (surface.waterAt(x, z).present)"
            print indent "{"
            print indent "    continue;"
            print indent "}"

            ++i
            ++changed

            continue
        }

        print lines[i]
    }

    if (changed < 1)
    {
        print "[ERROR] Spawn water conditions not found." > "/dev/stderr"
        exit 1
    }

    print "[SPAWN] Updated conditions: " changed > "/dev/stderr"
}
