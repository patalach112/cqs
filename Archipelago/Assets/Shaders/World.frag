#version 450 core

in vec3 vWorldPosition;
in vec3 vRiverData;
in float vEstuary;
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

uniform sampler2D uSandTexture;
uniform sampler2D uRockTexture;

uniform sampler2D uOceanMask;

vec3 renderOcean(
    vec3 world,
    vec3 normal,
    vec3 viewDirection
)
{
    vec2 p = world.xz;

    vec2 uv =
        p / 3456.0 + 0.5;

    float floorHeight = -38.0;

    float oceanConnection = 1.0;

    vec2 dx = dFdx(p);
    vec2 dy = dFdy(p);

    if (
        all(greaterThanEqual(uv, vec2(0.0)))
        &&
        all(lessThanEqual(uv, vec2(1.0)))
    )
    {
        vec2 dimensions =
            vec2(textureSize(uHeightMap, 0));

        vec2 sampleUV =
            (uv * (dimensions - 1.0) + 0.5)
            / dimensions;

        floorHeight = textureLod(
            uHeightMap,
            sampleUV,
            0.0
        ).r;

        oceanConnection = textureLod(
            uOceanMask,
            sampleUV,
            0.0
        ).r;

        if (oceanConnection < 0.08)
            { if (uOcean == 1) discard; }

        if (floorHeight > 0.18)
            { if (uOcean == 1) discard; }
    }

    float staticDepth =
        max(-floorHeight, 0.0);

    float depth =
        max(world.y - floorHeight, 0.0);

    if (depth <= 0.001)
        { if (uOcean == 1) discard; }

    float cameraDistance =
        length(uCameraPosition - world);

    float nearDetail =
        1.0 - smoothstep(
            45.0,
            560.0,
            cameraDistance
        );


    vec2 currentA =
        vec2(0.41, 0.17) * uTime;

    vec2 currentB =
        vec2(-0.19, 0.31) * uTime;

    vec2 ripple = vec2(
        noise2(p * 0.38 + currentA),
        noise2(p * 0.43 + currentB + 17.3)
    ) - 0.5;

    if (nearDetail > 0.001)
    {
        ripple += (
            vec2(
                noise2(p * 1.15 - currentB),
                noise2(p * 1.27 + currentA + 41.7)
            ) - 0.5
        ) * nearDetail * 0.43;
    }

    float waveStrength =
        mix(
            0.018,
            0.085,
            smoothstep(
                0.15,
                7.0,
                staticDepth
            )
        );

    normal.xz +=
        ripple * waveStrength;

    normal = normalize(normal);

    float facing = clamp(
        dot(normal, viewDirection),
        0.0,
        1.0
    );

    float fresnel =
        0.0204
        + 0.9796
        * pow(1.0 - facing, 5.0);


    float waterRegion =
        noise2(p * 0.0035 + 19.7);

    float sedimentRegion =
        noise2(p * 0.017 + 47.1);

    float sediment =
        sedimentRegion * 0.62
        + waterRegion * 0.38;

    float clarity =
        mix(
            0.82,
            1.23,
            waterRegion
        );

    float opticalDepth =
        depth
        / max(facing * 0.68 + 0.32, 0.32);

    opticalDepth = min(
        opticalDepth,
        95.0
    );

    vec3 absorption =
        vec3(0.245, 0.106, 0.071)
        * clarity;

    vec3 transmission =
        exp(-absorption * opticalDepth);

    vec3 deepWater =
        vec3(0.0045, 0.029, 0.069);

    vec3 coastalWater =
        vec3(0.013, 0.103, 0.122);

    vec3 waterBody = mix(
        deepWater,
        coastalWater,
        exp(-staticDepth * 0.091)
    );

    waterBody *=
        0.88 + waterRegion * 0.23;

    vec3 bottom =
        vec3(0.43, 0.345, 0.225);

    if (staticDepth < 30.0)
    {
        vec2 bottomUV =
            p + normal.xz
            * min(depth, 6.0)
            * 0.85;

        vec3 sandBottom = textureGrad(
            uSandTexture,
            bottomUV / 5.8,
            dx / 5.8,
            dy / 5.8
        ).rgb;

        vec3 rockBottom = textureGrad(
            uRockTexture,
            bottomUV / 8.7,
            dx / 8.7,
            dy / 8.7
        ).rgb;

        float rockCoverage =
            smoothstep(
                0.46,
                0.74,
                sediment
            );

        bottom = mix(
            sandBottom,
            rockBottom,
            rockCoverage
        );

        bottom *= mix(
            vec3(0.94, 0.98, 0.92),
            vec3(0.63, 0.76, 0.68),
            sediment
        );

        bottom = mix(
            bottom,
            vec3(0.16, 0.16, 0.14),
            smoothstep(
                21.0,
                30.0,
                staticDepth
            )
        );
    }
    else
    {
        bottom = vec3(0.16, 0.16, 0.14);
    }


    float causticStrength =
        (1.0 - smoothstep(
            2.0,
            12.0,
            staticDepth
        ))
        * nearDetail;

    if (causticStrength > 0.001)
    {
        vec2 causticUV =
            p * 1.42
            + normal.xz * 1.5;

        float a =
            noise2(
                causticUV
                + vec2(
                    uTime * 0.31,
                    uTime * 0.19
                )
            );

        float b =
            noise2(
                causticUV.yx * 1.17
                - vec2(
                    uTime * 0.22,
                    uTime * 0.28
                )
            );

        float caustic =
            pow(
                1.0 - abs(a - b),
                13.0
            );

        bottom *=
            1.0
            + caustic
            * causticStrength
            * 0.24;
    }

    vec3 underwater =
        bottom * transmission
        + waterBody
        * (vec3(1.0) - transmission);

    vec3 reflectionDirection =
        reflect(-viewDirection, normal);

    vec3 skyReflection =
        atmosphere(reflectionDirection);

    skyReflection =
        pow(
            max(skyReflection, vec3(0.0)),
            vec3(2.2)
        );

    vec3 water =
        mix(
            underwater,
            skyReflection,
            clamp(
                fresnel * 0.92 + 0.025,
                0.0,
                1.0
            )
        );

    float sunAlignment =
        max(
            dot(
                reflectionDirection,
                normalize(SUN)
            ),
            0.0
        );

    float sunSparkle =
        pow(sunAlignment, 420.0);

    float sunGlow =
        pow(sunAlignment, 56.0);

    water +=
        vec3(1.0, 0.91, 0.74)
        * (
            sunSparkle * 0.92
            + sunGlow * 0.075
        );


    if (
        staticDepth < 1.55
        && cameraDistance < 1450.0
    )
    {
        float foamVariation =
            noise2(
                p * 0.63
                + vec2(
                    uTime * 0.22,
                    -uTime * 0.15
                )
            );

        float foamBreakup =
            noise2(
                p * 1.37
                - currentA * 0.67
            );

        float shoreBand =
            1.0 - smoothstep(
                0.05,
                0.58 + foamVariation * 0.37,
                depth
            );

        float breaker =
            smoothstep(
                0.36,
                0.71,
                foamVariation * 0.72
                + foamBreakup * 0.28
            );

        float waveCrest =
            smoothstep(
                -0.12,
                0.33,
                world.y
            );

        float foam =
            shoreBand
            * breaker
            * (0.28 + waveCrest * 0.72);

        foam *=
            1.0 - smoothstep(
                0.68,
                1.55,
                staticDepth
            );

        foam *=
            1.0 - smoothstep(
                480.0,
                1450.0,
                cameraDistance
            );

        foam *=
            smoothstep(
                0.08,
                0.60,
                oceanConnection
            );

        water = mix(
            water,
            vec3(0.79, 0.86, 0.84),
            foam * 0.68
        );
    }

    return pow(
        max(water, vec3(0.0)),
        vec3(1.0 / 2.2)
    );
}

