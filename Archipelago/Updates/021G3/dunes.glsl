
// ============================================================
// PELAGOS ENGINE
// COASTAL VEGETATION V2
// Procedural dune grass geometry
// ============================================================

float pgDuneHash(float v)
{
    v = fract(v * 0.1031);
    v *= v + 33.33;
    v *= v + v;
    return fract(v);
}

vec3 pgDuneNormal(vec3 value)
{
    float d = dot(value, value);

    if (d < 0.00000001)
        return vec3(0.0, 1.0, 0.0);

    return value * inversesqrt(d);
}

vec3 pgDuneWind(
    vec3 root,
    float height,
    float phase,
    float individual)
{
    float wave = sin(
        root.x * 0.245 +
        root.z * 0.139 -
        uTime * 1.72 +
        phase
    );

    float gust = sin(
        root.x * 0.071 +
        root.z * 0.104 -
        uTime * 0.83
    );

    float flutter = sin(
        uTime * 4.35 +
        phase * 2.0 +
        individual * 6.2831853
    );

    float strength =
        0.095 +
        wave * 0.050 +
        gust * 0.036 +
        flutter * 0.012;

    return vec3(0.872, 0.0, 0.489) *
        height * strength;
}

void pgRenderDuneGrass()
{
    vec3 root = aRootHeight.xyz;

    float distanceToCamera =
        length(uCameraPosition - root);

    float visibility =
        1.0 - smoothstep(
            63.0,
            80.0,
            distanceToCamera
        );

    if (visibility < 0.002)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);

        vColor = vec3(0.0);
        vNormal = vec3(0.0, 1.0, 0.0);
        vAmbient = 1.0;
        vDistance = distanceToCamera;
        vLeaf = vec2(0.0);
        vMaterial = 1.0;

        return;
    }

    int segments =
        uLOD == 0 ? 5 :
        uLOD == 1 ? 3 : 1;

    int strips =
        uLOD == 0 ? 2 : 1;

    int verticesPerBlade =
        segments * strips * 6;

    int bladeIndex =
        gl_VertexID / verticesPerBlade;

    int localVertex =
        gl_VertexID % verticesPerBlade;

    int stripIndex =
        localVertex / (segments * 6);

    int segmentIndex =
        (localVertex / 6) % segments;

    const int corners[6] =
        int[6](0, 1, 2, 2, 1, 3);

    int corner =
        corners[localVertex % 6];

    float t =
        (float(segmentIndex) +
        float(corner / 2)) /
        float(segments);

    float edge =
        float(corner % 2);

    float side =
        strips == 2 ?
        float(stripIndex) + edge - 1.0 :
        edge * 2.0 - 1.0;

    float clusterSeed =
        aAppearance.w * 163.71 +
        aVariation.x * 7.13;

    float bladeSeed =
        clusterSeed +
        float(bladeIndex) * 17.713;

    float r0 = pgDuneHash(bladeSeed + 1.71);
    float r1 = pgDuneHash(bladeSeed + 8.83);
    float r2 = pgDuneHash(bladeSeed + 14.51);
    float r3 = pgDuneHash(bladeSeed + 27.13);
    float r4 = pgDuneHash(bladeSeed + 46.73);
    float r5 = pgDuneHash(bladeSeed + 57.21);

    float angle =
        aAppearance.y +
        float(bladeIndex) * 2.39996323 +
        (r0 - 0.5) * 0.95;

    vec3 direction = vec3(
        cos(angle),
        0.0,
        sin(angle)
    );

    vec3 across = vec3(
        -direction.z,
        0.0,
        direction.x
    );

    float radial = sqrt(r1);

    float clusterRadius =
        mix(0.055, 0.155, aAppearance.w) *
        aAppearance.z *
        visibility;

    vec3 base =
        root +
        direction *
        radial *
        clusterRadius;

    base.y -= 0.012;

    float bladeLength =
        aRootHeight.w *
        visibility *
        mix(0.65, 1.19, r2) *
        mix(1.08, 0.83, radial);

    float outward =
        mix(0.16, 0.79, radial) +
        r3 * 0.19;

    float droop =
        mix(0.055, 0.39, radial) +
        r4 * 0.135;

    if (radial > 0.71 && r5 > 0.69)
    {
        droop += 0.18;
        outward += 0.11;
    }

    float curl = (r5 - 0.5) * 0.29;

    float phase =
        aVariation.x + r1 * 0.81;

    vec3 wind = pgDuneWind(
        base,
        bladeLength,
        phase,
        r4
    );


    float t2 = t * t;
    float t3 = t2 * t;

    float horizontal =
        bladeLength *
        outward *
        (0.42 * t + 0.58 * t2);

    float vertical =
        bladeLength *
        (t - droop * t2 - 0.085 * t3);

    float sideCurve =
        bladeLength *
        curl *
        sin(t * 2.35) *
        t;

    vec3 center =
        base +
        direction * horizontal +
        vec3(0.0, vertical, 0.0) +
        across * sideCurve +
        wind * t2;

    float derivativeHorizontal =
        bladeLength *
        outward *
        (0.42 + 1.16 * t);

    float derivativeVertical =
        bladeLength *
        (1.0 - 2.0 * droop * t - 0.255 * t2);

    float derivativeSide =
        bladeLength *
        curl *
        (
            sin(t * 2.35) +
            t * 2.35 * cos(t * 2.35)
        );

    vec3 tangent = pgDuneNormal(
        direction * derivativeHorizontal +
        vec3(0.0, derivativeVertical, 0.0) +
        across * derivativeSide +
        wind * (2.0 * t)
    );

    vec3 lateral = pgDuneNormal(
        across -
        tangent * dot(across, tangent)
    );

    vec3 normal =
        pgDuneNormal(cross(lateral, tangent));

    float twist =
        (r3 - 0.5) *
        1.16 *
        t;

    vec3 twistedLateral =
        lateral * cos(twist) +
        normal * sin(twist);

    vec3 twistedNormal =
        pgDuneNormal(
            cross(twistedLateral, tangent)
        );

    float baseWidth =
        mix(0.0038, 0.0086, r0) *
        aVariation.z;

    float widthProfile =
        (1.0 - pow(t, 2.15)) *
        mix(
            0.73,
            1.0,
            sin(t * 3.14159265)
        );

    float lodWidth =
        uLOD == 0 ? 1.0 :
        uLOD == 1 ? 1.20 : 1.53;

    float width =
        baseWidth *
        widthProfile *
        lodWidth *
        visibility;

    float fold =
        uLOD == 0 ?
        mix(0.11, 0.34, r2) : 0.0;

    vec3 position =
        center +
        twistedLateral * side * width +
        twistedNormal * abs(side) * width * fold;

    float foldSide =
        stripIndex == 0 ? -1.0 : 1.0;

    vec3 leafNormal = pgDuneNormal(
        twistedNormal -
        twistedLateral * fold * foldSide
    );


    float moisture =
        clamp(aVariation.w, 0.0, 1.0);

    float regionalDryness =
        clamp(
            0.83 -
            moisture * 0.51 +
            (aAppearance.w - 0.5) * 0.38,
            0.08,
            0.96
        );

    float dryness =
        clamp(
            regionalDryness +
            (r4 - 0.5) * 0.50 +
            radial * 0.075,
            0.0,
            1.0
        );

    if (r5 > 0.89)
        dryness = max(dryness, 0.87);

    vec3 green = mix(
        vec3(0.105, 0.158, 0.055),
        vec3(0.210, 0.262, 0.109),
        r1
    );

    vec3 olive = mix(
        vec3(0.209, 0.219, 0.085),
        vec3(0.321, 0.301, 0.129),
        r2
    );

    vec3 straw = mix(
        vec3(0.316, 0.238, 0.104),
        vec3(0.456, 0.375, 0.193),
        r3
    );

    vec3 color = mix(
        green,
        olive,
        smoothstep(0.12, 0.68, dryness)
    );

    color = mix(
        color,
        straw,
        smoothstep(0.49, 0.96, dryness)
    );

    float dryTip = smoothstep(
        mix(0.76, 0.96, r5),
        1.0,
        t
    );

    color = mix(
        color,
        straw * 1.075,
        dryTip * 0.73
    );

    color *= mix(0.92, 1.075, r0);

    vColor = color;
    vNormal = leafNormal;

    vAmbient = mix(
        0.61,
        1.0,
        smoothstep(0.0, 0.68, t)
    );

    vDistance = distanceToCamera;
    vLeaf = vec2(t, side);
    vMaterial = 1.0;

    gl_Position =
        uProjection *
        uView *
        vec4(position, 1.0);
}

void main()
{
    int species =
        int(aAppearance.x + 0.5);

    if (species == 3)
    {
        pgRenderDuneGrass();
        return;
    }

    pgOriginalShoreline();
}
