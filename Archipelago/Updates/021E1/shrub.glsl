            // PELAGOS SHRUB REALISM V2

            const int branches = 8;
            const int twigsPerBranch = 4;
            const int leavesPerTwig = 7;

            const int mainVertices = 12;
            const int leafVertices = 24;

            const int twigVertices =
                6 + leavesPerTwig * leafVertices;

            const int branchVertices =
                mainVertices +
                twigsPerBranch * twigVertices;

            int branch = id / branchVertices;
            int section = id % branchVertices;

            float branchIndex = float(branch);

            float branchRandom =
                fract(
                    sin(
                        branchIndex * 73.197 +
                        phase * 13.71 +
                        colorSeed * 31.81
                    ) * 4375.312
                );

            float angle =
                rotation +
                branchIndex * 2.39996323 +
                (branchRandom - 0.5) * 0.68;

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float branchHeight =
                height *
                mix(0.52, 0.92, branchRandom);

            float branchSpread =
                height *
                mix(0.53, 0.21, branchRandom)
                * flowerScale;

            vec3 branchRoot =
                root +
                radial * height * 0.028;

            vec3 branchTip =
                root +
                radial * branchSpread +
                up * branchHeight +
                windOffset * 0.38;

            vec3 bark =
                mix(
                    vec3(0.044, 0.026, 0.012),
                    vec3(0.115, 0.072, 0.032),
                    branchRandom
                );

            vec3 branchDirection =
                normalize(branchTip - branchRoot);

            if (section < mainVertices)
            {
                int plane = section / 6;

                int index =
                    quadCorners[section % 6];

                float fraction =
                    index >= 2 ? 1.0 : 0.0;

                float side =
                    (index == 0 || index == 2)
                    ? -1.0
                    : 1.0;

                vec3 axis =
                    plane == 0
                    ? across
                    : normalize(
                        cross(branchDirection, across)
                    );

                float thickness =
                    height *
                    mix(0.012, 0.0038, fraction);

                world =
                    mix(
                        branchRoot,
                        branchTip,
                        fraction
                    ) +
                    axis * thickness * side;

                color =
                    bark *
                    mix(0.68, 1.03, fraction);

                normal =
                    normalize(
                        cross(
                            branchDirection,
                            axis
                        )
                    );

                ambient =
                    mix(0.57, 0.83, fraction);
            }
            else
            {
                int local =
                    section - mainVertices;

                int twig =
                    local / twigVertices;

                int twigPart =
                    local % twigVertices;

                float twigIndex = float(twig);

                float twigRandom =
                    fract(
                        sin(
                            branchIndex * 41.73 +
                            twigIndex * 31.15 +
                            phase * 16.37
                        ) * 8319.351
                    );

                float attachment =
                    0.27 +
                    twigIndex * 0.23;

                vec3 twigRoot =
                    mix(
                        branchRoot,
                        branchTip,
                        attachment
                    );

                float side =
                    (twig % 2 == 0)
                    ? -1.0
                    : 1.0;

                float twigAngle =
                    angle +
                    side *
                    mix(0.49, 1.27, twigRandom);

                vec3 twigRadial =
                    horizontal(twigAngle);

                vec3 twigAcross =
                    horizontal(
                        twigAngle + PI * 0.5
                    );

                float twigLength =
                    height *
                    mix(0.24, 0.43, twigRandom)
                    * flowerScale;

                float twigRise =
                    mix(0.28, 0.67, twigRandom);

                vec3 twigTip =
                    twigRoot +
                    twigRadial * twigLength +
                    up * twigLength * twigRise +
                    windOffset *
                    (0.045 + attachment * 0.085);

                if (twigPart < 6)
                {
                    int index =
                        quadCorners[twigPart];

                    float fraction =
                        index >= 2 ? 1.0 : 0.0;

                    float twigSide =
                        (index == 0 || index == 2)
                        ? -1.0
                        : 1.0;

                    float thickness =
                        height *
                        mix(0.0045, 0.0016, fraction);

                    world =
                        mix(
                            twigRoot,
                            twigTip,
                            fraction
                        ) +
                        twigAcross *
                        twigSide *
                        thickness;

                    color =
                        mix(
                            bark,
                            vec3(0.079, 0.102, 0.029),
                            fraction * 0.68
                        );

                    normal =
                        normalize(
                            up - twigRadial * 0.37
                        );

                    ambient =
                        0.68 + fraction * 0.18;
                }
                else
                {
                    // PROCEDURAL LEAF BLADE V2

                    int leafLocal = twigPart - 6;

                    int leaf =
                        leafLocal / leafVertices;

                    int leafVertex =
                        leafLocal % leafVertices;

                    int triangle =
                        leafVertex / 3;

                    int triangleCorner =
                        leafVertex % 3;

                    float leafIndex = float(leaf);

                    float leafRandom =
                        fract(
                            sin(
                                branchIndex * 31.73 +
                                twigIndex * 53.29 +
                                leafIndex * 19.81 +
                                phase * 7.17
                            ) * 15473.47
                        );

                    float leafFraction =
                        leaf == 6
                        ? 1.0
                        : 0.31 +
                          float(leaf / 2) * 0.245;

                    float leafSide =
                        (leaf % 2 == 0)
                        ? -1.0
                        : 1.0;

                    vec3 leafBase =
                        mix(
                            twigRoot,
                            twigTip,
                            leafFraction
                        );

                    float leafAngle =
                        twigAngle +
                        (
                            leaf == 6
                            ? 0.0
                            : leafSide *
                              mix(0.65, 1.34, leafRandom)
                        );

                    vec3 leafForward =
                        horizontal(leafAngle);

                    vec3 leafAcross =
                        horizontal(
                            leafAngle + PI * 0.5
                        );

                    float leafLength =
                        height *
                        mix(0.095, 0.175, leafRandom)
                        * leafScale;

                    float leafWidth =
                        leafLength *
                        mix(
                            0.245,
                            0.365,
                            branchRandom
                        );

                    float leafTilt =
                        mix(-0.36, 0.47, leafRandom);

                    leafForward =
                        normalize(
                            leafForward +
                            up * leafTilt
                        );

                    vec3 leafNormal =
                        normalize(
                            cross(
                                leafAcross,
                                leafForward
                            )
                        );

                    if (leafNormal.y < 0.0)
                        leafNormal = -leafNormal;

                    float roll =
                        (twigRandom - 0.5) * 0.74;

                    leafAcross =
                        normalize(
                            leafAcross +
                            leafNormal * roll
                        );

                    leafNormal =
                        normalize(
                            cross(
                                leafAcross,
                                leafForward
                            )
                        );

                    if (leafNormal.y < 0.0)
                        leafNormal = -leafNormal;

                    vec2 outline[8] = vec2[8](
                        vec2(0.00,  0.00),
                        vec2(0.23, -0.73),
                        vec2(0.50, -1.00),
                        vec2(0.78, -0.66),
                        vec2(1.00,  0.00),
                        vec2(0.78,  0.66),
                        vec2(0.50,  1.00),
                        vec2(0.23,  0.73)
                    );

                    vec2 uv;

                    if (triangleCorner == 0)
                    {
                        uv = vec2(0.47, 0.0);
                    }
                    else
                    {
                        int index =
                            (
                                triangle +
                                triangleCorner - 1
                            ) % 8;

                        uv = outline[index];
                    }

                    float along = uv.x;
                    float lateral = uv.y;

                    float bend =
                        sin(along * PI) *
                        leafLength * 0.105;

                    float droop =
                        along * along *
                        leafLength *
                        mix(0.06, 0.27, twigRandom);

                    float fold =
                        abs(lateral) *
                        leafLength * 0.075;

                    float leafFlutter =
                        sin(
                            uTime * 2.35 +
                            phase +
                            leafIndex * 1.73 +
                            branchIndex * 0.81
                        ) *
                        leafLength *
                        0.027 *
                        along;

                    world =
                        leafBase +
                        leafForward *
                        leafLength * along +
                        leafAcross *
                        leafWidth * lateral +
                        leafNormal *
                        (bend - fold + leafFlutter) -
                        up * droop;

                    normal =
                        normalize(
                            leafNormal +
                            leafAcross *
                            lateral * 0.23 +
                            leafForward *
                            (along - 0.45) * 0.32
                        );

                    vec3 matureGreen =
                        mix(
                            vec3(0.054, 0.086, 0.021),
                            vec3(0.032, 0.105, 0.028),
                            tint
                        );

                    vec3 newGreen =
                        mix(
                            vec3(0.126, 0.168, 0.039),
                            vec3(0.085, 0.171, 0.041),
                            tint
                        );

                    float maturity =
                        clamp(
                            attachment * 0.43 +
                            leafFraction * 0.22 +
                            leafRandom * 0.35,
                            0.0,
                            1.0
                        );

                    color =
                        mix(
                            matureGreen,
                            newGreen,
                            maturity
                        );

                    color *=
                        0.86 +
                        colorSeed * 0.18 +
                        leafRandom * 0.14;

                    color *=
                        mix(
                            0.83,
                            1.06,
                            along
                        );

                    ambient =
                        clamp(
                            0.68 +
                            attachment * 0.18 +
                            leafFraction * 0.11 +
                            leafRandom * 0.055,
                            0.0,
                            1.0
                        );

                    vLeafUV = vec3(
                        along,
                        lateral,
                        1.0
                    );
                }
            }
