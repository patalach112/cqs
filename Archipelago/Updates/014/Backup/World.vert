#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aColor;

uniform mat4 uView;
uniform mat4 uProjection;
uniform float uTime;
uniform int uOcean;
uniform sampler2D uHeightMap;
out vec3 vRiverData;
out float vEstuary;

out vec3 vWorldPosition;
out vec3 vNormal;
out vec3 vColor;

void wave(
    in vec2 p,
    in vec2 direction,
    in float frequency,
    in float amplitude,
    in float speed,
    inout float height,
    inout vec2 gradient
)
{
    vec2 d = normalize(direction);

    float phase =
        dot(p, d) * frequency
        + uTime * speed;

    height += sin(phase) * amplitude;

    gradient +=
        d * cos(phase)
        * amplitude * frequency;
}

void main()
{
    vRiverData = aColor;
    vEstuary = uOcean == 3 ? aNormal.x : 0.0;

    if (uOcean == 2)
    {
        vec2 p = vec2(
            (gl_VertexID << 1) & 2,
            gl_VertexID & 2
        ) * 2.0 - 1.0;

        vec4 ray =
            inverse(uProjection)
            * vec4(p, 1.0, 1.0);

        vWorldPosition =
            transpose(mat3(uView))
            * ray.xyz;

        vNormal = vec3(0.0, 1.0, 0.0);
        vColor = vec3(1.0);

        gl_Position = vec4(
            p,
            1.0,
            1.0
        );

        return;
    }

    vec3 position = aPosition;
    vec3 normal = aNormal;

    if (uOcean == 3)
        normal = vec3(0.0, 1.0, 0.0);

    if (uOcean == 1)
    {
        float height = 0.0;
        vec2 gradient = vec2(0.0);

        wave(
            position.xz,
            vec2(1.0, 0.37),
            0.074, 0.25, 0.82,
            height, gradient
        );

        wave(
            position.xz,
            vec2(0.31, 1.0),
            0.115, 0.16, 1.17,
            height, gradient
        );

        wave(
            position.xz,
            vec2(-0.65, 0.82),
            0.172, 0.095, 1.43,
            height, gradient
        );

        wave(
            position.xz,
            vec2(0.74, -0.45),
            0.24, 0.055, 1.8,
            height, gradient
        );

        wave(
            position.xz,
            vec2(0.91, 0.15),
            0.035, 0.32, 0.61,
            height, gradient
        );


        vec2 heightUV =
            position.xz / 3456.0 + 0.5;

        float shoreAttenuation = 1.0;

        if (
            all(greaterThanEqual(heightUV, vec2(0.0))) &&
            all(lessThanEqual(heightUV, vec2(1.0)))
        )
        {
            vec2 dimensions =
                vec2(textureSize(uHeightMap, 0));

            heightUV =
                (
                    heightUV * (dimensions - 1.0)
                    + 0.5
                ) / dimensions;

            float ground =
                textureLod(
                    uHeightMap,
                    heightUV,
                    0.0
                ).r;

            float depth =
                max(-ground, 0.0);

            shoreAttenuation =
                mix(
                    0.055,
                    1.0,
                    smoothstep(0.25, 8.0, depth)
                );
        }

        height *= shoreAttenuation;
        gradient *= shoreAttenuation;

        position.y = height;

        normal = normalize(
            vec3(
                -gradient.x,
                1.0,
                -gradient.y
            )
        );
    }

    vWorldPosition = position;
    vNormal = normal;
    vColor = aColor;

    gl_Position =
        uProjection
        * uView
        * vec4(position, 1.0);
}
