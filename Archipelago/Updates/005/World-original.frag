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
    vec2 uv = world.xz / 2560.0 + 0.5;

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

float sampleLandHeight(vec2 p)
{
    vec2 dimensions = vec2(
        textureSize(uHeightMap, 0)
    );

    vec2 uv = p / 2560.0 + 0.5;

    uv = (
        uv * (dimensions - 1.0) + 0.5
    ) / dimensions;

    return textureLod(
        uHeightMap,
        uv,
        0.0
    ).r;
}

float terrainOcclusion(vec3 world)
{
    vec2 p = world.xz;

    float h = world.y;

    float occlusion = 0.0;

    occlusion += max(
        sampleLandHeight(p + vec2(5.0, 0.0)) - h,
        0.0
    );

    occlusion += max(
        sampleLandHeight(p - vec2(5.0, 0.0)) - h,
        0.0
    );

    occlusion += max(
        sampleLandHeight(p + vec2(0.0, 5.0)) - h,
        0.0
    );

    occlusion += max(
        sampleLandHeight(p - vec2(0.0, 5.0)) - h,
        0.0
    );

    return 1.0 - clamp(
        occlusion * 0.028,
        0.0,
        0.24
    );
}

float terrainShadow(vec3 world)
{
    vec3 light = normalize(SUN);

    vec2 direction = normalize(light.xz);

    float slope =
        light.y / max(length(light.xz), 0.001);

    float visibility = 1.0;

    float distanceAlong = 5.0;

    for (int i = 0; i < 10; ++i)
    {
        vec2 samplePosition =
            world.xz + direction * distanceAlong;

        float terrainHeight =
            sampleLandHeight(samplePosition);

        float lightHeight =
            world.y + slope * distanceAlong;

        float obstruction =
            terrainHeight - lightHeight - 0.45;

        float shadow = smoothstep(
            0.0,
            0.8 + distanceAlong * 0.045,
            obstruction
        );

        visibility = min(
            visibility,
            1.0 - shadow * 0.66
        );

        distanceAlong *= 1.70;
    }

    return visibility;
}


uniform sampler2D uGrassTexture;
uniform sampler2D uSandTexture;
uniform sampler2D uRockTexture;
uniform sampler2D uSoilTexture;

vec2 rotateMaterial(vec2 p)
{
    return mat2(
         0.798636,
         0.601815,
        -0.601815,
         0.798636
    ) * p;
}

vec3 sampleGroundMaterial(
    sampler2D material,
    vec2 position,
    float scale,
    float variation
)
{
    vec2 uvA = position / scale;

    vec2 uvB =
        rotateMaterial(position)
        / (scale * 1.73)
        + vec2(17.23, 8.43);

    vec3 sampleA = texture(
        material,
        uvA
    ).rgb;

    vec3 sampleB = texture(
        material,
        uvB
    ).rgb;

    float blend =
        0.16 + variation * 0.46;

    return mix(
        sampleA,
        sampleB,
        blend
    );
}

vec3 sampleRockMaterial(
    vec3 world,
    vec3 normal
)
{
    vec3 weights =
        pow(abs(normal), vec3(5.0));

    weights /=
        max(
            weights.x
            + weights.y
            + weights.z,
            0.0001
        );

    vec3 p = world / 4.8;

    vec3 xProjection = texture(
        uRockTexture,
        p.zy
    ).rgb;

    vec3 yProjection = texture(
        uRockTexture,
        p.xz
    ).rgb;

    vec3 zProjection = texture(
        uRockTexture,
        p.xy
    ).rgb;

    return
        xProjection * weights.x
        + yProjection * weights.y
        + zProjection * weights.z;
}

vec3 terrainLinearToDisplay(vec3 color)
{
    color = max(color, vec3(0.0));

    vec3 low = color * 12.92;

    vec3 high =
        1.055 * pow(
            color,
            vec3(1.0 / 2.4)
        ) - 0.055;

    return mix(
        low,
        high,
        step(vec3(0.0031308), color)
    );
}

