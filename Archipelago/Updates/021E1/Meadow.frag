#version 450 core

in vec3 vColor;
in vec3 vNormal;
in float vAmbient;
in float vDistance;
in vec3 vLeafUV;

layout(location = 0) out vec4 fragColor;

void main()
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
