
// PELAGOS GRASS GROUND MATERIAL V2

uniform int uGrassGroundEnabled;

float pgGrassHash(vec2 p)
{
    vec3 p3 = fract(
        vec3(p.xyx) * 0.1031
    );

    p3 += dot(
        p3,
        p3.yzx + 33.33
    );

    return fract(
        (p3.x + p3.y) * p3.z
    );
}

float pgGrassNoise(vec2 p)
{
    vec2 cell = floor(p);
    vec2 f = fract(p);

    f = f * f * (3.0 - 2.0 * f);

    float a = pgGrassHash(cell);
    float b = pgGrassHash(cell + vec2(1.0, 0.0));
    float c = pgGrassHash(cell + vec2(0.0, 1.0));
    float d = pgGrassHash(cell + vec2(1.0, 1.0));

    return mix(
        mix(a, b, f.x),
        mix(c, d, f.x),
        f.y
    );
}

vec3 pgGrassGround(
    vec3 original,
    vec3 world,
    vec3 normal,
    float cameraDistance)
{
    vec2 p = world.xz;

    vec2 pixelFootprint = fwidth(p);

    float footprint = max(
        pixelFootprint.x,
        pixelFootprint.y
    );

    float beach = smoothstep(
        1.15,
        3.40,
        world.y
    );

    float slope = smoothstep(
        0.78,
        0.965,
        normalize(normal).y
    );

    float localTemperature =
        uTemperature - world.y * 0.0065;

    float warmth = smoothstep(
        -8.0,
        5.0,
        localTemperature
    );

    float moisture = clamp(
        uHumidity,
        0.0,
        1.0
    );

    float growth =
        beach *
        slope *
        warmth *
        (0.10 + moisture * 0.90);

    if (growth < 0.002)
    {
        return original;
    }

    float broad = pgGrassNoise(
        p * 0.052 + vec2(17.0, 41.0)
    );

    vec2 rotated = vec2(
        p.x * 0.812 - p.y * 0.584,
        p.x * 0.584 + p.y * 0.812
    );

    float clusters = pgGrassNoise(
        rotated * 0.37 + vec2(12.0, 71.0)
    );

    float meadow = pgGrassNoise(
        p * 0.013 + vec2(4.0, 92.0)
    );

    float detailWeight =
        1.0 - smoothstep(
            0.035,
            0.17,
            footprint
        );

    float microWeight =
        1.0 - smoothstep(
            0.008,
            0.045,
            footprint
        );

    float detail = 0.5;
    float micro = 0.5;

    if (detailWeight > 0.001)
    {
        detail = pgGrassNoise(
            rotated * vec2(5.7, 11.1)
        );
    }

    if (microWeight > 0.001)
    {
        micro = pgGrassNoise(
            rotated * vec2(18.0, 39.0)
        );
    }

    float variation =
        (broad - 0.5) * 0.15 +
        (clusters - 0.5) * 0.13 +
        (meadow - 0.5) * 0.12 +
        (detail - 0.5) * 0.22 * detailWeight +
        (micro - 0.5) * 0.24 * microWeight;

    float dry = clamp(
        1.0 - moisture * 1.09,
        0.0,
        1.0
    );

    vec3 greenCover = vec3(
        0.322,
        0.404,
        0.218
    );

    vec3 dryCover = vec3(
        0.500,
        0.445,
        0.286
    );

    vec3 coverColor = mix(
        greenCover,
        dryCover,
        dry
    );

    float originalBrightness = dot(
        original,
        vec3(0.2126, 0.7152, 0.0722)
    );

    float coverBrightness = max(
        dot(
            coverColor,
            vec3(0.2126, 0.7152, 0.0722)
        ),
        0.01
    );

    float lighting = clamp(
        originalBrightness / coverBrightness,
        0.55,
        1.35
    );

    coverColor *= lighting;

    float middleCoverage = smoothstep(
        7.0,
        32.0,
        cameraDistance
    );

    float farCoverage = smoothstep(
        28.0,
        72.0,
        cameraDistance
    );

    float groundBlend =
        0.18 +
        middleCoverage * 0.12 +
        farCoverage * 0.14;

    float atmosphereProtection =
        1.0 - smoothstep(
            650.0,
            2200.0,
            cameraDistance
        );

    float influence =
        growth * atmosphereProtection;

    vec3 result = mix(
        original,
        coverColor,
        clamp(
            groundBlend * influence,
            0.0,
            0.48
        )
    );

    result *= 1.0 + variation * influence;

    return max(result, vec3(0.0));
}
