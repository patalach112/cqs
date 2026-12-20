#version 450 core

in vec3 vColor;
in vec3 vNormal;
in float vAmbient;
in float vDistance;
in vec3 vLeafUV;

layout(location = 0) out vec4 fragColor;

void pgBeforeAtmosphereMain()
{
    vec3 normal = normalize(vNormal);

    vec3 sun =
        normalize(vec3(0.394, 0.359, -0.846));

    float direct =
        max(dot(normal, sun), 0.0);

    float backlight =
        max(dot(-normal, sun), 0.0);

    float sky =
        0.5 + 0.5 * normal.y;

    vec3 ambient =
        mix(
            vec3(0.48, 0.51, 0.45),
            vec3(0.77, 0.81, 0.84),
            sky
        );

    vec3 sunlight =
        vec3(1.0, 0.956, 0.835)
        * direct * 0.47;

    vec3 transmission =
        vec3(0.21, 0.25, 0.15)
        * backlight;

    vec3 color =
        vColor *
        (ambient + sunlight + transmission)
        * vAmbient;

    // PELAGOS LEAF MATERIAL V2

    if (vLeafUV.z > 0.5)
    {
        float along =
            clamp(vLeafUV.x, 0.0, 1.0);

        float lateral =
            clamp(vLeafUV.y, -1.0, 1.0);

        float edge = abs(lateral);

        float detail =
            1.0 -
            smoothstep(
                1.5,
                8.5,
                vDistance
            );

        float mainVein =
            1.0 -
            smoothstep(
                0.014,
                0.058,
                edge
            );

        float veinPhase =
            along * 5.0 -
            edge * 0.81;

        float veinDistance =
            abs(fract(veinPhase) - 0.5);

        float sideVeins =
            1.0 -
            smoothstep(
                0.012,
                0.052,
                veinDistance
            );

        sideVeins *=
            smoothstep(0.03, 0.18, edge) *
            (1.0 - smoothstep(0.78, 1.0, edge));

        float pigmentation =
            sin(
                along * 18.1 +
                lateral * 7.6
            ) *
            sin(
                along * 9.7 -
                lateral * 13.2
            );

        color *=
            1.0 +
            pigmentation * 0.038 * detail;

        color *=
            1.0 +
            mainVein * 0.19 * detail;

        color *=
            1.0 +
            sideVeins * 0.075 * detail;

        color *=
            1.0 +
            smoothstep(0.67, 1.0, edge)
            * 0.075;

        color +=
            vColor *
            backlight *
            vec3(0.065, 0.105, 0.027);

        color *=
            mix(0.92, 1.025, along);
    }

    float distanceBlend =
        smoothstep(18.0, 55.0, vDistance);

    float luminance =
        dot(
            color,
            vec3(0.2126, 0.7152, 0.0722)
        );

    color =
        mix(
            color,
            vec3(luminance),
            distanceBlend * 0.18
        );

    color =
        pow(
            max(color, vec3(0.0)),
            vec3(1.0 / 2.2)
        );

    fragColor = vec4(color, 1.0);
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

    fragColor.rgb = pgApplyAtmosphere(fragColor.rgb, 1.0);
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

    vec3 pgPosition = pgCameraTime.xyz + pgAtmosphereRay() * pgDepth;
    float pgSlope = 0.50;
    float pgStrength = 0.92;

    fragColor.rgb = pgReceiveDynamicShadow(
        fragColor.rgb,
        pgPosition,
        pgDepth,
        pgSlope,
        pgStrength
    );
}