vec3 renderTerrain(
    vec3 world,
    vec3 normal
)
{
    vec2 p = world.xz;

    float distanceToCamera =
        length(uCameraPosition - world);

    float nearDetail =
        1.0 - smoothstep(
            35.0,
            180.0,
            distanceToCamera
        );

    float climate =
        fbm(
            p * 0.0024
            + vec2(26.1, 9.2)
        );

    float patches =
        fbm(
            p * 0.018
            + vec2(3.7, 15.2)
        );

    float soilNoise =
        fbm(
            p * 0.068
            + vec2(17.7, 2.7)
        );

    float materialVariation =
        noise2(
            p * 0.095
            + vec2(7.8, 19.4)
        );

    float moisture = clamp(
        climate * 0.68
        + patches * 0.32,
        0.0,
        1.0
    );

    float slope =
        1.0 - clamp(
            normal.y,
            0.0,
            1.0
        );

    vec3 grass = sampleGroundMaterial(
        uGrassTexture,
        p,
        3.4,
        materialVariation
    );

    vec3 soil = sampleGroundMaterial(
        uSoilTexture,
        p,
        2.5,
        1.0 - materialVariation
    );

    vec3 dryTint = vec3(
        1.22,
        0.94,
        0.65
    );

    vec3 wetTint = vec3(
        0.69,
        1.04,
        0.78
    );

    vec3 grassTint = mix(
        dryTint,
        wetTint,
        smoothstep(
            0.23,
            0.72,
            moisture
        )
    );

    grass *= grassTint;

    grass *=
        0.86
        + patches * 0.32;

    float fertileRegions =
        smoothstep(
            0.32,
            0.73,
            climate
        );

    grass *= mix(
        vec3(1.06, 0.93, 0.83),
        vec3(0.82, 1.04, 0.92),
        fertileRegions
    );

    soil *= mix(
        vec3(1.04, 0.98, 0.92),
        vec3(0.64, 0.67, 0.68),
        moisture
    );

    float exposedSoil =
        smoothstep(
            0.56,
            0.77,
            soilNoise * 0.76
            + patches * 0.24
        );

    exposedSoil = clamp(
        exposedSoil
        + slope * 0.42,
        0.0,
        1.0
    );

    vec3 ground = mix(
        grass,
        soil,
        exposedSoil
    );


    vec3 sand = sampleGroundMaterial(
        uSandTexture,
        p,
        3.1,
        materialVariation
    );

    float wetness =
        1.0 - smoothstep(
            0.10,
            1.45,
            world.y
            + (soilNoise - 0.5) * 0.38
        );

    sand *= mix(
        vec3(1.13, 1.08, 0.96),
        vec3(0.43, 0.40, 0.36),
        wetness
    );

    sand *=
        0.92
        + patches * 0.16;

    vec3 rock = sampleRockMaterial(
        world,
        normal
    );

    rock *= mix(
        vec3(0.83, 0.82, 0.80),
        vec3(1.12, 1.06, 0.99),
        patches
    );

    float rockMask = smoothstep(
        0.085,
        0.32,
        slope
        + (soilNoise - 0.5) * 0.10
    );

    float mountainRock =
        smoothstep(
            105.0,
            245.0,
            world.y
        );

    rockMask = max(
        rockMask,
        mountainRock
        * smoothstep(
            0.25,
            0.78,
            patches
        )
        * 0.76
    );

    float beachHeight =
        world.y
        + (patches - 0.5) * 1.55
        + (soilNoise - 0.5) * 0.45;

    float beachBlend =
        smoothstep(
            1.55,
            3.35,
            beachHeight
        );

    vec3 base = mix(
        sand,
        ground,
        beachBlend
    );

    base = mix(
        base,
        rock,
        rockMask
    );


    float detailA =
        noise2(p * 1.7);

    float detailB =
        noise2(p * 2.4 + 13.2);

    vec3 detailNormal = normalize(
        normal
        + vec3(
            detailA - 0.5,
            0.0,
            detailB - 0.5
        )
        * 0.085
        * nearDetail
    );

    vec3 lightDirection =
        normalize(SUN);

    float diffuse = max(
        dot(
            detailNormal,
            lightDirection
        ),
        0.0
    );

    float hemisphere = clamp(
        normal.y * 0.5 + 0.5,
        0.0,
        1.0
    );

    vec3 ambient = mix(
        vec3(0.15, 0.13, 0.11),
        vec3(0.48, 0.55, 0.64),
        hemisphere
    );

    float ao =
        terrainOcclusion(world);

    float shadow =
        terrainShadow(world);

    vec3 sunlight = vec3(
        1.0,
        0.93,
        0.81
    );

    vec3 lighting =
        ambient * ao
        + sunlight
        * diffuse
        * shadow
        * 1.36;

    vec3 result =
        base * lighting;

    vec3 viewDirection = normalize(
        uCameraPosition - world
    );

    vec3 halfDirection = normalize(
        lightDirection
        + viewDirection
    );

    float sandSpecular = pow(
        max(
            dot(
                detailNormal,
                halfDirection
            ),
            0.0
        ),
        56.0
    );

    result +=
        sunlight
        * sandSpecular
        * wetness
        * (1.0 - beachBlend)
        * (1.0 - rockMask)
        * shadow
        * 0.13;

    return terrainLinearToDisplay(
        result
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
            * 0.000000085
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
