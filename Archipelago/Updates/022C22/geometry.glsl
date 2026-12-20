
    // PELAGOS NATURAL GRASS GEOMETRY V4

    uint instanceSeed = pgGrassHash(
        floatBitsToUint(aAppearance.x) ^
        pgGrassHash(floatBitsToUint(aAppearance.w))
    );

    vec2 rootOffset = pgGrassDistribution(
        instanceSeed,
        bladeIndex,
        microGrass,
        mediumGrass
    );

    float height;
    float width;
    float bend;
    float windResponse;

    float growth = clamp(
        aRootHeight.w / 0.30,
        0.52,
        1.30
    );

    float habitat = clamp(
        aSurface.w,
        0.0,
        1.0
    );

    float localGrowth = mix(
        0.82,
        1.15,
        habitat
    );

    if (microGrass)
    {
        height =
            mix(0.032, 0.108, randomA)
            * growth
            * localGrowth;

        width =
            mix(0.0032, 0.0061, randomB);

        bend =
            mix(0.14, 0.68, randomC);

        windResponse = 0.43;
    }
    else if (mediumGrass)
    {
        height =
            mix(0.075, 0.210, randomA)
            * growth
            * localGrowth;

        width =
            mix(0.0040, 0.0078, randomB);

        bend =
            mix(0.15, 0.62, randomC);

        windResponse = 0.79;
    }
    else
    {
        height =
            aRootHeight.w
            * mix(0.58, 1.06, randomA);

        width =
            mix(0.0052, 0.0092, randomB);

        bend =
            mix(0.12, 0.55, randomC);

        windResponse = 1.0;
    }

    height *= mix(
        0.90,
        1.10,
        randomD
    );

