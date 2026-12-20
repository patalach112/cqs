#version 450 core

layout(location = 0) in vec4 aRootHeight;
layout(location = 1) in vec4 aAppearance;
layout(location = 2) in vec4 aVariation;

uniform mat4 uView;
uniform mat4 uProjection;

uniform vec3 uCameraPosition;

uniform float uTime;
uniform int uLOD;

out vec3 vColor;
out vec3 vNormal;

out float vAmbient;
out float vDistance;

out vec2 vLeaf;
out float vMaterial;

const float PI = 3.14159265359;
const float TAU = 6.28318530718;

const int corners[6] = int[6](
    0, 1, 2,
    2, 1, 3
);

float hash11(float p)
{
    p = fract(p * 0.1031);
    p *= p + 33.33;
    p *= p + p;

    return fract(p);
}

vec3 horizontal(float angle)
{
    return vec3(
        cos(angle),
        0.0,
        sin(angle)
    );
}

vec3 safeNormal(vec3 n)
{
    float lengthSquared = dot(n, n);

    if (lengthSquared < 0.0000001)
        return vec3(0.0, 1.0, 0.0);

    return n * inversesqrt(lengthSquared);
}

vec3 windDisplacement(
    vec3 root,
    float height,
    float fraction,
    float phase)
{
    vec3 direction = vec3(
        0.872,
        0.0,
        0.489
    );

    float wave =
        sin(
            root.x * 0.19 +
            root.z * 0.12 +
            uTime * 1.35 +
            phase * 0.18
        );

    float gust =
        sin(
            root.x * 0.075 -
            root.z * 0.061 +
            uTime * 0.73
        );

    float flutter =
        sin(
            uTime * 3.15 +
            phase +
            fraction * 2.4
        );

    float amount =
        0.055 +
        wave * 0.033 +
        gust * 0.028 +
        flutter * 0.009;

    return direction *
        height *
        fraction *
        fraction *
        amount;
}

vec3 stemPoint(
    vec3 base,
    vec3 direction,
    float height,
    float fraction,
    float lean,
    float phase)
{
    return base
        + vec3(0.0, height * fraction, 0.0)
        + direction * (
            height * lean *
            fraction * fraction
        )
        + windDisplacement(
            base,
            height,
            fraction,
            phase
        );
}

