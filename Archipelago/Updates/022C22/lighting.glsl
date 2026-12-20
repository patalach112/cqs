
    // PELAGOS NATURAL GRASS LIGHTING V4

    float fieldVariation = clamp(
        habitat * 0.74 +
        colorSeed * 0.18 +
        randomA * 0.08,
        0.0,
        1.0
    );

    float naturalColor = clamp(
        fieldVariation * 0.76 +
        randomB * 0.16 +
        variation * 0.08,
        0.0,
        1.0
    );

    vec3 moistColor = mix(
        vec3(0.062, 0.108, 0.035),
        vec3(0.184, 0.265, 0.091),
        naturalColor
    );

    vec3 dryColor = mix(
        vec3(0.171, 0.129, 0.053),
        vec3(0.349, 0.277, 0.116),
        naturalColor
    );

    float localDryness = clamp(
        dryness +
        (0.5 - habitat) * 0.19 +
        (randomD - 0.5) * 0.075,
        0.0,
        1.0
    );

    vec3 grassColor = mix(
        moistColor,
        dryColor,
        localDryness
    );

    grassColor *= mix(
        0.87,
        1.12,
        randomA
    );

    if (microGrass)
    {
        grassColor *= vec3(
            0.92,
            0.95,
            0.90
        );
    }
    else if (mediumGrass)
    {
        grassColor *= vec3(
            0.98,
            1.00,
            0.96
        );
    }

    float sunlight = max(
        dot(groundNormal, GRASS_SUN),
        0.0
    );

    float facing = abs(
        dot(direction, GRASS_SUN.xz)
    );

    float ambientLight = mix(
        0.70,
        0.83,
        fieldVariation
    );

    float tipTransmission =
        bladeHeight *
        (0.055 + sunlight * 0.115);

    vGrassColor = grassColor;

    vLight =
        ambientLight +
        sunlight * 0.53 +
        facing * 0.048 +
        tipTransmission;

