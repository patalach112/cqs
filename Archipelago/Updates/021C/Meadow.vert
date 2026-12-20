#version 450 core

layout(location = 0) in vec4 aRootHeight;
layout(location = 1) in vec4 aAppearance;
layout(location = 2) in vec4 aVariation;

uniform mat4 uView;
uniform mat4 uProjection;

uniform vec3 uCameraPosition;
uniform float uTime;

out vec3 vColor;
out vec3 vNormal;
out float vAmbient;
out float vDistance;

const float PI = 3.14159265359;
const float TAU = 6.28318530718;

vec2 direction(float angle)
{
    return vec2(cos(angle), sin(angle));
}

vec3 horizontal(float angle)
{
    return vec3(cos(angle), 0.0, sin(angle));
}

vec3 plantOffset(
    float fraction,
    float height,
    float rotation,
    float phase,
    float lean,
    vec3 root)
{
    vec2 wind = vec2(0.872, 0.489);

    float wave =
        sin(
            root.x * 0.52 +
            root.z * 0.31 +
            uTime * 1.75 +
            phase * 0.24
        );

    float gust =
        sin(
            root.x * 0.095 -
            root.z * 0.073 +
            uTime * 0.84
        );

    float flutter =
        sin(uTime * 3.1 + phase);

    float amount =
        0.075 +
        wave * 0.046 +
        gust * 0.034 +
        flutter * 0.012;

    vec2 offset =
        direction(rotation) * lean +
        wind * amount;

    return vec3(
        offset.x * height * fraction,
        height * fraction,
        offset.y * height * fraction
    );
}

