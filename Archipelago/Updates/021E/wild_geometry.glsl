    // PELAGOS WILD VEGETATION V1

    if (species >= 5)
    {
        int triangle = id / 3;
        int corner = id % 3;

        vec3 up = vec3(0.0, 1.0, 0.0);

        vec3 naturalGreen =
            mix(
                vec3(0.108, 0.115, 0.029),
                vec3(0.042, 0.137, 0.032),
                tint
            );

        vec3 windOffset =
            plantOffset(
                1.0,
                height,
                rotation,
                phase,
                lean,
                root
            ) - up * height;

        if (species == 5)
        {
            // PROCEDURAL FERN

            int frond = triangle / 9;
            int part = triangle % 9;

            float branch = float(frond);

            float angle =
                rotation +
                branch * TAU * 0.25 +
                0.24 * sin(branch * 4.71 + phase);

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float size =
                height *
                (0.82 +
                 0.18 * sin(branch * 2.31 + phase));

            vec3 tip =
                root +
                radial * size * 0.82 +
                up * size * 0.78 +
                windOffset * 0.72;

            if (part == 0)
            {
                float thickness =
                    size * 0.013;

                if (corner == 0)
                    world = root - across * thickness;
                else if (corner == 1)
                    world = root + across * thickness;
                else
                    world = tip;

                color =
                    naturalGreen *
                    vec3(0.83, 0.94, 0.73);

                normal =
                    normalize(up - radial * 0.40);

                ambient = 0.75;
            }
            else
            {
                int leaflet = part - 1;

                int pairIndex = leaflet / 2;

                float side =
                    (leaflet % 2 == 0)
                    ? -1.0
                    : 1.0;

                float fraction =
                    0.25 +
                    float(pairIndex) * 0.185;

                vec3 joint =
                    mix(root, tip, fraction);

                float length =
                    size *
                    (0.34 - fraction * 0.18)
                    * leafScale;

                vec3 endPoint =
                    joint +
                    across * side * length +
                    radial * length * 0.55 +
                    up * length * 0.28;

                float width =
                    length * 0.29;

                if (corner == 0)
                    world =
                        joint - radial * width * 0.55;
                else if (corner == 1)
                    world =
                        joint + radial * width;
                else
                    world = endPoint;

                color =
                    naturalGreen *
                    mix(
                        vec3(0.64, 0.78, 0.69),
                        vec3(1.12, 1.19, 0.88),
                        fraction
                    );

                color *= 0.91 + colorSeed * 0.18;

                normal =
                    normalize(
                        up -
                        radial * 0.37 -
                        across * side * 0.20
                    );

                ambient =
                    0.72 + fraction * 0.25;
            }
        }
        else if (species == 6)
        {
            // TALL WILD HERBS

            int stem = triangle / 12;
            int part = triangle % 12;

            float stemIndex = float(stem);

            float angle =
                rotation +
                stemIndex * 2.39996323;

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float size =
                height *
                (0.84 +
                 0.16 *
                 sin(stemIndex * 5.17 + phase));

            vec3 tip =
                root +
                up * size +
                radial * size * 0.21 +
                windOffset;

            float stemWidth =
                size * 0.0065;

            if (part < 2)
            {
                int index =
                    part == 0
                    ? corner
                    : corner + 3;

                int quad = quadCorners[index];

                float side =
                    (quad == 0 || quad == 2)
                    ? -1.0
                    : 1.0;

                float fraction =
                    quad >= 2 ? 1.0 : 0.0;

                world =
                    mix(root, tip, fraction) +
                    across * side * stemWidth;

                color =
                    naturalGreen *
                    mix(0.65, 1.04, fraction);

                normal =
                    normalize(up - radial * 0.55);

                ambient = 0.78;
            }
            else
            {
                int leaf = (part - 2) / 2;
                int face = (part - 2) % 2;

                float index = float(leaf);

                float fraction =
                    0.22 + index * 0.145;

                float leafAngle =
                    angle +
                    index * 2.39996323;

                vec3 directionLeaf =
                    horizontal(leafAngle);

                vec3 sideLeaf =
                    horizontal(leafAngle + PI * 0.5);

                vec3 base =
                    mix(root, tip, fraction);

                float length =
                    size *
                    (0.31 - fraction * 0.15)
                    * leafScale;

                vec3 leafTip =
                    base +
                    directionLeaf * length +
                    up * length * 0.42;

                vec3 middle =
                    base +
                    directionLeaf * length * 0.47 +
                    up * length * 0.33;

                float width =
                    length * 0.24;

                vec3 left =
                    middle - sideLeaf * width;

                vec3 right =
                    middle + sideLeaf * width;

                if (face == 0)
                {
                    world =
                        corner == 0 ? base :
                        corner == 1 ? left :
                        leafTip;
                }
                else
                {
                    world =
                        corner == 0 ? base :
                        corner == 1 ? leafTip :
                        right;
                }

                color =
                    naturalGreen *
                    mix(0.82, 1.21, fraction);

                color *=
                    vec3(0.92, 1.03, 0.88);

                normal =
                    normalize(
                        up -
                        directionLeaf * 0.42
                    );

                ambient =
                    0.75 + fraction * 0.24;
            }
        }
        else if (species == 7)
        {
            // WILD SEED GRASSES

            int stem = triangle / 6;
            int part = triangle % 6;

            float index = float(stem);

            float angle =
                rotation +
                index * 2.39996323;

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float size =
                height *
                (0.76 +
                 0.24 *
                 sin(index * 3.71 + phase));

            vec3 tip =
                root +
                up * size +
                radial * size * 0.19 +
                windOffset * 1.18;

            vec3 middle =
                mix(root, tip, 0.77);

            if (part == 0)
            {
                float width =
                    size * 0.0043;

                world =
                    corner == 0
                    ? root - across * width
                    : corner == 1
                        ? root + across * width
                        : tip;

                color =
                    mix(
                        vec3(0.16, 0.124, 0.043),
                        vec3(0.074, 0.15, 0.033),
                        tint
                    );

                normal =
                    normalize(up - radial * 0.4);

                ambient = 0.89;
            }
            else if (part == 1)
            {
                vec3 base =
                    mix(root, tip, 0.35);

                float width =
                    size * 0.026;

                vec3 endPoint =
                    base +
                    radial * size * 0.32 +
                    up * size * 0.34;

                world =
                    corner == 0
                    ? base - across * width
                    : corner == 1
                        ? base + across * width
                        : endPoint;

                color =
                    naturalGreen *
                    vec3(1.20, 1.04, 0.86);

                normal =
                    normalize(up - radial * 0.58);

                ambient = 0.80;
            }
            else
            {
                float level =
                    float(part - 2);

                float side =
                    (part % 2 == 0)
                    ? -1.0
                    : 1.0;

                vec3 base =
                    mix(
                        middle,
                        tip,
                        level * 0.18
                    );

                vec3 endPoint =
                    base +
                    across * side * size * 0.034 +
                    up * size * 0.095;

                float width =
                    size * 0.011;

                world =
                    corner == 0
                    ? base - radial * width
                    : corner == 1
                        ? base + radial * width
                        : endPoint;

                color =
                    mix(
                        vec3(0.225, 0.163, 0.061),
                        vec3(0.46, 0.373, 0.156),
                        colorSeed
                    );

                color =
                    mix(
                        color,
                        vec3(0.153, 0.201, 0.061),
                        tint * 0.51
                    );

                normal =
                    normalize(
                        up +
                        across * side * 0.31
                    );

                ambient = 0.98;
            }
        }
        else
        {
            // LOW PROCEDURAL SHRUBS

            int branch = triangle / 6;
            int part = triangle % 6;

            float index = float(branch);

            float angle =
                rotation +
                index * 2.39996323 +
                0.18 * sin(phase + index);

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float variation =
                0.5 +
                0.5 * sin(index * 4.87 + phase);

            float branchHeight =
                height *
                (0.58 + variation * 0.41);

            float spread =
                height *
                (0.35 + 0.28 * (1.0 - variation))
                * flowerScale;

            vec3 tip =
                root +
                radial * spread +
                up * branchHeight +
                windOffset * 0.34;

            if (part == 0)
            {
                float thickness =
                    height * 0.018;

                world =
                    corner == 0
                    ? root - across * thickness
                    : corner == 1
                        ? root + across * thickness
                        : tip;

                color =
                    mix(
                        vec3(0.047, 0.028, 0.013),
                        vec3(0.115, 0.079, 0.039),
                        colorSeed
                    );

                normal =
                    normalize(up - radial * 0.45);

                ambient = 0.63;
            }
            else
            {
                float leafIndex =
                    float(part - 1);

                float fraction =
                    0.37 + leafIndex * 0.145;

                float leafAngle =
                    angle +
                    leafIndex * 2.39996323;

                vec3 leafDirection =
                    horizontal(leafAngle);

                vec3 leafAcross =
                    horizontal(leafAngle + PI * 0.5);

                vec3 base =
                    mix(root, tip, fraction);

                float leafLength =
                    height *
                    (0.23 + variation * 0.11)
                    * leafScale;

                float leafWidth =
                    leafLength * 0.59;

                vec3 middle =
                    base +
                    leafDirection * leafLength * 0.36 +
                    up * leafLength * 0.15;

                vec3 point =
                    base +
                    leafDirection * leafLength +
                    up * leafLength * 0.37 +
                    windOffset * 0.11;

                if (corner == 0)
                    world =
                        middle -
                        leafAcross * leafWidth;
                else if (corner == 1)
                    world =
                        middle +
                        leafAcross * leafWidth;
                else
                    world = point;

                vec3 shrubGreen =
                    mix(
                        vec3(0.071, 0.091, 0.025),
                        vec3(0.028, 0.108, 0.032),
                        tint
                    );

                color =
                    shrubGreen *
                    (0.83 + colorSeed * 0.33);

                color *=
                    mix(0.72, 1.23, fraction);

                color *=
                    vec3(
                        0.97 + variation * 0.09,
                        1.0,
                        0.92
                    );

                normal =
                    normalize(
                        up -
                        leafDirection * 0.54 +
                        radial * 0.17
                    );

                ambient =
                    0.63 + fraction * 0.31;
            }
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

