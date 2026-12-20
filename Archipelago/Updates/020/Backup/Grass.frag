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

    float rootOcclusion = mix(
        0.46,
        1.0,
        smoothstep(0.0, 0.82, h)
    );

    vec3 color =
        vGrassColor *
        vLight *
        rootOcclusion;

    color *= mix(
        vec3(0.88, 0.92, 0.82),
        vec3(1.12, 1.10, 0.93),
        h
    );

    float tipLight =
        smoothstep(0.68, 1.0, h);

    color += vec3(
        0.018,
        0.022,
        0.006
    ) * tipLight;

    float distanceShade = mix(
        1.0,
        0.93,
        smoothstep(18.0, 37.0, vDistance)
    );

    color *= distanceShade;

    color = pow(
        max(color, vec3(0.0)),
        vec3(1.0 / 2.2)
    );

    FragColor = vec4(color, 1.0);
}
