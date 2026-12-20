#version 450 core

in vec2 vQuadUV;
in vec2 vOffset;
in vec4 vParams;

layout(location = 0) out vec4 FragColor;

void main()
{
    float r = max(vParams.x, 0.01);
    float tail = max(vParams.y, 0.01);
    float baseRadius = vParams.z;
    float dist = vParams.w;

    // Tight ambient occlusion directly under the stone.
    vec2 aoCoord = vOffset / (r * 1.25);
    float ao = exp(-dot(aoCoord, aoCoord) * 2.6) * 0.56;

    // Elongated soft directional shadow cast away from sun.
    float castCenter = tail * 0.52;
    float castHalfX = r * 0.92 + tail * 0.52;
    float castHalfY = r * 1.02;

    vec2 castCoord = vec2(
        (vOffset.x - castCenter) / castHalfX,
        vOffset.y / castHalfY
    );

    float castFalloff = 1.0 - smoothstep(0.22, 1.0, length(castCoord));
    float tipFade = 1.0 - smoothstep(0.0, r + tail, max(vOffset.x, 0.0)) * 0.42;
    float castShadow = castFalloff * castFalloff * tipFade * 0.42;

    vec2 border = 1.0 - smoothstep(0.84, 1.0, abs(vQuadUV));
    float edgeMask = border.x * border.y;

    float maxShadowDist = clamp(16.0 + baseRadius * 150.0, 18.0, 110.0);
    float distFade = 1.0 - smoothstep(maxShadowDist * 0.65, maxShadowDist, dist);

    float alpha = clamp(max(ao, castShadow) * edgeMask * distFade, 0.0, 0.62);

    if (alpha < 0.004)
    {
        discard;
    }

    FragColor = vec4(0.035, 0.045, 0.025, alpha);
}
