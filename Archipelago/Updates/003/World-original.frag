#version 450 core

in vec3 vWorldPosition;
in vec3 vNormal;
in vec3 vColor;

uniform vec3 uCameraPosition;
uniform vec3 uSkyColor;
uniform float uTime;
uniform int uOcean;

uniform sampler2D uHeightMap;

out vec4 FragColor;

const vec3 SUN = vec3(
    0.394,
    0.359,
    -0.846
);

float hash21(vec2 p)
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

float noise2(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);

    f = f * f * (3.0 - 2.0 * f);

    float a = hash21(i);
    float b = hash21(i + vec2(1.0, 0.0));
    float c = hash21(i + vec2(0.0, 1.0));
    float d = hash21(i + vec2(1.0, 1.0));

    return mix(
        mix(a, b, f.x),
        mix(c, d, f.x),
        f.y
    );
}

float fbm(vec2 p)
{
    float value = 0.0;
    float amplitude = 0.5;

    mat2 rotation = mat2(
        0.8, -0.6,
        0.6,  0.8
    );

    for (int i = 0; i < 5; ++i)
    {
        value += noise2(p) * amplitude;
        p = rotation * p * 2.03 + 7.13;
        amplitude *= 0.5;
    }

    return value;
}

vec3 atmosphere(vec3 direction)
{
    vec3 sunDirection = normalize(SUN);

    float elevation = clamp(
        direction.y,
        0.0,
        1.0
    );

    vec3 horizon = vec3(
        0.78,
        0.85,
        0.91
    );

    vec3 zenith = vec3(
        0.105,
        0.34,
        0.69
    );

    vec3 sky = mix(
        horizon,
        zenith,
        pow(elevation, 0.48)
    );

    float sunDot = clamp(
        dot(direction, sunDirection),
        0.0,
        1.0
    );

    sky += vec3(1.0, 0.76, 0.46)
        * pow(sunDot, 6.0)
        * 0.15;

    sky += vec3(1.0, 0.88, 0.67)
        * pow(sunDot, 120.0)
        * 0.45;

    sky += vec3(1.0, 0.95, 0.82)
        * pow(sunDot, 1500.0)
        * 0.7;

    float disk = smoothstep(
        0.99982,
        0.99993,
        sunDot
    );

    sky += vec3(
        1.0,
        0.97,
        0.90
    ) * disk * 2.0;

    return sky;
}

vec3 renderSky(vec3 direction)
{
    vec3 sky = atmosphere(direction);

    if (direction.y > 0.012)
    {
        vec2 cloudUV =
            direction.xz
            / (direction.y + 0.12);

        cloudUV *= 1.35;

        cloudUV += vec2(
            uTime * 0.006,
            uTime * 0.002
        );

        float density = fbm(cloudUV);

        float detail = fbm(
            cloudUV * 2.6 + 11.5
        );

        float clouds = smoothstep(
            0.49,
            0.72,
            density * 0.82 + detail * 0.26
        );

        clouds *= smoothstep(
            0.012,
            0.18,
            direction.y
        );

        vec3 cloudColor = mix(
            vec3(0.67, 0.73, 0.79),
            vec3(1.0, 0.98, 0.94),
            detail
        );

        sky = mix(
            sky,
            cloudColor,
            clouds * 0.85
        );
    }

    return sky;
}

vec3 renderOcean(
    vec3 world,
    vec3 normal,
    vec3 viewDirection
)
{
    vec2 uv = world.xz / 640.0 + 0.5;

    float floorHeight = -38.0;

    if (
        all(greaterThanEqual(uv, vec2(0.0)))
        &&
        all(lessThanEqual(uv, vec2(1.0)))
    )
    {
        vec2 dimensions = vec2(
            textureSize(uHeightMap, 0)
        );

        vec2 sampleUV =
            (uv * (dimensions - 1.0) + 0.5)
            / dimensions;

        floorHeight = textureLod(
            uHeightMap,
            sampleUV,
            0.0
        ).r;
    }

    float depth = max(
        world.y - floorHeight,
        0.0
    );

    float distanceToCamera =
        length(uCameraPosition - world);

    float detailFade =
        1.0 - smoothstep(
            30.0,
            650.0,
            distanceToCamera
        );

    vec2 p = world.xz;

    vec2 ripple;

    ripple.x =
        noise2(p * 0.33 + uTime * 0.24)
        + noise2(p * 0.91 - uTime * 0.41)
        - 1.0;

    ripple.y =
        noise2(p * 0.37 - uTime * 0.28)
        + noise2(p * 0.83 + uTime * 0.39)
        - 1.0;

    normal.xz += ripple
        * 0.075
        * detailFade;

    normal = normalize(normal);

    vec3 shoreColor =
        vec3(0.36, 0.72, 0.66);

    vec3 turquoise =
        vec3(0.045, 0.54, 0.55);

    vec3 mediumWater =
        vec3(0.015, 0.265, 0.37);

    vec3 deepWater =
        vec3(0.009, 0.105, 0.205);

    vec3 water = mix(
        shoreColor,
        turquoise,
        smoothstep(0.0, 3.0, depth)
    );

    water = mix(
        water,
        mediumWater,
        smoothstep(2.0, 14.0, depth)
    );

    water = mix(
        water,
        deepWater,
        smoothstep(11.0, 32.0, depth)
    );

    float facing = clamp(
        dot(normal, viewDirection),
        0.0,
        1.0
    );

    float fresnel =
        0.035
        + 0.965 * pow(
            1.0 - facing,
            5.0
        );

    vec3 reflection =
        reflect(-viewDirection, normal);

    vec3 skyReflection =
        atmosphere(reflection);

    water = mix(
        water,
        skyReflection,
        fresnel * 0.82
    );

    float sunSpecular = pow(
        max(
            dot(reflection, normalize(SUN)),
            0.0
        ),
        460.0
    );

    water += vec3(
        1.0, 0.91, 0.72
    ) * sunSpecular * 1.6;

    float foamNoise =
        noise2(p * 0.83 + uTime * 0.43);

    float foam =
        1.0 - smoothstep(
            0.1,
            0.85 + foamNoise * 0.65,
            depth
        );

    foam *= smoothstep(
        0.17,
        0.64,
        foamNoise
    );

    water = mix(
        water,
        vec3(0.91, 0.97, 0.95),
        foam * 0.82
    );

    return water;
}

