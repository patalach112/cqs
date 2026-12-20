#version 450 core

// ============================================================
// PELAGOS ENGINE
// NATURAL COLOR PIPELINE V1
// ============================================================

in vec2 vUV;

layout(location = 0) out vec4 FragColor;

uniform sampler2D uScene;
uniform int uMode;

float luminance(vec3 color)
{
    return dot(
        color,
        vec3(0.2126, 0.7152, 0.0722)
    );
}

vec3 naturalContrast(vec3 color)
{
    float y = luminance(color);

    float curve =
        y * (1.0 - y) * (2.0 * y - 1.0);

    float target =
        y + curve * 0.245;

    return color + vec3(target - y);
}

vec3 naturalColorBalance(vec3 color)
{
    float y =
        clamp(luminance(color), 0.0, 1.0);

    float shadow =
        (1.0 - smoothstep(0.08, 0.55, y)) *
        smoothstep(0.0, 0.12, y);

    float highlight =
        smoothstep(0.46, 0.87, y) *
        (1.0 - smoothstep(0.90, 1.0, y));

    vec3 shadowTint =
        vec3(-0.004, 0.001, 0.009);

    vec3 sunTint =
        vec3(0.010, 0.004, -0.006);

    color += shadowTint * shadow;
    color += sunTint * highlight;

    return color;
}

vec3 naturalSaturation(vec3 color)
{
    float y = luminance(color);

    float maximum =
        max(color.r, max(color.g, color.b));

    float minimum =
        min(color.r, min(color.g, color.b));

    float chroma = maximum - minimum;

    float muted =
        1.0 - smoothstep(0.08, 0.45, chroma);

    float saturation =
        1.0 + 0.055 * muted;

    float greenDominance =
        max(
            color.g - max(color.r, color.b),
            0.0
        );

    float strongGreen =
        smoothstep(0.10, 0.32, greenDominance);

    saturation -= strongGreen * 0.065;

    return mix(
        vec3(y),
        color,
        saturation
    );
}

vec3 protectHighlights(vec3 color)
{
    float peak =
        max(color.r, max(color.g, color.b));

    if (peak > 0.95)
    {
        float excess = peak - 0.95;

        float compressed =
            0.95 +
            excess /
            (1.0 + excess * 2.0);

        color *=
            compressed / max(peak, 0.0001);
    }

    return color;
}


vec3 adaptiveSharpen(vec2 uv, vec3 center)
{
    vec2 texel =
        1.0 / vec2(textureSize(uScene, 0));

    vec3 north = texture(
        uScene,
        uv + vec2(0.0, texel.y)
    ).rgb;

    vec3 south = texture(
        uScene,
        uv - vec2(0.0, texel.y)
    ).rgb;

    vec3 east = texture(
        uScene,
        uv + vec2(texel.x, 0.0)
    ).rgb;

    vec3 west = texture(
        uScene,
        uv - vec2(texel.x, 0.0)
    ).rgb;

    vec3 localAverage =
        (north + south + east + west) * 0.25;

    vec3 localMinimum =
        min(
            center,
            min(
                min(north, south),
                min(east, west)
            )
        );

    vec3 localMaximum =
        max(
            center,
            max(
                max(north, south),
                max(east, west)
            )
        );

    float range =
        luminance(localMaximum - localMinimum);

    float flatProtection =
        smoothstep(0.009, 0.055, range);

    float edgeProtection =
        1.0 - smoothstep(0.20, 0.65, range);

    float strength =
        0.34 *
        flatProtection *
        mix(0.20, 1.0, edgeProtection);

    vec3 detail =
        center - localAverage;

    vec3 correction =
        clamp(
            detail * strength,
            vec3(-0.032),
            vec3(0.032)
        );

    vec3 sharpened =
        center + correction;

    vec3 allowance =
        (localMaximum - localMinimum) * 0.055;

    return clamp(
        sharpened,
        localMinimum - allowance,
        localMaximum + allowance
    );
}

void main()
{
    vec3 original =
        texture(uScene, vUV).rgb;

    vec3 color = original;

    if (uMode == 2 || uMode == 3)
        color = adaptiveSharpen(vUV, color);

    color = naturalContrast(color);

    color = naturalColorBalance(color);

    color = naturalSaturation(color);

    color = protectHighlights(color);

    color = clamp(color, 0.0, 1.0);

    if (uMode == 3)
    {
        if (vUV.x < 0.5)
            color = original;

        float pixelWidth =
            1.0 / float(textureSize(uScene, 0).x);

        if (abs(vUV.x - 0.5) < pixelWidth)
            color = vec3(0.90);
    }

    FragColor = vec4(color, 1.0);
}
