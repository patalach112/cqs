    // PELAGOS NATURAL GRASS LIGHTING V3

    float fieldVariation =
        0.50 +
        sin(root.x * 0.087 + root.z * 0.043) * 0.19 +
        sin(root.z * 0.156 - root.x * 0.054) * 0.15 +
        sin(root.x * 0.325 + root.z * 0.268) * 0.08;

    fieldVariation = clamp(
        fieldVariation,
        0.0,
        1.0
    );

    float naturalColor = clamp(
        fieldVariation * 0.65 +
        colorSeed * 0.25 +
        randomA * 0.10,
        0.0,
        1.0
    );

    vec3 moistColor = mix(
        vec3(0.092, 0.139, 0.049),
        vec3(0.173, 0.241, 0.088),
        naturalColor
    );

    vec3 dryColor = mix(
        vec3(0.199, 0.160, 0.078),
        vec3(0.345, 0.276, 0.120),
        naturalColor
    );

    vec3 grassColor = mix(
        moistColor,
        dryColor,
        dryness
    );

    grassColor *= mix(
        0.94,
        1.065,
        randomA
    );

    if (microGrass)
    {
        grassColor *= vec3(
            0.97,
            0.98,
            0.96
        );
    }
    else if (mediumGrass)
    {
        grassColor *= vec3(
            0.99,
            1.0,
            0.98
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
        0.77,
        0.84,
        fieldVariation
    );

    vGrassColor = grassColor;

    vLight =
        ambientLight +
        sunlight * 0.46 +
        facing * 0.045;

    vBladeHeight = bladeHeight;
    vDistance = distanceToCamera;

    gl_Position =
        uProjection *
        uView *
        vec4(position, 1.0);
}
