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


uniform sampler2D uMeadowTexture;
uniform sampler2D uWildTexture;
uniform sampler2D uDryTexture;

uniform float uTemperature;
uniform float uHumidity;
uniform float uClimateVariation;
uniform vec3 uClimateOffset;

vec2 materialHash(vec2 p)
{
    return vec2(
        hash21(p + vec2(17.23, 71.37)),
        hash21(p + vec2(93.41, 23.17))
    );
}

vec3 stochasticMaterial(
    sampler2D material,
    vec2 uv
)
{
    vec2 dx = dFdx(uv);
    vec2 dy = dFdy(uv);

    vec2 grid = vec2(
        uv.x - uv.y * 0.577350269,
        uv.y * 1.154700538
    );

    vec2 cell = floor(grid);
    vec2 f = fract(grid);

    vec2 a;
    vec2 b;
    vec2 c;

    vec3 weights;

    if (f.x + f.y < 1.0)
    {
        a = cell;
        b = cell + vec2(1.0, 0.0);
        c = cell + vec2(0.0, 1.0);

        weights = vec3(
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

        weights = vec3(
            f.x + f.y - 1.0,
            1.0 - f.x,
            1.0 - f.y
        );
    }

    weights = max(weights, vec3(0.0));

    weights = weights * weights;

    weights /= max(
        weights.x + weights.y + weights.z,
        0.00001
    );

    vec3 sampleA = textureGrad(
        material,
        uv + materialHash(a),
        dx,
        dy
    ).rgb;

    vec3 sampleB = textureGrad(
        material,
        uv + materialHash(b),
        dx,
        dy
    ).rgb;

    vec3 sampleC = textureGrad(
        material,
        uv + materialHash(c),
        dx,
        dy
    ).rgb;

    return
        sampleA * weights.x
        + sampleB * weights.y
        + sampleC * weights.z;
}


vec3 climateGround(
    vec3 world,
    vec3 normal,
    float distanceToCamera,
    float patches,
    float soilNoise,
    vec3 soil
)
{
    vec2 p = world.xz;

    vec2 climatePosition =
        p * 0.0017
        + uClimateOffset.xz;

    float regionalMoisture =
        fbm(climatePosition);

    float localMoisture =
        fbm(
            p * 0.009
            + uClimateOffset.xz * 0.37
        );

    float exposure = dot(
        normal,
        normalize(SUN)
    );

    float slope =
        1.0 - clamp(
            normal.y,
            0.0,
            1.0
        );

    float temperature =
        uTemperature
        - max(world.y, 0.0) * 0.0065
        + (regionalMoisture - 0.5) * 4.0
        + (exposure - 0.36) * 2.0;

    float moisture = clamp(
        uHumidity
        + (regionalMoisture - 0.5)
            * 0.66 * uClimateVariation
        + (localMoisture - 0.5)
            * 0.42
        + (patches - 0.5) * 0.18
        - slope * 0.35
        - max(exposure - 0.36, 0.0) * 0.14,
        0.0,
        1.0
    );

    float cold =
        1.0 - smoothstep(
            0.0,
            12.0,
            temperature
        );

    float hot = smoothstep(
        18.0,
        34.0,
        temperature
    );

    float lush = smoothstep(
        0.40,
        0.84,
        moisture
    );

    float tropical =
        hot * lush;

    float dryness =
        1.0 - smoothstep(
            0.16,
            0.58,
            moisture
        );

    dryness = clamp(
        dryness
        + hot * (1.0 - moisture) * 0.22,
        0.0,
        1.0
    );


    vec2 grassUV =
        p / 4.6;

    vec3 meadow = stochasticMaterial(
        uMeadowTexture,
        grassUV
    );

    vec3 wildGrass = stochasticMaterial(
        uWildTexture,
        rotateMaterial(p) / 5.3
    );

    vec3 dryGrass = stochasticMaterial(
        uDryTexture,
        rotateMaterial(p * 0.83) / 4.1
    );

    float wildCoverage = clamp(
        lush * 0.58
        + tropical * 0.30
        + (localMoisture - 0.5) * 0.60,
        0.0,
        1.0
    );

    vec3 grass = mix(
        meadow,
        wildGrass,
        wildCoverage
    );

    grass = mix(
        grass,
        dryGrass,
        dryness
    );

    vec3 temperateTint =
        vec3(0.84, 1.08, 0.81);

    vec3 coldTint =
        vec3(0.79, 0.91, 0.87);

    vec3 tropicalTint =
        vec3(0.64, 1.09, 0.70);

    vec3 dryTint =
        vec3(1.12, 0.96, 0.71);

    vec3 tint = mix(
        temperateTint,
        tropicalTint,
        tropical
    );

    tint = mix(
        tint,
        dryTint,
        dryness
    );

    tint = mix(
        tint,
        coldTint,
        cold
    );

    grass *= tint;


    float macroA =
        fbm(
            p * 0.0031
            + uClimateOffset.xz
        );

    float macroB =
        fbm(
            p * 0.013
            + uClimateOffset.xz * 0.71
        );

    float macroVariation =
        macroA * 0.62
        + macroB * 0.38;

    vec3 meadowColor =
        vec3(0.082, 0.165, 0.042);

    vec3 wetColor =
        vec3(0.036, 0.116, 0.039);

    vec3 dryColor =
        vec3(0.285, 0.208, 0.078);

    vec3 coldColor =
        vec3(0.105, 0.139, 0.078);

    vec3 distantColor = mix(
        meadowColor,
        wetColor,
        lush
    );

    distantColor = mix(
        distantColor,
        dryColor,
        dryness
    );

    distantColor = mix(
        distantColor,
        coldColor,
        cold
    );

    distantColor *=
        0.68
        + macroVariation * 0.68;

    distantColor *= mix(
        vec3(0.89, 0.96, 0.86),
        vec3(1.11, 1.04, 0.97),
        macroB
    );

    float distanceBlend = smoothstep(
        25.0,
        155.0,
        distanceToCamera
    );

    grass = mix(
        grass,
        distantColor,
        distanceBlend * 0.94
    );

    grass *=
        0.89
        + macroVariation * 0.24;

    float sparseVegetation =
        1.0 - smoothstep(
            0.055,
            0.24,
            moisture
        );

    float frozenGround =
        1.0 - smoothstep(
            -12.0,
            3.0,
            temperature
        );

    float exposedSoil =
        smoothstep(
            0.55,
            0.75,
            soilNoise * 0.72
            + macroB * 0.28
        );

    exposedSoil = clamp(
        exposedSoil
        + sparseVegetation * 0.89
        + frozenGround * 0.62
        + slope * 0.55,
        0.0,
        1.0
    );

    vec3 distantSoil =
        vec3(0.139, 0.093, 0.054)
        * (0.78 + macroVariation * 0.44);

    soil = mix(
        soil,
        distantSoil,
        distanceBlend * 0.88
    );

    return mix(
        grass,
        soil,
        exposedSoil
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


    vec3 soil = stochasticMaterial(
        uSoilTexture,
        p / 3.2
    );

    vec3 ground = climateGround(
        world,
        normal,
        distanceToCamera,
        patches,
        soilNoise,
        soil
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
