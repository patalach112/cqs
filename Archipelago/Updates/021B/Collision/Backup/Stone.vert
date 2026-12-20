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
    vec3 reference = abs(up.z) < 0.9
        ? vec3(0.0, 0.0, 1.0)
        : vec3(1.0, 0.0, 0.0);

    vec3 tangent = normalize(cross(up, reference));
    vec3 forward = normalize(cross(tangent, up));

    return mat3(tangent, up, forward);
}

void main()
{
    vec3 p = normalize(aPosition);

    float seed = aAppearance.x * 63.81;
    float roughness = aAppearance.w;

    // 3 deterministic geological cleavage planes (replaces boxy superellipsoid).
    vec3 n1 = normalize(vec3(
        sin(seed * 1.13),
        0.35 + 0.55 * abs(cos(seed * 0.71)),
        cos(seed * 1.13)
    ));

    vec3 n2 = normalize(vec3(
        cos(seed * 2.17),
        0.15 + 0.45 * sin(seed * 1.49),
        -sin(seed * 2.17)
    ));

    vec3 n3 = normalize(vec3(
        -sin(seed * 3.07),
        -0.18 + 0.48 * cos(seed * 2.63),
        cos(seed * 3.07)
    ));

    float cutStrength = mix(0.16, 0.60, roughness);

    float cut1 = mix(0.86, 0.62, fract(aAppearance.x * 13.7));
    float cut2 = mix(0.88, 0.66, fract(aAppearance.x * 29.3));
    float cut3 = mix(0.90, 0.70, fract(aAppearance.x * 47.9));

    float d1 = dot(p, n1);
    if (d1 > cut1) p -= n1 * (d1 - cut1) * cutStrength;

    float d2 = dot(p, n2);
    if (d2 > cut2) p -= n2 * (d2 - cut2) * cutStrength;

    float d3 = dot(p, n3);
    if (d3 > cut3) p -= n3 * (d3 - cut3) * (cutStrength * 0.85);

    float broad =
        sin(dot(p, vec3(2.3, 3.1, 1.9)) + seed) * 0.105;

    float middle =
        sin(dot(p, vec3(-4.6, 2.9, 5.4)) + seed * 1.72) * 0.052;

    float fine =
        sin(dot(p, vec3(9.1, -6.7, 8.3)) + seed * 2.37) * 0.022;

    float ridge =
        1.0 - abs(sin(dot(p, vec3(3.4, 2.1, -2.9)) + seed * 0.91));

    float displacement =
        1.0 + (broad + middle + fine + (ridge - 0.5) * 0.08) *
        (0.45 + roughness * 0.75);

    p *= clamp(displacement, 0.76, 1.18);

    p.x += p.y * sin(seed * 0.83) * 0.11 * roughness;
    p.z += p.y * cos(seed * 0.61) * 0.11 * roughness;

    vec3 proportions = aProportionsAngle.xyz;
    float angle = aProportionsAngle.w;

    float c = cos(angle);
    float s = sin(angle);

    mat3 rotation = mat3(
        c, 0.0, -s,
        0.0, 1.0, 0.0,
        s, 0.0, c
    );

    vec3 up = normalize(mix(
        vec3(0.0, 1.0, 0.0),
        aGroundNormal.xyz,
        0.78
    ));

    mat3 basis = stoneBasis(up);

    vec3 local = p * proportions * aPositionRadius.w;
    vec3 world = aPositionRadius.xyz + basis * rotation * local;

    vec3 smoothNormal = normalize(
        basis * rotation * (aPosition / max(proportions, vec3(0.05)))
    );

    vStonePosition = world;
    vStoneNormal = smoothNormal;
    vLocalPosition = local;
    vStoneAppearance = aAppearance;

    vStoneHeight =
        (world.y - aGroundNormal.w) /
        max(aPositionRadius.w * proportions.y, 0.01);

    gl_Position = uProjection * uView * vec4(world, 1.0);
}
