#version 450 core

in vec3 vColor;
in vec3 vNormal;

in float vAmbient;
in float vDistance;

in vec2 vLeaf;
in float vMaterial;

out vec4 FragColor;

const vec3 SUN = vec3(
    0.394,
    0.359,
    -0.846
);

float hash21(vec2 p)
{
    vec3 q = fract(
        vec3(p.xyx) *
        vec3(0.1031, 0.1030, 0.0973)
    );

    q += dot(q, q.yzx + 33.33);

    return fract((q.x + q.y) * q.z);
}

void main()
{
    vec3 normal = normalize(vNormal);

    if (!gl_FrontFacing)
        normal = -normal;

    vec3 lightDirection = normalize(SUN);

    float sunlight =
        max(dot(normal, lightDirection), 0.0);

    float backlight =
        max(dot(-normal, lightDirection), 0.0);

    float sky =
        clamp(normal.y * 0.5 + 0.5, 0.0, 1.0);

    vec3 base = vColor;

    float detail =
        1.0 - smoothstep(
            2.0,
            12.0,
            vDistance
        );

    float transmission = 0.085;

    if (vMaterial > 0.5 && vMaterial < 1.5)
    {
        float along = vLeaf.x;
        float lateral = abs(vLeaf.y);

        float centralVein =
            1.0 - smoothstep(
                0.015,
                0.105,
                lateral
            );

        float fibers =
            sin(vLeaf.y * 39.0 + along * 1.8)
                * 0.024 +
            sin(vLeaf.y * 77.0 - along * 2.3)
                * 0.012;

        float edge =
            smoothstep(0.73, 1.0, lateral);

        base *=
            1.0 +
            detail *
            (
                centralVein * 0.15 +
                fibers +
                edge * 0.055
            );

        base *= mix(
            vec3(0.89, 0.93, 0.84),
            vec3(1.07, 1.03, 0.96),
            along
        );

        transmission = 0.22;
    }
    else if (vMaterial > 1.5 && vMaterial < 2.5)
    {
        float grain = hash21(
            floor(vLeaf * vec2(125.0, 9.0))
        );

        base *=
            1.0 +
            (grain - 0.5) *
            0.25 *
            detail;

        transmission = 0.015;
    }
    else if (vMaterial > 2.5)
    {
        float strand =
            sin(
                vLeaf.x * 81.0 +
                vLeaf.y * 12.0
            );

        base *= 1.0 + strand * 0.075 * detail;

        transmission = 0.19;
    }

    vec3 ambientLight = mix(
        vec3(0.42, 0.44, 0.39),
        vec3(0.69, 0.74, 0.78),
        sky
    );

    vec3 directLight =
        vec3(1.00, 0.945, 0.83)
        * sunlight * 0.53;

    vec3 transmitted =
        vec3(0.93, 1.00, 0.73)
        * backlight
        * transmission;

    vec3 color =
        base *
        (ambientLight + directLight + transmitted)
        * vAmbient;

    float distanceBlend =
        smoothstep(24.0, 80.0, vDistance);

    float luminance =
        dot(color, vec3(0.2126, 0.7152, 0.0722));

    color = mix(
        color,
        vec3(luminance),
        distanceBlend * 0.17
    );

    color = mix(
        color,
        vec3(0.32, 0.42, 0.51),
        distanceBlend * 0.025
    );

    color = pow(
        max(color, vec3(0.0)),
        vec3(1.0 / 2.2)
    );

    FragColor = vec4(color, 1.0);
}