float sampleLandHeight(vec2 p)
{
    vec2 dimensions = vec2(
        textureSize(uHeightMap, 0)
    );

    vec2 uv = p / 3456.0 + 0.5;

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


uniform sampler2D uMeadowTexture;
uniform sampler2D uWildTexture;
uniform sampler2D uDryTexture;

uniform float uTemperature;
uniform float uHumidity;
uniform float uClimateVariation;
uniform vec3 uClimateOffset;


vec2 terrainHash(vec2 p)
{
    return vec2(
        hash21(p + vec2(12.73, 71.41)),
        hash21(p + vec2(81.19, 23.87))
    );
}

vec3 terrainStochastic(
    sampler2D tex,
    vec2 uv,
    vec2 dx,
    vec2 dy
)
{
    vec2 grid = vec2(
        uv.x - uv.y * 0.577350269,
        uv.y * 1.154700538
    );

    vec2 cell = floor(grid);
    vec2 f = fract(grid);

    vec2 a;
    vec2 b;
    vec2 c;

    vec3 w;

    if (f.x + f.y < 1.0)
    {
        a = cell;
        b = cell + vec2(1.0, 0.0);
        c = cell + vec2(0.0, 1.0);

        w = vec3(
            1.0 - f.x - f.y,
            f.x,
            f.y
        );
    }
    else
    {
        a = cell + vec2(1.0, 1.0);
        b = cell + vec2(0.0, 1.0);
        c = cell + vec2(1.0, 0.0);

        w = vec3(
            f.x + f.y - 1.0,
            1.0 - f.x,
            1.0 - f.y
        );
    }

    w = max(w, vec3(0.0));
    w *= w;

    w /= max(
        w.x + w.y + w.z,
        0.0001
    );

    vec3 ta = textureGrad(
        tex,
        uv + terrainHash(a),
        dx,
        dy
    ).rgb;

    vec3 tb = textureGrad(
        tex,
        uv + terrainHash(b),
        dx,
        dy
    ).rgb;

    vec3 tc = textureGrad(
        tex,
        uv + terrainHash(c),
        dx,
        dy
    ).rgb;

    return ta * w.x + tb * w.y + tc * w.z;
}

float terrainNoise(vec2 p)
{
    float n = noise2(p) * 0.62;

    p = rotateMaterial(p) * 2.07;

    n += noise2(p + 7.13) * 0.26;

    p = rotateMaterial(p) * 2.03;

    n += noise2(p + 12.71) * 0.12;

    return n;
}


float optimizedTerrainShadow(
    vec3 world,
    float cameraDistance
)
{
    float fade =
        1.0 - smoothstep(
            550.0,
            1700.0,
            cameraDistance
        );

    if (fade < 0.001)
        return 1.0;

    vec3 light = normalize(SUN);

    vec2 direction =
        normalize(light.xz);

    float lightSlope =
        light.y / max(
            length(light.xz),
            0.001
        );

    float visibility = 1.0;

    float rayDistance = 7.0;

    for (int i = 0; i < 6; ++i)
    {
        vec2 p =
            world.xz
            + direction * rayDistance;

        float terrain =
            sampleLandHeight(p);

        float rayHeight =
            world.y
            + lightSlope * rayDistance;

        float difference =
            terrain - rayHeight - 0.65;

        float blocked =
            smoothstep(
                0.0,
                1.5 + rayDistance * 0.055,
                difference
            );

        visibility = min(
            visibility,
            1.0 - blocked * 0.58
        );

        rayDistance *= 2.02;
    }

    return mix(
        1.0,
        visibility,
        fade
    );
}


vec3 terrainClimateColor(
    float temperature,
    float moisture,
    float macro,
    float regional
)
{
    vec3 temperate =
        vec3(0.095, 0.131, 0.049);

    vec3 meadow =
        vec3(0.125, 0.169, 0.067);

    vec3 humid =
        vec3(0.046, 0.101, 0.042);

    // Grass maps contain gravelly detail, so keep arid/cold palettes
    // moss-olive rather than letting the raw brown albedo dominate.
    vec3 dry =
        vec3(0.115, 0.158, 0.056);

    vec3 cold =
        vec3(0.105, 0.156, 0.083);

    float dryness =
        1.0 - smoothstep(
            0.12,
            0.51,
            moisture
        );

    float wetness =
        smoothstep(
            0.53,
            0.90,
            moisture
        );

    float coldness =
        1.0 - smoothstep(
            -3.0,
            12.0,
            temperature
        );

    vec3 color = mix(
        temperate,
        meadow,
        regional
    );

    color = mix(
        color,
        humid,
        wetness
    );

    color = mix(
        color,
        dry,
        dryness
    );

    color = mix(
        color,
        cold,
        coldness
    );

    color *=
        0.73 + macro * 0.54;

    return color;
}


vec3 distantGround(
    vec2 p,
    vec2 dx,
    vec2 dy,
    vec3 climateColor,
    float macro,
    float regional
)
{
    vec2 offset =
        uClimateOffset.xz;

    vec2 distortion = vec2(
        macro - 0.5,
        regional - 0.5
    ) * 8.0;

    vec2 warped =
        p + distortion;

    vec3 grassA = terrainStochastic(
        uMeadowTexture,
        warped / 18.0,
        dx / 18.0,
        dy / 18.0
    );

    vec3 grassB = terrainStochastic(
        uWildTexture,
        rotateMaterial(p) / 40.0,
        rotateMaterial(dx) / 40.0,
        rotateMaterial(dy) / 40.0
    );

    vec3 dryGrass = textureGrad(
        uDryTexture,
        rotateMaterial(warped) / 24.0,
        rotateMaterial(dx) / 24.0,
        rotateMaterial(dy) / 24.0
    ).rgb;

    float patchNoise =
        noise2(
            p * 0.045
            + offset * 0.37
        );

    float moisture = clamp(
        uHumidity
        + (regional - 0.5) * 0.57
        + (macro - 0.5) * 0.34
        + (patchNoise - 0.5) * 0.17,
        0.0,
        1.0
    );

    float dryWeight =
        1.0 - smoothstep(
            0.16,
            0.56,
            moisture
        );

    float wildWeight =
        smoothstep(
            0.29,
            0.81,
            moisture
        );

    vec3 material = mix(
        grassA,
        grassB,
        wildWeight * 0.75
    );

    material = mix(
        material,
        dryGrass,
        dryWeight * 0.82
    );

    vec3 tinted = material * mix(
        vec3(0.86, 1.03, 0.85),
        vec3(1.09, 0.96, 0.76),
        dryWeight
    );

    float luminance = dot(
        tinted,
        vec3(0.2126, 0.7152, 0.0722)
    );

    float materialContrast =
        clamp(
            0.64 + luminance * 2.2,
            0.65,
            1.55
        );

    vec3 climateLayer =
        climateColor * materialContrast;

    vec3 result = mix(
        tinted,
        climateLayer,
        0.63
    );

    float surfaceBreakup =
        noise2(p * 0.19 + offset);

    result *=
        0.89
        + patchNoise * 0.14
        + surfaceBreakup * 0.08;

    return result;
}

vec3 renderTerrain(
    vec3 world,
    vec3 normal
)
{
    vec2 p = world.xz;

    vec2 dx = dFdx(p);
    vec2 dy = dFdy(p);

    vec3 worldDx = dFdx(world);
    vec3 worldDy = dFdy(world);

    float d =
        length(uCameraPosition - world);

    float nearWeight =
        1.0 - smoothstep(
            80.0,
            220.0,
            d
        );

    float mediumWeight =
        1.0 - smoothstep(
            220.0,
            650.0,
            d
        );

    float slope =
        1.0 - clamp(
            normal.y,
            0.0,
            1.0
        );

    vec2 offset = uClimateOffset.xz;

    float regional =
        terrainNoise(
            p * 0.0023 + offset
        );

    float macro =
        terrainNoise(
            p * 0.0087
            + offset * 0.37
        );

    float patches =
        terrainNoise(
            p * 0.028
            + offset * 0.71
        );

    float smallDetail =
        noise2(
            p * 0.17
            + offset
        );

    float exposure =
        max(dot(normal, normalize(SUN)), 0.0);

    float temperature =
        uTemperature
        - max(world.y, 0.0) * 0.0065
        + (regional - 0.5) * 3.4;

    float moisture = clamp(
        uHumidity
        + (regional - 0.5)
            * 0.67 * uClimateVariation
        + (macro - 0.5) * 0.31
        + (patches - 0.5) * 0.14
        - slope * 0.30
        - max(exposure - 0.36, 0.0) * 0.12,
        0.0,
        1.0
    );

    float dryness =
        1.0 - smoothstep(
            0.16,
            0.52,
            moisture
        );

    float lush =
        smoothstep(
            0.51,
            0.86,
            moisture
        );

    vec3 climateColor =
        terrainClimateColor(
            temperature,
            moisture,
            macro,
            regional
        );

    vec3 ground = distantGround(
        p,
        dx,
        dy,
        climateColor,
        macro,
        regional
    );


    if (nearWeight > 0.001 && world.y > 0.3)
    {
        vec3 meadow =
            terrainStochastic(
                uMeadowTexture,
                p / 8.5,
                dx / 8.5,
                dy / 8.5
            );

        vec3 secondary;

        if (moisture < 0.46)
        {
            secondary = terrainStochastic(
                uDryTexture,
                rotateMaterial(p) / 9.5,
                rotateMaterial(dx) / 9.5,
                rotateMaterial(dy) / 9.5
            );
        }
        else
        {
            secondary = terrainStochastic(
                uWildTexture,
                rotateMaterial(p) / 9.5,
                rotateMaterial(dx) / 9.5,
                rotateMaterial(dy) / 9.5
            );
        }

        float secondaryWeight =
            max(
                1.0 - smoothstep(0.16, 0.46, moisture),
                smoothstep(0.46, 0.86, moisture)
            ) * 0.72;

        vec3 closeGrass = mix(
            meadow,
            secondary,
            secondaryWeight
        );

        vec3 tint = mix(
            vec3(0.82, 1.02, 0.82),
            vec3(0.84, 1.08, 0.64),
            dryness
        );

        tint = mix(
            tint,
            vec3(0.72, 1.02, 0.78),
            lush
        );

        closeGrass *= tint;

        closeGrass *=
            0.88 + macro * 0.24;

        closeGrass = mix(
            closeGrass,
            climateColor,
            0.55
        );

        ground = mix(
            ground,
            closeGrass,
            nearWeight
        );
    }

    float barren =
        1.0 - smoothstep(
            0.04,
            0.22,
            moisture
        );

    float soilMask = smoothstep(
        0.61,
        0.83,
        patches * 0.52
        + macro * 0.32
        + smallDetail * 0.16
    );

    soilMask = clamp(
        soilMask * 0.48
        + barren * 0.86
        + slope * 0.18,
        0.0,
        1.0
    );

    if (soilMask > 0.01)
    {
        vec3 soil =
            vec3(0.135, 0.098, 0.061);

        if (d < 650.0)
        {
            vec3 soilDetail = textureGrad(
                uSoilTexture,
                p / 5.3,
                dx / 5.3,
                dy / 5.3
            ).rgb;

            soil = mix(
                soil,
                soilDetail,
                mediumWeight * 0.80
            );
        }

        soil *=
            0.91 + macro * 0.18;

        ground = mix(
            ground,
            soil,
            soilMask
        );
    }


    float rockyCoast =
        smoothstep(
            0.54,
            0.78,
            regional * 0.56
            + macro * 0.44
        );

    float beachHeight =
        world.y
        + (patches - 0.5) * 1.6
        + (smallDetail - 0.5) * 0.45;

    float beachMask =
        1.0 - smoothstep(
            1.15,
            3.35,
            beachHeight
        );

    if (beachMask > 0.001)
    {
        vec3 sand = textureGrad(
            uSandTexture,
            p / 4.2,
            dx / 4.2,
            dy / 4.2
        ).rgb;

        sand = mix(
            sand,
            vec3(0.53, 0.423, 0.275),
            (1.0 - mediumWeight) * 0.67
        );

        float wet =
            1.0 - smoothstep(
                0.08,
                1.30,
                world.y
            );

        sand *= mix(
            vec3(1.04, 1.01, 0.96),
            vec3(0.47, 0.44, 0.40),
            wet
        );

        ground = mix(
            ground,
            sand,
            beachMask
        );
    }

    float rockMask =
        smoothstep(
            0.065,
            0.27,
            slope
            + (patches - 0.5) * 0.085
        );

    float highRock =
        smoothstep(
            95.0,
            230.0,
            world.y
        );

    rockMask = max(
        rockMask,
        highRock
        * smoothstep(
            0.31,
            0.68,
            macro
        ) * 0.82
    );

    rockMask = max(
        rockMask,
        rockyCoast
        * beachMask
        * smoothstep(
            0.33,
            0.65,
            patches
        )
    );

    if (rockMask > 0.005)
    {
        vec3 rock = mix(
            vec3(0.105, 0.097, 0.082),
            vec3(0.236, 0.218, 0.182),
            macro
        );


        vec3 macroWeights =
            pow(abs(normal), vec3(4.0));

        macroWeights /= max(
            macroWeights.x
            + macroWeights.y
            + macroWeights.z,
            0.0001
        );

        vec3 distantRockX = textureGrad(
            uRockTexture,
            world.zy / 27.0,
            worldDx.zy / 27.0,
            worldDy.zy / 27.0
        ).rgb;

        vec3 distantRockY = textureGrad(
            uRockTexture,
            world.xz / 27.0,
            worldDx.xz / 27.0,
            worldDy.xz / 27.0
        ).rgb;

        vec3 distantRockZ = textureGrad(
            uRockTexture,
            world.xy / 27.0,
            worldDx.xy / 27.0,
            worldDy.xy / 27.0
        ).rgb;

        vec3 distantRock =
            distantRockX * macroWeights.x
            + distantRockY * macroWeights.y
            + distantRockZ * macroWeights.z;

        rock = mix(
            rock,
            distantRock,
            0.78
        );

        rock *=
            0.85
            + patches * 0.30;

        if (d < 650.0)
        {
            vec3 weights =
                pow(abs(normal), vec3(4.0));

            weights /= max(
                weights.x + weights.y + weights.z,
                0.0001
            );

            vec3 rx = textureGrad(
                uRockTexture,
                world.zy / 5.8,
                worldDx.zy / 5.8,
                worldDy.zy / 5.8
            ).rgb;

            vec3 ry = textureGrad(
                uRockTexture,
                world.xz / 5.8,
                worldDx.xz / 5.8,
                worldDy.xz / 5.8
            ).rgb;

            vec3 rz = textureGrad(
                uRockTexture,
                world.xy / 5.8,
                worldDx.xy / 5.8,
                worldDy.xy / 5.8
            ).rgb;

            vec3 rockDetail =
                rx * weights.x
                + ry * weights.y
                + rz * weights.z;

            rock = mix(
                rock,
                rockDetail,
                mediumWeight
            );
        }

        ground = mix(
            ground,
            rock,
            rockMask
        );
    }


    vec3 surfaceNormal = normal;

    if (nearWeight > 0.001)
    {
        vec2 micro = vec2(
            noise2(p * 1.42),
            noise2(p * 1.67 + 71.3)
        ) - 0.5;

        surfaceNormal = normalize(
            normal + vec3(
                micro.x,
                0.0,
                micro.y
            ) * 0.095 * nearWeight
        );
    }

    float diffuse =
        max(
            dot(
                surfaceNormal,
                normalize(SUN)
            ),
            0.0
        );

    float ao = 1.0;

    if (d < 650.0)
    {
        ao = mix(
            1.0,
            terrainOcclusion(world),
            mediumWeight
        );
    }

    float shadow =
        optimizedTerrainShadow(
            world,
            d
        );

    float hemisphere =
        normal.y * 0.5 + 0.5;

    vec3 ambient = mix(
        vec3(0.18, 0.15, 0.12),
        vec3(0.41, 0.48, 0.56),
        hemisphere
    );

    vec3 sunlight =
        vec3(1.0, 0.935, 0.83);

    vec3 lighting =
        ambient * ao
        + sunlight
        * diffuse
        * shadow
        * 1.48;

    vec3 result = ground * lighting;

    return terrainLinearToDisplay(result);
}


vec3 renderRiver(
    vec3 world,
    vec3 riverData
)
{

    bool tidal = riverData.x < -5000.0;

    float along = tidal
        ? -riverData.x - 10000.0
        : riverData.x;

    float across = riverData.y;

    float depth = max(riverData.z, 0.0);

    vec3 cameraDelta =
        uCameraPosition - world;

    float cameraDistance =
        max(length(cameraDelta), 0.001);

    vec3 viewDirection =
        cameraDelta / cameraDistance;

    // Stable flow phase. No depth * elapsed-time distortion.
    float displacement = tidal
        ? 14.0 * sin(uTime * 0.047)
        : uTime * 1.13;

    float travel =
        along - displacement;

    float distortion =
        sin(across * 0.31 + along * 0.092) * 0.42
        + sin(along * 0.25 - across * 0.21) * 0.18;

    float rippleA =
        sin(
            travel * 1.47
            + across * 0.72
            + distortion
        );

    float rippleB =
        sin(
            travel * 2.64
            - across * 1.08
            + distortion * 1.45
            + sin(uTime * 0.76) * 0.26
        );

    float rippleC =
        sin(
            travel * 0.61
            + across * 0.34
            + rippleA * 0.22
        );

    float nearDetail =
        1.0 - smoothstep(
            45.0,
            260.0,
            cameraDistance
        );

    float rippleStrength =
        mix(0.004, 0.027, nearDetail);

    if (tidal)
        rippleStrength *= 1.23;

    vec3 normal = normalize(
        vec3(
            (rippleA + rippleB * 0.47)
                * rippleStrength,
            1.0,
            (rippleC + rippleB * 0.36)
                * rippleStrength
        )
    );

    float facing =
        clamp(dot(viewDirection, normal), 0.0, 1.0);

    float fresnel =
        0.0204
        + 0.9796 * pow(1.0 - facing, 5.0);

    float opticalDepth =
        depth / max(facing * 0.72 + 0.28, 0.28);

    vec3 shallowWater =
        tidal
        ? vec3(0.055, 0.176, 0.165)
        : vec3(0.083, 0.160, 0.109);

    vec3 deepWater =
        tidal
        ? vec3(0.008, 0.066, 0.104)
        : vec3(0.014, 0.061, 0.058);

    vec3 water =
        mix(
            shallowWater,
            deepWater,
            1.0 - exp(-opticalDepth * 0.76)
        );

    vec3 bottom =
        vec3(0.165, 0.134, 0.082);

    if (cameraDistance < 350.0)
    {
        vec2 bottomUV =
            world.xz * 0.135
            + normal.xz * 0.18;

        float lod =
            clamp(
                log2(max(cameraDistance, 1.0)) - 3.0,
                0.0,
                7.0
            );

        vec3 sediment =
            textureLod(
                uSandTexture,
                bottomUV,
                lod
            ).rgb;

        vec3 stone =
            textureLod(
                uRockTexture,
                bottomUV * 0.63,
                lod
            ).rgb;

        bottom =
            mix(sediment, stone, 0.42)
            * vec3(0.72, 0.78, 0.67);
    }

    vec3 transmission =
        exp(
            -vec3(0.89, 0.43, 0.52)
            * opticalDepth
        );

    vec3 color =
        mix(water, bottom, transmission * 0.63);

    vec3 reflectedRay =
        reflect(-viewDirection, normal);

    reflectedRay.y =
        max(reflectedRay.y, 0.01);

    vec3 reflection =
        atmosphere(normalize(reflectedRay));

    reflection = pow(
        max(reflection, vec3(0.0)),
        vec3(2.2)
    );

    color =
        mix(
            color,
            reflection,
            clamp(fresnel * 0.90, 0.02, 0.92)
        );

    vec3 sunDirection =
        normalize(vec3(0.394, 0.359, -0.846));

    float specular =
        pow(
            max(
                dot(reflectedRay, sunDirection),
                0.0
            ),
            270.0
        );

    color +=
        vec3(1.0, 0.91, 0.74)
        * specular * 0.65;

    float currentHighlight =
        max(rippleA * rippleB, 0.0)
        * nearDetail
        * 0.014;

    color += vec3(currentHighlight);

    return pow(
        max(color, vec3(0.0)),
        vec3(1.0 / 2.2)
    );
}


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
void pgOriginalWorldMain()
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

    if (uOcean == 3)
    {
        color = renderRiver(
            vWorldPosition,
            vRiverData
        );

        float mouthBlend =
            smoothstep(0.0, 1.0, vEstuary);

        if (mouthBlend > 0.001)
        {
        vec3 oceanAtMouth = renderOcean(
            vWorldPosition,
            normal,
            viewDirection
        );

            if (!any(isnan(oceanAtMouth)) &&
                !any(isinf(oceanAtMouth)))
            {
                color = mix(
                    color,
                    oceanAtMouth,
                    mouthBlend
                );
            }
        }
    }
    else if (uOcean == 1)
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

// PELAGOS MULTILAYER GRASS INTEGRATION
void pgBeforeAtmosphereMain()
{
    pgOriginalWorldMain();

    if (uOcean == 0 && uGrassGroundEnabled != 0)
    {
        float pgDistance = length(
            uCameraPosition - vWorldPosition
        );

        FragColor.rgb = pgGrassGround(
            FragColor.rgb,
            vWorldPosition,
            vNormal,
            pgDistance
        );
    }
}

// ============================================================
// PELAGOS ENGINE
// ATMOSPHERIC WORLD RENDERING V1
// ============================================================

layout(std140, binding = 7) uniform PgAtmosphereBlock
{
    mat4 pgInverseRotationProjection;
    vec4 pgCameraTime;
    vec4 pgViewport;
    vec4 pgAtmosphereSettings;
};

layout(binding = 10) uniform sampler2D pgAtmosphereNoise;

const vec3 PG_SUN_DIRECTION =
    vec3(0.394, 0.359, -0.846);

vec3 pgAtmosphereRay()
{
    vec2 size =
        max(pgViewport.zw, vec2(1.0));

    vec2 uv =
        (gl_FragCoord.xy - pgViewport.xy) /
        size;

    vec2 ndc =
        uv * 2.0 - 1.0;

    vec4 ray =
        pgInverseRotationProjection *
        vec4(ndc, -1.0, 1.0);

    return ray.xyz;
}

float pgSunAlignment(vec3 direction)
{
    return clamp(
        dot(
            direction,
            normalize(PG_SUN_DIRECTION)
        ),
        0.0,
        1.0
    );
}

vec3 pgClearSky(vec3 direction)
{
    float elevation =
        clamp(direction.y, 0.0, 1.0);

    float elevationFactor =
        pow(elevation, 0.58);

    vec3 horizon =
        vec3(0.795, 0.855, 0.891);

    vec3 zenith =
        vec3(0.145, 0.355, 0.625);

    vec3 sky =
        mix(
            horizon,
            zenith,
            elevationFactor
        );

    float sun =
        pgSunAlignment(direction);

    float scattering =
        pow(sun, 7.0);

    float forwardGlow =
        pow(sun, 52.0);

    vec3 solarTint =
        vec3(1.0, 0.815, 0.565);

    sky += solarTint *
        scattering *
        0.095;

    sky += solarTint *
        forwardGlow *
        0.135;

    float horizonMist =
        1.0 - smoothstep(
            0.0,
            0.105,
            elevation
        );

    sky = mix(
        sky,
        vec3(0.835, 0.875, 0.885),
        horizonMist * 0.48
    );

    return sky;
}

vec3 pgSolarDisc(
    vec3 sky,
    vec3 direction)
{
    float sun =
        pgSunAlignment(direction);

    float angularDistance =
        sqrt(max(0.0, 2.0 - 2.0 * sun));

    float disc =
        1.0 - smoothstep(
            0.0040,
            0.0059,
            angularDistance
        );

    float nearGlow =
        exp(-angularDistance * 75.0);

    float corona =
        exp(-angularDistance * 16.0);

    vec3 sunlight =
        vec3(1.0, 0.936, 0.760);

    sky += sunlight *
        nearGlow * 0.42;

    sky += sunlight *
        corona * 0.135;

    return mix(
        sky,
        vec3(1.0, 0.993, 0.934),
        disc
    );
}


vec2 pgCloudCoordinates(vec2 worldPosition)
{
    vec2 wind =
        vec2(0.872, 0.489);

    float time =
        pgCameraTime.w;

    return
        (worldPosition - wind * time * 6.5) /
        10000.0;
}

float pgCloudField(vec2 uv)
{
    float large =
        texture(
            pgAtmosphereNoise,
            uv
        ).r;

    float medium =
        texture(
            pgAtmosphereNoise,
            uv * 2.71 +
            vec2(0.273, 0.613)
        ).r;

    float fine =
        texture(
            pgAtmosphereNoise,
            uv * 6.85 +
            vec2(0.718, 0.194)
        ).r;

    return
        large * 0.64 +
        medium * 0.25 +
        fine * 0.11;
}

float pgCloudCoverage(vec2 uv)
{
    float value =
        pgCloudField(uv);

    return smoothstep(
        0.450,
        0.595,
        value
    );
}

vec3 pgCloudSky(vec3 direction)
{
    vec3 sky =
        pgClearSky(direction);

    sky = pgSolarDisc(
        sky,
        direction
    );

    float elevation =
        max(direction.y, 0.025);

    float cloudHeight =
        pgAtmosphereSettings.y;

    float heightToLayer =
        cloudHeight - pgCameraTime.y;

    float travel =
        heightToLayer / elevation;

    vec2 cloudWorld =
        pgCameraTime.xz +
        direction.xz * travel;

    vec2 uv =
        pgCloudCoordinates(cloudWorld);

    float field =
        pgCloudField(uv);

    float coverage =
        smoothstep(
            0.450,
            0.595,
            field
        );

    vec2 towardSun =
        normalize(PG_SUN_DIRECTION.xz);

    float lightSample =
        pgCloudField(
            uv + towardSun * 0.0075
        );

    float lightGradient =
        clamp(
            (field - lightSample) * 5.2,
            -0.50,
            0.65
        );

    float thickness =
        smoothstep(
            0.47,
            0.655,
            field
        );

    float sun =
        pgSunAlignment(direction);

    vec3 cloudShadow =
        vec3(0.485, 0.550, 0.622);

    vec3 cloudLit =
        vec3(0.977, 0.971, 0.940);

    float illumination =
        clamp(
            0.83 -
            thickness * 0.35 +
            lightGradient * 0.72,
            0.1,
            1.0
        );

    vec3 cloudColor =
        mix(
            cloudShadow,
            cloudLit,
            illumination
        );

    float silverLining =
        (1.0 - thickness) *
        pow(sun, 9.0);

    cloudColor +=
        vec3(1.0, 0.91, 0.74) *
        silverLining * 0.22;

    float horizonFade =
        smoothstep(
            0.022,
            0.175,
            direction.y
        );

    float layerVisibility =
        smoothstep(
            0.0,
            110.0,
            heightToLayer
        );

    float alpha =
        coverage *
        horizonFade *
        layerVisibility *
        0.94;

    sky = mix(
        sky,
        cloudColor,
        alpha
    );

    return clamp(
        sky,
        0.0,
        1.0
    );
}


float pgCloudShadow(vec3 worldPosition)
{
    vec3 sunlight =
        normalize(PG_SUN_DIRECTION);

    float layer =
        pgAtmosphereSettings.y;

    float heightDifference =
        max(
            0.0,
            layer - worldPosition.y
        );

    float travel =
        heightDifference /
        max(sunlight.y, 0.12);

    vec2 projected =
        worldPosition.xz +
        sunlight.xz * travel;

    vec2 uv =
        pgCloudCoordinates(projected);

    float large =
        textureLod(
            pgAtmosphereNoise,
            uv,
            1.0
        ).r;

    float medium =
        textureLod(
            pgAtmosphereNoise,
            uv * 2.71 +
            vec2(0.273, 0.613),
            1.0
        ).r;

    float field =
        large * 0.72 +
        medium * 0.28;

    float coverage =
        smoothstep(
            0.445,
            0.590,
            field
        );

    return coverage *
        smoothstep(
            0.0,
            100.0,
            heightDifference
        );
}

vec3 pgAtmosphericSurface(
    vec3 original,
    vec3 worldPosition,
    vec3 direction,
    float distanceToCamera,
    float shadowStrength)
{
    float shadow =
        pgCloudShadow(worldPosition);

    vec3 sunlight =
        vec3(1.085, 1.057, 1.018);

    vec3 shade =
        vec3(0.724, 0.775, 0.850);

    vec3 illumination =
        mix(
            sunlight,
            shade,
            shadow
        );

    vec3 color =
        original *
        mix(
            vec3(1.0),
            illumination,
            shadowStrength
        );

    float sun =
        pgSunAlignment(direction);

    float lowAngle =
        1.0 -
        smoothstep(
            0.0,
            0.45,
            abs(direction.y)
        );

    float atmosphericDistance =
        max(distanceToCamera - 35.0, 0.0);

    float density =
        mix(
            0.000100,
            0.000325,
            lowAngle
        );

    float air =
        1.0 -
        exp(-atmosphericDistance * density);

    air = clamp(
        air,
        0.0,
        0.75
    );

    vec3 haze =
        vec3(0.655, 0.748, 0.836);

    haze +=
        vec3(0.145, 0.105, 0.055) *
        pow(sun, 4.0);

    color = mix(
        color,
        haze,
        air
    );

    return clamp(
        color,
        0.0,
        1.0
    );
}

vec3 pgApplyAtmosphere(
    vec3 original,
    float shadowStrength)
{
    if (pgAtmosphereSettings.x < 0.5)
        return original;

    vec3 ray =
        pgAtmosphereRay();

    float cameraDepth =
        1.0 / max(gl_FragCoord.w, 0.000001);

    vec3 relativePosition =
        ray * cameraDepth;

    vec3 worldPosition =
        pgCameraTime.xyz +
        relativePosition;

    return pgAtmosphericSurface(
        original,
        worldPosition,
        normalize(ray),
        length(relativePosition),
        shadowStrength
    );
}

void pgBeforeDynamicShadows()
{
    if (pgAtmosphereSettings.x > 0.5 && uOcean == 2)
    {
        vec3 direction = normalize(pgAtmosphereRay());
        FragColor = vec4(pgCloudSky(direction), 1.0);
        return;
    }
    pgBeforeAtmosphereMain();

    if (uOcean != 2)
    {
        float strength = uOcean == 0 ? 1.0 : 0.46;
        FragColor.rgb = pgApplyAtmosphere(FragColor.rgb, strength);
    }
}

// ============================================================
// PELAGOS ENGINE
// CASCADED SHADOW RECEIVER V1
// ============================================================

layout(std140, binding = 6) uniform PgShadowBlock
{
    mat4 pgShadowMatrices[4];

    vec4 pgShadowDistances;
    vec4 pgShadowBlendStarts;
    vec4 pgShadowTexelSizes;
    vec4 pgShadowDepthRanges;

    vec4 pgShadowSettings;
};

layout(binding = 11)
uniform sampler2DArrayShadow pgShadowMap;

int pgSelectShadowCascade(float depth)
{
    int count =
        int(pgShadowSettings.y + 0.5);

    for (int i = 0; i < count; ++i)
    {
        if (depth <= pgShadowDistances[i])
            return i;
    }

    return -1;
}

float pgReadShadow(
    vec3 worldPosition,
    int cascade,
    float slope)
{
    vec4 lightClip =
        pgShadowMatrices[cascade] *
        vec4(worldPosition, 1.0);

    vec3 coordinates =
        lightClip.xyz / lightClip.w;

    coordinates =
        coordinates * 0.5 + 0.5;

    if (coordinates.x <= 0.0 ||
        coordinates.y <= 0.0 ||
        coordinates.z <= 0.0 ||
        coordinates.x >= 1.0 ||
        coordinates.y >= 1.0 ||
        coordinates.z >= 1.0)
    {
        return 1.0;
    }

    float texel =
        pgShadowTexelSizes[cascade];

    float depthRange =
        max(
            pgShadowDepthRanges[cascade],
            1.0
        );

    float biasWorld =
        texel * (0.80 + 1.70 * slope);

    float bias =
        max(
            0.000002,
            biasWorld / depthRange
        );

    float reference =
        coordinates.z - bias;

    vec2 uv = coordinates.xy;

    float pixel =
        pgShadowSettings.z;

    if (cascade == 0)
    {
        float visibility = 0.0;

        const vec2 offsetA =
            vec2(-0.58, -0.58);

        const vec2 offsetB =
            vec2(0.58, -0.58);

        const vec2 offsetC =
            vec2(-0.58, 0.58);

        const vec2 offsetD =
            vec2(0.58, 0.58);

        visibility += texture(
            pgShadowMap,
            vec4(
                uv + offsetA * pixel,
                float(cascade),
                reference
            )
        );

        visibility += texture(
            pgShadowMap,
            vec4(
                uv + offsetB * pixel,
                float(cascade),
                reference
            )
        );

        visibility += texture(
            pgShadowMap,
            vec4(
                uv + offsetC * pixel,
                float(cascade),
                reference
            )
        );

        visibility += texture(
            pgShadowMap,
            vec4(
                uv + offsetD * pixel,
                float(cascade),
                reference
            )
        );

        return visibility * 0.25;
    }

    return texture(
        pgShadowMap,
        vec4(
            uv,
            float(cascade),
            reference
        )
    );
}


vec3 pgShadowDebugColor(int index)
{
    if (index == 0)
        return vec3(0.16, 0.95, 0.28);

    if (index == 1)
        return vec3(0.16, 0.48, 1.00);

    if (index == 2)
        return vec3(1.00, 0.62, 0.12);

    if (index == 3)
        return vec3(0.92, 0.15, 0.75);

    return vec3(0.36);
}

vec3 pgReceiveDynamicShadow(
    vec3 original,
    vec3 worldPosition,
    float viewDepth,
    float slope,
    float strength)
{
    int mode =
        int(pgShadowSettings.x + 0.5);

    if (mode == 0)
        return original;

    int cascade =
        pgSelectShadowCascade(viewDepth);

    if (mode == 2)
    {
        return mix(
            original,
            pgShadowDebugColor(cascade),
            0.62
        );
    }

    if (cascade < 0)
        return original;

    float visibility =
        pgReadShadow(
            worldPosition,
            cascade,
            slope
        );

    float transitionStart =
        pgShadowBlendStarts[cascade];

    float transitionEnd =
        pgShadowDistances[cascade];

    int count =
        int(pgShadowSettings.y + 0.5);

    if (viewDepth > transitionStart)
    {
        float blend =
            smoothstep(
                transitionStart,
                transitionEnd,
                viewDepth
            );

        float nextVisibility = 1.0;

        if (cascade + 1 < count)
        {
            nextVisibility =
                pgReadShadow(
                    worldPosition,
                    cascade + 1,
                    slope
                );
        }

        visibility =
            mix(
                visibility,
                nextVisibility,
                blend
            );
    }

    vec3 ambientShadow =
        vec3(0.60, 0.665, 0.755);

    vec3 lightFactor =
        mix(
            ambientShadow,
            vec3(1.0),
            visibility
        );

    return original *
        mix(
            vec3(1.0),
            lightFactor,
            strength
        );
}

void main()
{
    pgBeforeDynamicShadows();

    if (pgShadowSettings.x < 0.5)
        return;

    if (uOcean != 0)
        return;

    float pgDepth = 1.0 / max(gl_FragCoord.w, 0.000001);

    vec3 pgPosition = vWorldPosition;
    vec3 pgN = normalize(vNormal);
    vec3 pgL = normalize(vec3(0.394, 0.359, -0.846));
    float pgSlope = 1.0 - clamp(dot(pgN, pgL), 0.0, 1.0);
    float pgStrength = 0.88;

    FragColor.rgb = pgReceiveDynamicShadow(
        FragColor.rgb,
        pgPosition,
        pgDepth,
        pgSlope,
        pgStrength
    );
}