void main()
{
    int id = gl_VertexID;

    vec3 root = aRootHeight.xyz;

    int species = int(aAppearance.x + 0.5);

    float rotation = aAppearance.y;
    float scale = aAppearance.z;
    float colorSeed = aAppearance.w;

    float phase = aVariation.x;
    float lean = aVariation.y;
    float thickness = aVariation.z;
    float moisture = aVariation.w;

    float distanceToCamera =
        length(root - uCameraPosition);

    float visibility =
        1.0 - smoothstep(
            63.0,
            80.0,
            distanceToCamera
        );

    vDistance = distanceToCamera;

    vLeaf = vec2(0.0);
    vMaterial = 0.0;

    vColor = vec3(0.0);
    vNormal = vec3(0.0, 1.0, 0.0);
    vAmbient = 1.0;

    if (visibility < 0.002)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        return;
    }

    float height = aRootHeight.w * visibility;

    bool reed = species == 0;
    bool cattail = species == 1;
    bool wetGrass = species == 2;
    bool duneGrass = species == 3;

    bool tallPlant = reed || cattail;

    vec3 up = vec3(0.0, 1.0, 0.0);

    vec3 green = mix(
        vec3(0.080, 0.125, 0.031),
        vec3(0.205, 0.285, 0.075),
        colorSeed
    );

    green *= mix(
        vec3(1.12, 0.96, 0.86),
        vec3(0.83, 1.08, 0.91),
        moisture
    );

    if (cattail)
    {
        green *= vec3(0.82, 1.02, 0.93);
    }

    if (wetGrass)
    {
        green *= vec3(0.81, 0.98, 0.84);
    }

    if (duneGrass)
    {
        green = mix(
            vec3(0.185, 0.185, 0.069),
            vec3(0.395, 0.337, 0.155),
            colorSeed
        );
    }

    int stems =
        uLOD == 0 ? 5 :
        uLOD == 1 ? 3 : 2;

    int stemSegments =
        uLOD == 0 ? 4 :
        uLOD == 1 ? 2 : 1;

    int stemPlanes =
        uLOD == 0 ? 2 : 1;

    int leavesPerStem =
        uLOD == 0 ? 7 :
        uLOD == 1 ? 5 : 3;

    int leafSegments =
        uLOD == 0 ? 4 :
        uLOD == 1 ? 2 : 1;

    int headSides =
        uLOD == 0 ? 8 :
        uLOD == 1 ? 5 : 3;

    int headSegments =
        uLOD == 0 ? 3 :
        uLOD == 1 ? 2 : 1;

    int stemVertices =
        stemSegments * stemPlanes * 6;

    int leafVertices =
        leavesPerStem * leafSegments * 6;

    int headVertices =
        headSides * headSegments * 6;

    int verticesPerStem =
        stemVertices +
        leafVertices +
        headVertices;

    int stem = id / verticesPerStem;
    int section = id % verticesPerStem;

    if (stem >= stems)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        return;
    }

    float stemIndex = float(stem);

    float randomA = hash11(
        colorSeed * 87.14 +
        stemIndex * 13.53 +
        phase
    );

    float randomB = hash11(
        randomA * 43.71 +
        stemIndex * 7.19 +
        1.71
    );

    float angle =
        rotation +
        stemIndex * 2.39996323 +
        (randomA - 0.5) * 0.65;

    vec3 radial = horizontal(angle);

    float spread =
        mix(0.035, 0.235, randomB)
        * scale;

    if (!tallPlant)
        spread *= 0.66;

    vec3 base =
        root + radial * spread;

    float stemHeight =
        height * mix(0.69, 1.04, randomA);

    float stemLean =
        lean * mix(0.48, 1.05, randomB);

    float stemPhase =
        phase + stemIndex * 1.41;

    vec3 world = base;

    vec3 normal = up;
    vec3 color = green;

    float ambient = 1.0;

    if (section < stemVertices)
    {
        if (!tallPlant)
        {
            gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
            return;
        }

        int quad = section / 6;
        int corner = corners[section % 6];

        int plane = quad / stemSegments;
        int segment = quad % stemSegments;

        float along =
            float(segment + corner / 2)
            / float(stemSegments);

        float side =
            (corner % 2 == 0) ? -1.0 : 1.0;

        vec3 across = horizontal(
            angle + float(plane) * PI * 0.5
        );

        float width =
            mix(0.0085, 0.0028, along)
            * thickness;

        if (uLOD == 1)
            width *= 1.16;

        if (uLOD == 2)
            width *= 1.45;

        world = stemPoint(
            base,
            radial,
            stemHeight,
            along,
            stemLean,
            stemPhase
        );

        world += across * width * side;

        normal = safeNormal(
            cross(up, across) + up * 0.12
        );

        color = mix(
            green * vec3(0.65, 0.61, 0.52),
            green * vec3(1.03, 1.07, 0.95),
            along
        );

        ambient = mix(0.51, 0.96, along);
    }
    else if (section < stemVertices + leafVertices)
    {
        int local = section - stemVertices;

        int leaf = local / (leafSegments * 6);
        int leafPart = local % (leafSegments * 6);

        int segment = leafPart / 6;
        int corner = corners[leafPart % 6];

        float along =
            float(segment + corner / 2)
            / float(leafSegments);

        float side =
            (corner % 2 == 0) ? -1.0 : 1.0;

        float leafIndex = float(leaf);

        float leafRandom = hash11(
            leafIndex * 11.631 +
            randomB * 34.113 +
            stemIndex * 12.35
        );

        float leafRandomB = hash11(
            leafRandom * 73.55 +
            randomA * 17.947
        );

        float leafFraction =
            (leafIndex + 0.5) / float(leavesPerStem);

        float leafAngle =
            angle +
            leafIndex * 2.39996323 +
            (leafRandom - 0.5) * 0.85;

        vec3 leafDirection =
            horizontal(leafAngle);

        vec3 across =
            horizontal(leafAngle + PI * 0.5);

        float attachment =
            reed
            ? mix(0.12, 0.81, leafFraction)
            : 0.015;

        vec3 leafBase = stemPoint(
            base,
            radial,
            stemHeight,
            attachment,
            stemLean,
            stemPhase
        );

        float lengthScale =
            reed ? mix(0.18, 0.37, leafRandom) :
            cattail ? mix(0.60, 1.03, leafRandom) :
            mix(0.63, 1.13, leafRandom);

        float bladeLength =
            stemHeight * lengthScale;

        float bladeWidth =
            reed ? 0.014 :
            cattail ? 0.011 :
            wetGrass ? 0.009 : 0.0075;

        bladeWidth *= thickness *
            mix(0.72, 1.33, leafRandomB);

        if (uLOD == 1)
            bladeWidth *= 1.15;

        if (uLOD == 2)
            bladeWidth *= 1.40;

        float taper =
            (1.0 - pow(along, 2.25))
            * mix(
                0.74,
                1.0,
                sin(along * PI)
            );

        float outward =
            reed ? mix(0.64, 0.92, leafRandomB) :
            cattail ? mix(0.12, 0.43, leafRandomB) :
            mix(0.19, 0.67, leafRandomB);

        float rise =
            reed ? mix(0.28, 0.69, leafRandomB) :
            cattail ? mix(0.82, 1.03, leafRandomB) :
            mix(0.65, 1.04, leafRandomB);

        float droop =
            reed ? mix(0.22, 0.65, leafRandom) :
            cattail ? mix(0.07, 0.31, leafRandom) :
            mix(0.18, 0.53, leafRandom);

        float curve = along * along;

        vec3 bladeCenter =
            leafBase +
            leafDirection *
                bladeLength *
                outward *
                (along * 0.75 + curve * 0.25) +
            up *
                bladeLength *
                (rise * along - droop * curve);

        float flutter =
            sin(
                uTime * 2.8 +
                phase +
                leafIndex * 1.82 +
                stemIndex
            );

        bladeCenter +=
            across *
            flutter *
            bladeLength *
            0.024 *
            curve;

        bladeCenter += windDisplacement(
            base,
            bladeLength,
            along,
            stemPhase + leafIndex
        );

        vec3 bladeTangent =
            leafDirection *
                outward *
                (0.75 + along * 0.5) +
            up *
                (rise - 2.0 * droop * along);

        float twist =
            (leafRandomB - 0.5) * along * 0.72;

        vec3 twistedAcross = safeNormal(
            across + up * twist
        );

        world =
            bladeCenter +
            twistedAcross *
            bladeWidth *
            taper *
            side;

        normal = safeNormal(
            cross(twistedAcross, bladeTangent) +
            up * 0.24
        );

        color =
            green *
            mix(0.82, 1.16, leafRandomB) *
            mix(0.80, 1.13, along);

        float dryness =
            duneGrass ? 0.72 :
            (1.0 - moisture) * 0.33;

        color = mix(
            color,
            vec3(0.36, 0.285, 0.095),
            dryness *
            smoothstep(0.60, 1.0, along)
        );

        ambient = mix(
            0.56,
            1.0,
            clamp(
                attachment * 0.52 + along,
                0.0,
                1.0
            )
        );

        vLeaf = vec2(along, side);
        vMaterial = 1.0;
    }

    else
    {
        if (!tallPlant)
        {
            gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
            return;
        }

        int local =
            section - stemVertices - leafVertices;

        int quad = local / 6;
        int corner = corners[local % 6];

        int sideIndex = quad / headSegments;
        int segment = quad % headSegments;

        float along =
            float(segment + corner / 2)
            / float(headSegments);

        vec3 stemTip = stemPoint(
            base,
            radial,
            stemHeight,
            1.0,
            stemLean,
            stemPhase
        );

        vec3 stemBeforeTip = stemPoint(
            base,
            radial,
            stemHeight,
            0.94,
            stemLean,
            stemPhase
        );

        vec3 axis =
            safeNormal(stemTip - stemBeforeTip);

        vec3 tangent =
            safeNormal(cross(axis, vec3(1.0, 0.0, 0.0)));

        vec3 bitangent =
            safeNormal(cross(axis, tangent));

        if (cattail)
        {
            float headAngle =
                TAU *
                float(sideIndex + corner % 2)
                / float(headSides);

            vec3 headNormal =
                tangent * cos(headAngle) +
                bitangent * sin(headAngle);

            float headLength =
                min(0.255, stemHeight * 0.17)
                * mix(0.79, 1.13, randomB);

            float radius =
                0.0145 *
                thickness *
                mix(
                    0.76,
                    1.0,
                    sin(along * PI)
                );

            world =
                stemTip +
                axis *
                headLength *
                along +
                headNormal *
                radius;

            normal = headNormal;

            color = mix(
                vec3(0.070, 0.026, 0.010),
                vec3(0.165, 0.068, 0.023),
                randomA
            );

            color *= mix(0.84, 1.15, along);

            ambient = 0.97;

            vMaterial = 2.0;
            vLeaf = vec2(along, headAngle);
        }
        else
        {
            float branchRandom = hash11(
                float(sideIndex) * 21.75 +
                randomA * 43.02
            );

            float branchAngle =
                TAU *
                float(sideIndex)
                / float(headSides) +
                randomB * 2.0;

            vec3 branchDirection =
                tangent * cos(branchAngle) +
                bitangent * sin(branchAngle);

            vec3 branchAcross =
                safeNormal(cross(axis, branchDirection));

            float side =
                corner % 2 == 0 ? -1.0 : 1.0;

            float headLength =
                min(0.35, stemHeight * 0.18) *
                mix(0.72, 1.16, branchRandom);

            float branchSpread =
                headLength *
                mix(0.11, 0.38, branchRandom);

            float branchWidth =
                0.011 *
                mix(0.65, 1.25, randomA);

            float profile =
                0.08 + 0.92 * sin(along * PI);

            if (headSegments == 1)
                profile = 0.68;

            world = stemTip
                + axis * headLength * along
                + branchDirection *
                    branchSpread * along
                + branchAcross *
                    branchWidth * profile * side
                - up *
                    headLength * 0.18 *
                    along * along;

            normal = safeNormal(
                branchDirection + up * 0.51
            );

            color = mix(
                vec3(0.245, 0.156, 0.058),
                vec3(0.485, 0.373, 0.177),
                branchRandom
            );

            ambient = 0.96;

            vMaterial = 3.0;
            vLeaf = vec2(along, side);
        }
    }

    vNormal = safeNormal(normal);

    vColor = max(
        color,
        vec3(0.001)
    );

    vAmbient = ambient;

    gl_Position =
        uProjection *
        uView *
        vec4(world, 1.0);
}