vec3 renderTerrain(
    vec3 world,
    vec3 normal
)
{
    vec2 p = world.xz;

    float macro =
        fbm(p * 0.027);

    float medium =
        noise2(p * 0.32);

    float fine =
        noise2(p * 2.35);

    float distanceToCamera =
        length(uCameraPosition - world);

    float detailFade =
        1.0 - smoothstep(
            20.0,
            420.0,
            distanceToCamera
        );

    float materialNoise =
        macro * 0.65 + medium * 0.35;

    vec3 dryGrass =
        vec3(0.43, 0.44, 0.225);

    vec3 darkGrass =
        vec3(0.145, 0.255, 0.105);

    vec3 grass = mix(
        dryGrass,
        darkGrass,
        smoothstep(
            0.24,
            0.76,
            materialNoise
        )
    );

    vec3 sand =
        vec3(0.78, 0.685, 0.50);

    sand *= 0.89 + medium * 0.19;

    vec3 wetSand =
        vec3(0.47, 0.405, 0.31);

    sand = mix(
        wetSand,
        sand,
        smoothstep(0.0, 1.0, world.y)
    );

    float rockNoise = fbm(
        p * 0.14
        + world.y * 0.075
    );

    vec3 rock = mix(
        vec3(0.235, 0.225, 0.205),
        vec3(0.53, 0.50, 0.455),
        rockNoise
    );

    float beachLine =
        world.y
        + (macro - 0.5) * 2.7;

    vec3 base = mix(
        sand,
        grass,
        smoothstep(
            1.5,
            4.2,
            beachLine
        )
    );

    float slope =
        1.0 - normal.y;

    float rockMask = smoothstep(
        0.12,
        0.49,
        slope + (medium - 0.5) * 0.13
    );

    base = mix(base, rock, rockMask);

    base = mix(
        base,
        rock,
        smoothstep(64.0, 110.0, world.y)
    );

    base *=
        1.0
        + (fine - 0.5)
        * 0.24
        * detailFade;

    float diffuse = max(
        dot(normal, normalize(SUN)),
        0.0
    );

    vec3 ambient =
        vec3(0.39, 0.43, 0.49);

    vec3 sunlight =
        vec3(1.0, 0.91, 0.74);

    return base * (
        ambient
        + sunlight * diffuse * 1.10
    );
}

void main()
{
    if (uOcean == 2)
    {
        vec3 direction =
            normalize(vWorldPosition);

        FragColor = vec4(
            renderSky(direction),
            1.0
        );

        return;
    }

    vec3 normal = normalize(vNormal);

    vec3 direction = normalize(
        vWorldPosition - uCameraPosition
    );

    vec3 viewDirection = -direction;

    vec3 color;

    if (uOcean == 1)
    {
        color = renderOcean(
            vWorldPosition,
            normal,
            viewDirection
        );
    }
    else
    {
        color = renderTerrain(
            vWorldPosition,
            normal
        );
    }

    float distanceToCamera =
        length(
            uCameraPosition - vWorldPosition
        );

    float fog =
        1.0 - exp(
            -distanceToCamera
            * distanceToCamera
            * 0.00000115
        );

    vec3 fogColor =
        atmosphere(direction);

    color = mix(
        color,
        fogColor,
        clamp(fog, 0.0, 1.0)
    );

    FragColor = vec4(color, 1.0);
}
