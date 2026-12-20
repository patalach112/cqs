#version 450 core

layout(location = 0) in vec2 aCorner;

layout(location = 1) in vec4 aPositionRadius;
layout(location = 2) in vec4 aProportionsAngle;
layout(location = 3) in vec4 aAppearance;
layout(location = 4) in vec4 aGroundNormal;

uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCameraPosition;

out vec2 vQuadUV;
out vec2 vOffset;
out vec4 vParams;

const vec3 ROCK_SUN = normalize(vec3(0.394, 0.359, -0.846));

void main()
{
    float baseRadius = aPositionRadius.w;
    float footprintR = baseRadius * max(aProportionsAngle.x, aProportionsAngle.z);
    float groundY = aGroundNormal.w;
    vec3 normal = normalize(aGroundNormal.xyz);

    float stoneTop = (aPositionRadius.y + baseRadius * aProportionsAngle.y) - groundY;
    float visH = max(stoneTop, baseRadius * 0.25);

    vec2 sunDir = normalize(-ROCK_SUN.xz);
    vec2 sunSide = vec2(-sunDir.y, sunDir.x);

    float tail = clamp(visH * 1.35, footprintR * 0.55, footprintR * 2.40);

    float back = -footprintR * 1.30;
    float front = footprintR * 1.15 + tail;

    float along = mix(back, front, aCorner.x * 0.5 + 0.5);
    float across = aCorner.y * (footprintR * 1.40);

    vec2 offsetXZ = sunDir * along + sunSide * across;

    float offsetY = -dot(normal.xz, offsetXZ) / max(normal.y, 0.35);
    float lift = clamp(footprintR * 0.03, 0.015, 0.042);

    vec3 centerGround = vec3(aPositionRadius.x, groundY, aPositionRadius.z);
    vec3 world = vec3(
        centerGround.x + offsetXZ.x,
        groundY + offsetY + lift,
        centerGround.z + offsetXZ.y
    );

    float dist = length(uCameraPosition - centerGround);

    vQuadUV = aCorner;
    vOffset = vec2(along, across);
    vParams = vec4(footprintR, tail, baseRadius, dist);

    gl_Position = uProjection * uView * vec4(world, 1.0);
}
