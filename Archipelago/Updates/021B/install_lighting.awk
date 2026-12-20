{
    if ($0 ~ /vec3 moistColor = mix[(]/)
    {
        while ((getline lighting < "Updates/021B/grass_lighting.glsl") > 0)
        {
            print lighting
        }

        close("Updates/021B/grass_lighting.glsl")

        replacing = 1
        changed++

        next
    }

    if (replacing)
    {
        next
    }

    print
}
END {
    if (changed != 1)
    {
        print "[ERROR] Grass lighting marker mismatch." > "/dev/stderr"
        exit 1
    }
}
