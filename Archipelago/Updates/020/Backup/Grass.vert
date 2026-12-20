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

const vec3 SUN = normalize(vec3(
    0.394,
    0.359,
    -0.846
));

const vec2 WIND = normalize(vec2(
    0.82,
    0.46
));

float hash11(float p)
{
    p = fract(p * 0.1031);
    p *= p + 33.33;
    p *= p + p;

    return fract(p);
}

void main()
{
    vec3 root = aRootHeight.xyz;

    float distanceToCamera = length(
        uCameraPosition - root
    );

    if (distanceToCamera >= 37.0)
    {
        vGrassColor = vec3(0.0);
        vLight = 0.0;
        vBladeHeight = 0.0;
        vDistance = distanceToCamera;

        gl_Position = vec4(
            2.0, 2.0, 2.0, 1.0
        );

        return;
    }

    float baseHeight = aRootHeight.w;

    float variation = aAppearance.x;
    float rotation = aAppearance.y;
    float dryness = aAppearance.z;
    float colorSeed = aAppearance.w;

    vec3 groundNormal = normalize(aSurface.xyz);

    float visibility =
        1.0 - smoothstep(
            25.0,
            37.0,
            distanceToCamera
        );

    int bladeIndex = gl_VertexID / 3;
    int corner = gl_VertexID % 3;

    float blade = float(bladeIndex);

    float randomA = hash11(
        variation * 71.23 +
        blade * 13.71
    );

    float randomB = hash11(
        variation * 97.15 +
        blade * 37.17
    );

    float angle =
        rotation +
        blade * 2.39996323 +
        randomA * 0.72;

    vec2 direction = vec2(
        cos(angle),
        sin(angle)
    );

    vec2 perpendicular = vec2(
        -direction.y,
        direction.x
    );

    float height =
        baseHeight *
        mix(0.65, 1.22, randomA) *
        visibility;

    float width =
        mix(0.010, 0.024, randomB) *
        visibility;

    float spread =
        0.025 + randomB * 0.095;

    vec2 rootOffset =
        direction * spread;

    root.xz += rootOffset;

    root.y -= dot(
        groundNormal.xz,
        rootOffset
    ) / max(groundNormal.y, 0.35);

    root.y -= 0.009;

    float windWave = sin(
        dot(root.xz, vec2(0.105, 0.073))
        - uTime * 1.42
    );

    float gust = sin(
        dot(root.xz, vec2(0.038, -0.052))
        - uTime * 0.76
    );

    float flutter = sin(
        uTime * 3.2 +
        root.x * 0.47 +
        root.z * 0.36 +
        variation * 5.0
    );

    float windStrength =
        0.145 +
        0.075 * windWave +
        0.065 * gust +
        0.026 * flutter;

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
        position.y += height;

        position.xz +=
            direction *
            height *
            mix(0.12, 0.52, randomB);

        position.xz +=
            WIND *
            windStrength *
            height;

        bladeHeight = 1.0;
    }

    vec3 moistColor = mix(
        vec3(0.065, 0.130, 0.029),
        vec3(0.185, 0.295, 0.069),
        colorSeed
    );

    vec3 dryColor = mix(
        vec3(0.220, 0.175, 0.064),
        vec3(0.440, 0.355, 0.130),
        colorSeed
    );

    vec3 grassColor = mix(
        moistColor,
        dryColor,
        dryness
    );

    grassColor *= mix(
        0.82,
        1.17,
        randomA
    );

    float sunlight = max(
        dot(groundNormal, SUN),
        0.0
    );

    float facing = abs(
        dot(direction, SUN.xz)
    );

    vGrassColor = grassColor;

    vLight =
        0.64 +
        sunlight * 0.62 +
        facing * 0.13;

    vBladeHeight = bladeHeight;

    vDistance = distanceToCamera;

    gl_Position =
        uProjection *
        uView *
        vec4(position, 1.0);
}
