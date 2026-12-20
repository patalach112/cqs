#version 450 core

in vec3 vGrassColor;

in float vLight;
in float vBladeHeight;
in float vDistance;

layout(location = 0) out vec4 FragColor;

void main()
{
    float h = clamp(
        vBladeHeight,
        0.0,
        1.0
    );

    float distanceBlend = smoothstep(
        3.0,
        28.0,
        vDistance
    );

    float nearOcclusion = mix(
        0.73,
        1.0,
        smoothstep(
            0.0,
            0.85,
            h
        )
    );

    float farOcclusion = mix(
        0.89,
        1.0,
        h
    );

    float rootOcclusion = mix(
        nearOcclusion,
        farOcclusion,
        distanceBlend
    );

    vec3 color =
        vGrassColor *
        vLight *
        rootOcclusion;

    vec3 lowerTint = vec3(
        0.96,
        0.98,
        0.94
    );

    vec3 upperTint = vec3(
        1.055,
        1.045,
        0.985
    );

    color *= mix(
        lowerTint,
        upperTint,
        h
    );

    float tipLight =
        smoothstep(0.62, 1.0, h);

    color += vec3(
        0.005,
        0.007,
        0.002
    ) * tipLight;

    float luminance = dot(
        color,
        vec3(
            0.2126,
            0.7152,
            0.0722
        )
    );

    color = mix(
        color,
        vec3(luminance),
        distanceBlend * 0.075
    );

    color = pow(
        max(color, vec3(0.0)),
        vec3(1.0 / 2.2)
    );

    FragColor = vec4(color, 1.0);
}
