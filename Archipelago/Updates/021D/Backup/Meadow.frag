#version 450 core

in vec3 vColor;
in vec3 vNormal;
in float vAmbient;
in float vDistance;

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
