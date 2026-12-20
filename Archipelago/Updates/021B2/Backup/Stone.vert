#version 450 core

layout(location = 0) in vec3 aPosition;

layout(location = 1) in vec4 aPositionRadius;
layout(location = 2) in vec4 aProportionsAngle;
layout(location = 3) in vec4 aAppearance;
layout(location = 4) in vec4 aGroundNormal;

uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vStonePosition;
out vec3 vStoneNormal;
out vec3 vLocalPosition;

flat out vec4 vStoneAppearance;

out float vStoneHeight;

mat3 stoneBasis(vec3 up)
{
    vec3 tangent = normalize(
        cross(up, vec3(0.0, 0.0, 1.0))
    );

    vec3 forward = normalize(
        cross(tangent, up)
    );

    return mat3(tangent, up, forward);
}

void main()
{
    vec3 p = aPosition;

    float seed = aAppearance.x * 63.81;
    float roughness = aAppearance.w;

    float broad =
        sin(dot(p, vec3(2.1, 3.4, 1.7)) + seed)
        * 0.115;

    float middle =
        sin(dot(p, vec3(-4.3, 2.7, 5.8))
        + seed * 1.72)
        * 0.065;

    float fine =
        sin(dot(p, vec3(8.7, -6.3, 9.1))
        + seed * 2.37)
        * 0.032;

    float deformation =
        1.0 +
        (broad + middle + fine) * roughness;

    float exponent = mix(
        1.0,
        0.78,
        roughness
    );

    p = sign(p) * pow(
        abs(p),
        vec3(exponent)
    );

    p *= deformation;

    p.x +=
        p.y * sin(seed * 0.83) *
        0.13 * roughness;

    p.z +=
        p.y * cos(seed * 0.61) *
        0.13 * roughness;

    p.y = min(
        p.y,
        0.82 + 0.17 * sin(seed + 1.4)
    );

    vec3 proportions = aProportionsAngle.xyz;

    float angle = aProportionsAngle.w;

    float c = cos(angle);
    float s = sin(angle);

    mat3 rotation = mat3(
        c, 0.0, -s,
        0.0, 1.0, 0.0,
        s, 0.0, c
    );

    vec3 up = normalize(
        mix(
            vec3(0.0, 1.0, 0.0),
            aGroundNormal.xyz,
            0.78
        )
    );

    mat3 basis = stoneBasis(up);

    vec3 local =
        p *
        proportions *
        aPositionRadius.w;

    vec3 world =
        aPositionRadius.xyz +
        basis * rotation * local;

    vec3 smoothNormal = normalize(
        basis *
        rotation *
        (aPosition / max(proportions, vec3(0.05)))
    );

    vStonePosition = world;
    vStoneNormal = smoothNormal;

    vLocalPosition = local;

    vStoneAppearance = aAppearance;

    vStoneHeight =
        (world.y - aGroundNormal.w) /
        max(
            aPositionRadius.w * proportions.y,
            0.01
        );

    gl_Position =
        uProjection *
        uView *
        vec4(world, 1.0);
}
