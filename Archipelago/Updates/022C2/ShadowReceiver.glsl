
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
