    // PELAGOS PROCEDURAL CLOVER V1

    if (species == 4)
    {
        if (id >= 96)
        {
            gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
            vColor = vec3(0.0);
            vNormal = vec3(0.0, 1.0, 0.0);
            vAmbient = 0.0;
            vDistance = distanceToCamera;
            return;
        }

        int stemIndex =
            id < 24
            ? id / 6
            : (id - 24) / 18;

        float stemAngle =
            rotation +
            float(stemIndex) * 2.39996323;

        float stemFraction =
            0.67 +
            0.29 *
            (0.5 + 0.5 *
                sin(
                    float(stemIndex) * 3.17 +
                    phase
                )
            );

        vec3 outward =
            horizontal(stemAngle);

        vec3 joint =
            root +
            plantOffset(
                stemFraction,
                height,
                rotation,
                phase,
                lean,
                root
            ) +
            outward * height * 0.46;

        vec3 cloverGreen =
            mix(
                vec3(0.031, 0.082, 0.018),
                vec3(0.096, 0.202, 0.048),
                tint
            );

        if (id < 24)
        {
            int corner =
                quadCorners[id % 6];

            float side =
                (corner == 0 || corner == 2)
                ? -1.0
                : 1.0;

            float fraction =
                corner >= 2 ? 1.0 : 0.0;

            vec3 across =
                horizontal(stemAngle + PI * 0.5);

            float thickness =
                0.00135 * visibility;

            world =
                mix(root, joint, fraction)
                + across * side * thickness;

            color =
                cloverGreen *
                mix(0.68, 0.98, fraction);

            normal =
                normalize(
                    vec3(0.0, 1.0, 0.0)
                    - outward * 0.24
                );

            ambient =
                mix(0.68, 0.94, fraction);
        }
        else
        {
            int local = id - 24;

            int leaflet =
                (local % 18) / 6;

            int corner = local % 6;

            float angle =
                stemAngle +
                float(leaflet) * TAU / 3.0;

            vec3 radial =
                horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float leafLength =
                height *
                0.255 *
                leafScale;

            float leafWidth =
                leafLength * 0.49;

            vec3 base = joint;

            vec3 middle =
                base +
                radial * leafLength * 0.57 +
                vec3(
                    0.0,
                    leafLength * 0.20,
                    0.0
                );

            vec3 tip =
                base +
                radial * leafLength +
                vec3(
                    0.0,
                    leafLength * 0.12,
                    0.0
                );

            vec3 left =
                middle - across * leafWidth;

            vec3 right =
                middle + across * leafWidth;

            if (corner == 0 || corner == 3)
                world = base;
            else if (corner == 1)
                world = left;
            else if (corner == 2 || corner == 4)
                world = tip;
            else
                world = right;

            float variation =
                0.91 +
                0.13 * sin(
                    float(leaflet) * 3.41 +
                    float(stemIndex) +
                    phase
                );

            color =
                cloverGreen * variation;

            if (corner == 1 || corner == 5)
                color *= vec3(1.16, 1.13, 1.08);

            normal =
                normalize(
                    vec3(0.0, 1.0, 0.0)
                    - radial * 0.16
                );

            ambient =
                0.87 + stemFraction * 0.12;
        }

        vColor = color;
        vNormal = normal;
        vAmbient = ambient;
        vDistance = distanceToCamera;

        gl_Position =
            uProjection *
            uView *
            vec4(world, 1.0);

        return;
    }

