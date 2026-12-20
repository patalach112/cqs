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
        0.56,
        1.0,
        smoothstep(0.0, 0.76, h)
    );

    vec3 color =
        vGrassColor *
        vLight *
        rootOcclusion;

    color *= mix(
        vec3(0.91, 0.94, 0.86),
        vec3(1.10, 1.075, 0.95),
        h
    );

    float tipLight =
        smoothstep(0.66, 1.0, h);

    color += vec3(
        0.009,
        0.012,
        0.003
    ) * tipLight;

    float distanceLighting = mix(
        1.0,
        1.09,
        smoothstep(
            12.0,
            65.0,
            vDistance
        )
    );

    color *= distanceLighting;

    color = pow(
        max(color, vec3(0.0)),
        vec3(1.0 / 2.2)
    );

    FragColor = vec4(color, 1.0);
}
