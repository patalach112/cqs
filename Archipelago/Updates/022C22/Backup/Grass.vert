#version 450 core

layout(location = 0) in vec4 aRootHeight;
layout(location = 1) in vec4 aAppearance;
layout(location = 2) in vec4 aSurface;

uniform mat4 uView;
uniform mat4 uProjection;

uniform vec3 uCameraPosition;
uniform float uTime;

out vec3 vGrassColor;
out float vLight;
out float vBladeHeight;
out float vDistance;

const vec3 GRASS_SUN = normalize(
    vec3(0.394, 0.359, -0.846)
);

const vec2 GRASS_WIND = normalize(
    vec2(0.82, 0.46)
);

float grassHash(float p)
{
    p = fract(p * 0.1031);
    p *= p + 33.33;
    p *= p + p;

    return fract(p);
}

void rejectGrass()
{
    vGrassColor = vec3(0.0);
    vLight = 0.0;
    vBladeHeight = 0.0;
    vDistance = 1000.0;

    gl_Position = vec4(
        2.0, 2.0, 2.0, 1.0
    );
}

void main()
{
    int bladeIndex = gl_VertexID / 3;
    int corner = gl_VertexID % 3;

    bool microGrass = bladeIndex >= 25;
    bool mediumGrass =
        bladeIndex >= 5 && bladeIndex < 25;

    vec3 root = aRootHeight.xyz;

    float distanceToCamera = length(
        uCameraPosition - root
    );

    float fadeStart = 48.0;
    float fadeEnd = 70.0;

    if (microGrass)
    {
        fadeStart = 7.0;
        fadeEnd = 13.0;
    }
    else if (mediumGrass)
    {
        fadeStart = 23.0;
        fadeEnd = 35.0;
    }

    if (distanceToCamera >= fadeEnd)
    {
        rejectGrass();
        return;
    }

    float visibility = 1.0 - smoothstep(
        fadeStart,
        fadeEnd,
        distanceToCamera
    );

    float variation = aAppearance.x;
    float rotation = aAppearance.y;
    float dryness = aAppearance.z;
    float colorSeed = aAppearance.w;

    vec3 groundNormal = normalize(aSurface.xyz);

    float blade = float(bladeIndex);

    float randomA = grassHash(
        variation * 91.17 + blade * 13.71
    );

    float randomB = grassHash(
        variation * 131.21 + blade * 37.17
    );

    float randomC = grassHash(
        variation * 71.43 + blade * 19.83
    );

    float randomD = grassHash(
        variation * 52.79 + blade * 43.51
    );

    float angle =
        rotation +
        blade * 2.39996323 +
        randomA * 2.05;

    vec2 direction = vec2(
        cos(angle),
        sin(angle)
    );

    vec2 perpendicular = vec2(
        -direction.y,
        direction.x
    );

    vec2 rootOffset = vec2(0.0);

    float height;
    float width;
    float bend;
    float windResponse;

    float growth = clamp(
        aRootHeight.w / 0.30,
        0.60,
        1.18
    );

    if (microGrass)
    {
        int index = bladeIndex - 25;

        int gx = index % 10;
        int gz = index / 10;

        vec2 grid = vec2(
            float(gx),
            float(gz)
        );

        vec2 groundCell =
            floor(root.xz / 0.4) * 0.4;

        vec2 target =
            groundCell +
            (grid + vec2(randomC, randomD)) * 0.04;

        rootOffset = target - root.xz;

        height =
            mix(0.035, 0.090, randomA) * growth;

        width =
            mix(0.0030, 0.0056, randomB);

        bend =
            mix(0.12, 0.60, randomC);

        windResponse = 0.48;
    }
    else if (mediumGrass)
    {
        int index = bladeIndex - 5;

        int gx = index % 5;
        int gz = index / 5;

        vec2 grid = vec2(
            float(gx),
            float(gz)
        );

        vec2 groundCell =
            floor(root.xz / 0.4) * 0.4;

        vec2 target =
            groundCell +
            (grid + vec2(randomC, randomD)) *
            vec2(0.08, 0.10);

        rootOffset = target - root.xz;

        height =
            mix(0.080, 0.190, randomA) * growth;

        width =
            mix(0.0042, 0.0074, randomB);

        bend =
            mix(0.16, 0.58, randomC);

        windResponse = 0.82;
    }
    else
    {
        rootOffset =
            direction *
            mix(0.018, 0.145, randomC);

        height =
            aRootHeight.w *
            mix(0.60, 0.98, randomA);

        width =
            mix(0.0055, 0.0095, randomB);

        bend =
            mix(0.12, 0.48, randomC);

        windResponse = 1.0;
    }

    root.xz += rootOffset;

    root.y -= dot(
        groundNormal.xz,
        rootOffset
    ) / max(groundNormal.y, 0.35);

    root.y -= microGrass ? 0.0025 : 0.005;

    height *= visibility;
    width *= visibility;

    if (!microGrass)
    {
        width *= 1.0 + 0.78 *
            smoothstep(
                12.0,
                45.0,
                distanceToCamera
            );
    }

    vec3 position = root;

    float bladeHeight = 0.0;

    if (corner == 0)
    {
        position.xz -=
            perpendicular * width;
    }
    else if (corner == 1)
    {
        position.xz +=
            perpendicular * width;
    }
    else
    {
        float windWave = sin(
            dot(root.xz, vec2(0.115, 0.076))
            - uTime * 1.48
        );

        float gust = sin(
            dot(root.xz, vec2(0.041, -0.058))
            - uTime * 0.83
        );

        float flutter = sin(
            uTime * 3.35 +
            root.x * 0.43 +
            root.z * 0.33 +
            variation * 4.0
        );

        float windStrength =
            0.095 +
            windWave * 0.065 +
            gust * 0.055 +
            flutter * 0.018;

        position.y += height;

        position.xz +=
            direction *
            height *
            bend;

        position.xz +=
            GRASS_WIND *
            windStrength *
            height *
            windResponse;

        bladeHeight = 1.0;
    }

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