void main()
{
    vec3 root = aRootHeight.xyz;

    int species = int(aAppearance.x + 0.5);

    float rotation = aAppearance.y;
    float flowerScale = aAppearance.z;
    float colorSeed = aAppearance.w;

    float phase = aVariation.x;
    float lean = aVariation.y;
    float leafScale = aVariation.z;
    float tint = aVariation.w;

    float distanceToCamera =
        distance(root, uCameraPosition);

    float visibility =
        1.0 -
        smoothstep(37.0, 55.0, distanceToCamera);

    if (visibility < 0.002)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        vColor = vec3(0.0);
        vNormal = vec3(0.0, 1.0, 0.0);
        vAmbient = 0.0;
        vDistance = distanceToCamera;
        return;
    }

    float height =
        aRootHeight.w * visibility;

    int id = gl_VertexID;

    int quadCorners[6] =
        int[6](0, 1, 2, 2, 1, 3);

    vec3 green =
        mix(
            vec3(0.042, 0.090, 0.021),
            vec3(0.121, 0.218, 0.048),
            tint
        );

    vec3 color = green;

    vec3 normal = vec3(0.0, 1.0, 0.0);

    vec3 world = root;

    float ambient = 1.0;

    vec3 top =
        root +
        plantOffset(
            1.0,
            height,
            rotation,
            phase,
            lean,
            root
        );

    if (id < 12)
    {
        int plane = id / 6;

        int corner = quadCorners[id % 6];

        float f = corner >= 2 ? 1.0 : 0.0;

        float side =
            (corner == 0 || corner == 2)
            ? -1.0
            : 1.0;

        float angle =
            rotation + float(plane) * PI * 0.5;

        float width =
            mix(0.00225, 0.00125, f)
            * visibility;

        vec3 across = horizontal(angle);

        world =
            mix(root, top, f)
            + across * side * width;

        color =
            green * mix(0.67, 1.0, f);

        normal =
            normalize(
                cross(
                    across,
                    vec3(0.0, 1.0, 0.0)
                )
            );

        ambient = mix(0.67, 1.0, f);
    }
    else if (id < 36)
    {
        int local = id - 12;

        int leaf = local / 6;

        int corner = local % 6;

        float leafIndex = float(leaf);

        float angle =
            rotation +
            leafIndex * 2.39996323;

        float baseFraction =
            species == 3
            ? 0.10 + leafIndex * 0.075
            : 0.17 + leafIndex * 0.125;

        vec3 base =
            mix(root, top, baseFraction);

        vec3 forward = horizontal(angle);

        vec3 across =
            horizontal(angle + PI * 0.5);

        float length =
            height *
            (species == 3 ? 0.88 : 0.34)
            * leafScale;

        float width =
            length *
            (species == 3 ? 0.33 : 0.22);

        vec3 tip =
            base +
            forward * length +
            vec3(0.0, length * 0.28, 0.0);

        vec3 middle =
            base +
            forward * length * 0.43 +
            vec3(0.0, length * 0.31, 0.0);

        vec3 left = middle - across * width;
        vec3 right = middle + across * width;

        if (corner == 0 || corner == 3)
            world = base;
        else if (corner == 1)
            world = left;
        else if (corner == 2 || corner == 4)
            world = tip;
        else
            world = right;

        color =
            green *
            (0.89 + 0.22 * colorSeed);

        if (species == 3)
            color *= vec3(0.83, 1.12, 0.94);

        normal =
            normalize(
                vec3(0.0, 1.0, 0.0)
                - forward * 0.32
            );

        ambient = 0.82 + baseFraction * 0.17;
    }
    else
    {
        if (species == 3)
        {
            gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
            vColor = vec3(0.0);
            vNormal = vec3(0.0, 1.0, 0.0);
            vAmbient = 0.0;
            vDistance = distanceToCamera;
            return;
        }

        float flowerRadius =
            species == 0 ? 0.034 :
            species == 1 ? 0.025 :
            0.030;

        flowerRadius *= flowerScale * visibility;

        vec3 flowerNormal =
            normalize(
                vec3(
                    cos(rotation) * 0.32,
                    1.0,
                    sin(rotation) * 0.32
                )
            );

        vec3 axisX =
            normalize(
                cross(
                    flowerNormal,
                    vec3(0.0, 0.0, 1.0)
                )
            );

        vec3 axisZ =
            normalize(
                cross(axisX, flowerNormal)
            );

        if (id < 84)
        {
            int local = id - 36;

            int petal = local / 6;

            int corner = local % 6;

            float angle =
                rotation +
                float(petal) * TAU / 8.0;

            vec3 radial =
                cos(angle) * axisX +
                sin(angle) * axisZ;

            vec3 tangent =
                -sin(angle) * axisX +
                cos(angle) * axisZ;

            float sizeVariation =
                0.91 +
                0.09 * sin(
                    float(petal) * 7.81 + phase
                );

            float radius =
                flowerRadius * sizeVariation;

            vec3 base =
                top + radial * radius * 0.18;

            vec3 middle =
                top +
                radial * radius * 0.67 +
                flowerNormal * radius * 0.08;

            vec3 tip =
                top +
                radial * radius +
                flowerNormal * radius * 0.17;

            vec3 left =
                middle - tangent * radius * 0.245;

            vec3 right =
                middle + tangent * radius * 0.245;

            if (corner == 0 || corner == 3)
                world = base;
            else if (corner == 1)
                world = left;
            else if (corner == 2 || corner == 4)
                world = tip;
            else
                world = right;

            if (species == 0)
            {
                color =
                    mix(
                        vec3(0.57, 0.59, 0.53),
                        vec3(0.91, 0.89, 0.79),
                        colorSeed
                    );
            }
            else if (species == 1)
            {
                color =
                    mix(
                        vec3(0.66, 0.35, 0.018),
                        vec3(0.94, 0.66, 0.055),
                        colorSeed
                    );
            }
            else
            {
                color =
                    mix(
                        vec3(0.125, 0.074, 0.36),
                        vec3(0.36, 0.24, 0.65),
                        colorSeed
                    );
            }

            color *=
                0.94 +
                0.06 * sin(
                    float(petal) * 2.4 + phase
                );

            normal =
                normalize(
                    flowerNormal +
                    radial * 0.12
                );

            ambient = 1.0;
        }
        else
        {
            int local = id - 84;

            int triangle = local / 3;
            int corner = local % 3;

            float angle =
                TAU *
                float(triangle + max(corner - 1, 0))
                / 8.0;

            vec3 radial =
                cos(angle) * axisX +
                sin(angle) * axisZ;

            float radius =
                flowerRadius * 0.285;

            world =
                top +
                flowerNormal * radius * 0.18;

            if (corner != 0)
                world += radial * radius;

            color =
                species == 1
                ? vec3(0.38, 0.135, 0.019)
                : vec3(0.79, 0.405, 0.033);

            normal = flowerNormal;

            ambient = 0.96;
        }
    }

    vColor = color;
    vNormal = normal;
    vAmbient = ambient;
    vDistance = distanceToCamera;

    gl_Position =
        uProjection *
        uView *
        vec4(world, 1.0);
}
