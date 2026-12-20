#version 450 core

in vec3 vStonePosition;
in vec3 vStoneNormal;
in vec3 vLocalPosition;

flat in vec4 vStoneAppearance;

in float vStoneHeight;

uniform sampler2D uRockTexture;
uniform vec3 uCameraPosition;

layout(location = 0) out vec4 FragColor;

const vec3 ROCK_SUN = normalize(vec3(0.394, 0.359, -0.846));

vec3 stoneTexture(vec3 position, vec3 normal)
{
    vec3 weights = pow(abs(normal), vec3(4.0));
    weights /= max(weights.x + weights.y + weights.z, 0.0001);

    vec3 x = texture(uRockTexture, position.zy).rgb;
    vec3 y = texture(uRockTexture, position.xz).rgb;
    vec3 z = texture(uRockTexture, position.xy).rgb;

    return x * weights.x + y * weights.y + z * weights.z;
}

void pgBeforeAtmosphereMain()
{
    vec3 smoothNormal = normalize(vStoneNormal);

    vec3 faceVector = cross(
        dFdx(vStonePosition),
        dFdy(vStonePosition)
    );

    float faceLength = length(faceVector);
    vec3 faceNormal = faceLength > 0.00000001
        ? faceVector / faceLength
        : smoothNormal;

    if (dot(faceNormal, smoothNormal) < 0.0)
    {
        faceNormal = -faceNormal;
    }

    float roughness = vStoneAppearance.w;
    vec3 normal = normalize(
        mix(smoothNormal, faceNormal, 0.30 + roughness * 0.45)
    );

    float seed = vStoneAppearance.x;

    vec3 coordinates =
        vLocalPosition * 1.65 +
        vec3(seed * 17.0, seed * 31.0, seed * 23.0);

    vec3 albedo = stoneTexture(coordinates, normal);

    float gray = dot(albedo, vec3(0.2126, 0.7152, 0.0722));
    albedo = mix(albedo, vec3(gray), 0.38);

    // Lift overly dark linear sRGB rock tones so distant boulders blend naturally.
    albedo = mix(albedo, vec3(0.265, 0.255, 0.232), 0.26);
    albedo *= 1.18;

    float warmth = vStoneAppearance.z;
    albedo *= vec3(
        1.0 + warmth,
        1.0 + warmth * 0.22,
        1.0 - warmth * 0.52
    );

    albedo *= vStoneAppearance.y;

    // Subtle earthy/mossy grounding right where rock meets grass.
    float baseBlend = 1.0 - smoothstep(0.02, 0.52, vStoneHeight);
    vec3 baseTint = mix(
        vec3(0.16, 0.14, 0.10),
        vec3(0.14, 0.18, 0.09),
        smoothstep(0.25, 0.85, seed)
    );
    albedo = mix(albedo, baseTint, baseBlend * 0.36);

    // Subtle lichen / dust on upward facing rock tops.
    float topMask = smoothstep(0.55, 0.96, normal.y) * smoothstep(0.25, 0.90, vStoneHeight);
    albedo = mix(albedo, vec3(0.22, 0.24, 0.18), topMask * 0.16);

    float ambientOcclusion = mix(
        0.58,
        1.0,
        smoothstep(-0.04, 0.58, vStoneHeight)
    );

    float diffuse = max(dot(normal, ROCK_SUN), 0.0);
    float skyLight = 0.78 + normal.y * 0.22;

    vec3 ambient = vec3(0.54, 0.60, 0.68) * skyLight;
    vec3 direct = vec3(1.05, 0.96, 0.82) * diffuse * 1.15;

    vec3 color = albedo * (ambient + direct) * ambientOcclusion;

    vec3 viewDirection = normalize(uCameraPosition - vStonePosition);
    vec3 halfVector = normalize(viewDirection + ROCK_SUN);

    float specular = pow(
        max(dot(normal, halfVector), 0.0),
        mix(36.0, 14.0, roughness)
    );

    color += vec3(mix(0.045, 0.015, roughness)) * specular * diffuse;

    // Aerial perspective haze matching world distance fog.
    float dist = length(uCameraPosition - vStonePosition);
    float meadowHaze = smoothstep(45.0, 150.0, dist) * 0.12;
    color = mix(color, vec3(0.23, 0.26, 0.18), meadowHaze);

    float fog = 1.0 - exp(-dist * dist * 0.000000085);
    color = mix(color, vec3(0.27, 0.42, 0.58), clamp(fog, 0.0, 1.0));

    color = pow(max(color, vec3(0.0)), vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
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
    pgBeforeAtmosphereMain();

    FragColor.rgb = pgApplyAtmosphere(FragColor.rgb, 1.0);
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


    float pgDepth = 1.0 / max(gl_FragCoord.w, 0.000001);

    vec3 pgPosition = vStonePosition;
    float pgSlope = 0.50;
    float pgStrength = 0.90;

    FragColor.rgb = pgReceiveDynamicShadow(
        FragColor.rgb,
        pgPosition,
        pgDepth,
        pgSlope,
        pgStrength
    );
}
