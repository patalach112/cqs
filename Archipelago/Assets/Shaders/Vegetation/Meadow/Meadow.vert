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
out vec3 vLeafUV;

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
    vLeafUV = vec3(0.0);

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

    // PELAGOS WILD VEGETATION V1

    if (species >= 5)
    {
        int triangle = id / 3;
        int corner = id % 3;

        vec3 up = vec3(0.0, 1.0, 0.0);

        vec3 naturalGreen =
            mix(
                vec3(0.108, 0.115, 0.029),
                vec3(0.042, 0.137, 0.032),
                tint
            );

        vec3 windOffset =
            plantOffset(
                1.0,
                height,
                rotation,
                phase,
                lean,
                root
            ) - up * height;

        if (species == 5)
        {
            // PROCEDURAL FERN

            int frond = triangle / 9;
            int part = triangle % 9;

            float branch = float(frond);

            float angle =
                rotation +
                branch * TAU * 0.25 +
                0.24 * sin(branch * 4.71 + phase);

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float size =
                height *
                (0.82 +
                 0.18 * sin(branch * 2.31 + phase));

            vec3 tip =
                root +
                radial * size * 0.82 +
                up * size * 0.78 +
                windOffset * 0.72;

            if (part == 0)
            {
                float thickness =
                    size * 0.013;

                if (corner == 0)
                    world = root - across * thickness;
                else if (corner == 1)
                    world = root + across * thickness;
                else
                    world = tip;

                color =
                    naturalGreen *
                    vec3(0.83, 0.94, 0.73);

                normal =
                    normalize(up - radial * 0.40);

                ambient = 0.75;
            }
            else
            {
                int leaflet = part - 1;

                int pairIndex = leaflet / 2;

                float side =
                    (leaflet % 2 == 0)
                    ? -1.0
                    : 1.0;

                float fraction =
                    0.25 +
                    float(pairIndex) * 0.185;

                vec3 joint =
                    mix(root, tip, fraction);

                float length =
                    size *
                    (0.34 - fraction * 0.18)
                    * leafScale;

                vec3 endPoint =
                    joint +
                    across * side * length +
                    radial * length * 0.55 +
                    up * length * 0.28;

                float width =
                    length * 0.29;

                if (corner == 0)
                    world =
                        joint - radial * width * 0.55;
                else if (corner == 1)
                    world =
                        joint + radial * width;
                else
                    world = endPoint;

                color =
                    naturalGreen *
                    mix(
                        vec3(0.64, 0.78, 0.69),
                        vec3(1.12, 1.19, 0.88),
                        fraction
                    );

                color *= 0.91 + colorSeed * 0.18;

                normal =
                    normalize(
                        up -
                        radial * 0.37 -
                        across * side * 0.20
                    );

                ambient =
                    0.72 + fraction * 0.25;
            }
        }
        else if (species == 6)
        {
            // TALL WILD HERBS

            int stem = triangle / 12;
            int part = triangle % 12;

            float stemIndex = float(stem);

            float angle =
                rotation +
                stemIndex * 2.39996323;

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float size =
                height *
                (0.84 +
                 0.16 *
                 sin(stemIndex * 5.17 + phase));

            vec3 tip =
                root +
                up * size +
                radial * size * 0.21 +
                windOffset;

            float stemWidth =
                size * 0.0065;

            if (part < 2)
            {
                int index =
                    part == 0
                    ? corner
                    : corner + 3;

                int quad = quadCorners[index];

                float side =
                    (quad == 0 || quad == 2)
                    ? -1.0
                    : 1.0;

                float fraction =
                    quad >= 2 ? 1.0 : 0.0;

                world =
                    mix(root, tip, fraction) +
                    across * side * stemWidth;

                color =
                    naturalGreen *
                    mix(0.65, 1.04, fraction);

                normal =
                    normalize(up - radial * 0.55);

                ambient = 0.78;
            }
            else
            {
                int leaf = (part - 2) / 2;
                int face = (part - 2) % 2;

                float index = float(leaf);

                float fraction =
                    0.22 + index * 0.145;

                float leafAngle =
                    angle +
                    index * 2.39996323;

                vec3 directionLeaf =
                    horizontal(leafAngle);

                vec3 sideLeaf =
                    horizontal(leafAngle + PI * 0.5);

                vec3 base =
                    mix(root, tip, fraction);

                float length =
                    size *
                    (0.31 - fraction * 0.15)
                    * leafScale;

                vec3 leafTip =
                    base +
                    directionLeaf * length +
                    up * length * 0.42;

                vec3 middle =
                    base +
                    directionLeaf * length * 0.47 +
                    up * length * 0.33;

                float width =
                    length * 0.24;

                vec3 left =
                    middle - sideLeaf * width;

                vec3 right =
                    middle + sideLeaf * width;

                if (face == 0)
                {
                    world =
                        corner == 0 ? base :
                        corner == 1 ? left :
                        leafTip;
                }
                else
                {
                    world =
                        corner == 0 ? base :
                        corner == 1 ? leafTip :
                        right;
                }

                color =
                    naturalGreen *
                    mix(0.82, 1.21, fraction);

                color *=
                    vec3(0.92, 1.03, 0.88);

                normal =
                    normalize(
                        up -
                        directionLeaf * 0.42
                    );

                ambient =
                    0.75 + fraction * 0.24;
            }
        }
        else if (species == 7)
        {
            // WILD SEED GRASSES

            int stem = triangle / 6;
            int part = triangle % 6;

            float index = float(stem);

            float angle =
                rotation +
                index * 2.39996323;

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float size =
                height *
                (0.76 +
                 0.24 *
                 sin(index * 3.71 + phase));

            vec3 tip =
                root +
                up * size +
                radial * size * 0.19 +
                windOffset * 1.18;

            vec3 middle =
                mix(root, tip, 0.77);

            if (part == 0)
            {
                float width =
                    size * 0.0043;

                world =
                    corner == 0
                    ? root - across * width
                    : corner == 1
                        ? root + across * width
                        : tip;

                color =
                    mix(
                        vec3(0.16, 0.124, 0.043),
                        vec3(0.074, 0.15, 0.033),
                        tint
                    );

                normal =
                    normalize(up - radial * 0.4);

                ambient = 0.89;
            }
            else if (part == 1)
            {
                vec3 base =
                    mix(root, tip, 0.35);

                float width =
                    size * 0.026;

                vec3 endPoint =
                    base +
                    radial * size * 0.32 +
                    up * size * 0.34;

                world =
                    corner == 0
                    ? base - across * width
                    : corner == 1
                        ? base + across * width
                        : endPoint;

                color =
                    naturalGreen *
                    vec3(1.20, 1.04, 0.86);

                normal =
                    normalize(up - radial * 0.58);

                ambient = 0.80;
            }
            else
            {
                float level =
                    float(part - 2);

                float side =
                    (part % 2 == 0)
                    ? -1.0
                    : 1.0;

                vec3 base =
                    mix(
                        middle,
                        tip,
                        level * 0.18
                    );

                vec3 endPoint =
                    base +
                    across * side * size * 0.034 +
                    up * size * 0.095;

                float width =
                    size * 0.011;

                world =
                    corner == 0
                    ? base - radial * width
                    : corner == 1
                        ? base + radial * width
                        : endPoint;

                color =
                    mix(
                        vec3(0.225, 0.163, 0.061),
                        vec3(0.46, 0.373, 0.156),
                        colorSeed
                    );

                color =
                    mix(
                        color,
                        vec3(0.153, 0.201, 0.061),
                        tint * 0.51
                    );

                normal =
                    normalize(
                        up +
                        across * side * 0.31
                    );

                ambient = 0.98;
            }
        }
        else
        {
            // PELAGOS SHRUB REALISM V2

            const int branches = 8;
            const int twigsPerBranch = 4;
            const int leavesPerTwig = 7;

            const int mainVertices = 12;
            const int leafVertices = 24;

            const int twigVertices =
                6 + leavesPerTwig * leafVertices;

            const int branchVertices =
                mainVertices +
                twigsPerBranch * twigVertices;

            int branch = id / branchVertices;
            int section = id % branchVertices;

            float branchIndex = float(branch);

            float branchRandom =
                fract(
                    sin(
                        branchIndex * 73.197 +
                        phase * 13.71 +
                        colorSeed * 31.81
                    ) * 4375.312
                );

            float angle =
                rotation +
                branchIndex * 2.39996323 +
                (branchRandom - 0.5) * 0.68;

            vec3 radial = horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float branchHeight =
                height *
                mix(0.52, 0.92, branchRandom);

            float branchSpread =
                height *
                mix(0.53, 0.21, branchRandom)
                * flowerScale;

            vec3 branchRoot =
                root +
                radial * height * 0.028;

            vec3 branchTip =
                root +
                radial * branchSpread +
                up * branchHeight +
                windOffset * 0.38;

            vec3 bark =
                mix(
                    vec3(0.044, 0.026, 0.012),
                    vec3(0.115, 0.072, 0.032),
                    branchRandom
                );

            vec3 branchDirection =
                normalize(branchTip - branchRoot);

            if (section < mainVertices)
            {
                int plane = section / 6;

                int index =
                    quadCorners[section % 6];

                float fraction =
                    index >= 2 ? 1.0 : 0.0;

                float side =
                    (index == 0 || index == 2)
                    ? -1.0
                    : 1.0;

                vec3 axis =
                    plane == 0
                    ? across
                    : normalize(
                        cross(branchDirection, across)
                    );

                float thickness =
                    height *
                    mix(0.012, 0.0038, fraction);

                world =
                    mix(
                        branchRoot,
                        branchTip,
                        fraction
                    ) +
                    axis * thickness * side;

                color =
                    bark *
                    mix(0.68, 1.03, fraction);

                normal =
                    normalize(
                        cross(
                            branchDirection,
                            axis
                        )
                    );

                ambient =
                    mix(0.57, 0.83, fraction);
            }
            else
            {
                int local =
                    section - mainVertices;

                int twig =
                    local / twigVertices;

                int twigPart =
                    local % twigVertices;

                float twigIndex = float(twig);

                float twigRandom =
                    fract(
                        sin(
                            branchIndex * 41.73 +
                            twigIndex * 31.15 +
                            phase * 16.37
                        ) * 8319.351
                    );

                float attachment =
                    0.27 +
                    twigIndex * 0.23;

                vec3 twigRoot =
                    mix(
                        branchRoot,
                        branchTip,
                        attachment
                    );

                float side =
                    (twig % 2 == 0)
                    ? -1.0
                    : 1.0;

                float twigAngle =
                    angle +
                    side *
                    mix(0.49, 1.27, twigRandom);

                vec3 twigRadial =
                    horizontal(twigAngle);

                vec3 twigAcross =
                    horizontal(
                        twigAngle + PI * 0.5
                    );

                float twigLength =
                    height *
                    mix(0.24, 0.43, twigRandom)
                    * flowerScale;

                float twigRise =
                    mix(0.28, 0.67, twigRandom);

                vec3 twigTip =
                    twigRoot +
                    twigRadial * twigLength +
                    up * twigLength * twigRise +
                    windOffset *
                    (0.045 + attachment * 0.085);

                if (twigPart < 6)
                {
                    int index =
                        quadCorners[twigPart];

                    float fraction =
                        index >= 2 ? 1.0 : 0.0;

                    float twigSide =
                        (index == 0 || index == 2)
                        ? -1.0
                        : 1.0;

                    float thickness =
                        height *
                        mix(0.0045, 0.0016, fraction);

                    world =
                        mix(
                            twigRoot,
                            twigTip,
                            fraction
                        ) +
                        twigAcross *
                        twigSide *
                        thickness;

                    color =
                        mix(
                            bark,
                            vec3(0.079, 0.102, 0.029),
                            fraction * 0.68
                        );

                    normal =
                        normalize(
                            up - twigRadial * 0.37
                        );

                    ambient =
                        0.68 + fraction * 0.18;
                }
                else
                {
                    // PROCEDURAL LEAF BLADE V2

                    int leafLocal = twigPart - 6;

                    int leaf =
                        leafLocal / leafVertices;

                    int leafVertex =
                        leafLocal % leafVertices;

                    int triangle =
                        leafVertex / 3;

                    int triangleCorner =
                        leafVertex % 3;

                    float leafIndex = float(leaf);

                    float leafRandom =
                        fract(
                            sin(
                                branchIndex * 31.73 +
                                twigIndex * 53.29 +
                                leafIndex * 19.81 +
                                phase * 7.17
                            ) * 15473.47
                        );

                    float leafFraction =
                        leaf == 6
                        ? 1.0
                        : 0.31 +
                          float(leaf / 2) * 0.245;

                    float leafSide =
                        (leaf % 2 == 0)
                        ? -1.0
                        : 1.0;

                    vec3 leafBase =
                        mix(
                            twigRoot,
                            twigTip,
                            leafFraction
                        );

                    float leafAngle =
                        twigAngle +
                        (
                            leaf == 6
                            ? 0.0
                            : leafSide *
                              mix(0.65, 1.34, leafRandom)
                        );

                    vec3 leafForward =
                        horizontal(leafAngle);

                    vec3 leafAcross =
                        horizontal(
                            leafAngle + PI * 0.5
                        );

                    float leafLength =
                        height *
                        mix(0.095, 0.175, leafRandom)
                        * leafScale;

                    float leafWidth =
                        leafLength *
                        mix(
                            0.245,
                            0.365,
                            branchRandom
                        );

                    float leafTilt =
                        mix(-0.36, 0.47, leafRandom);

                    leafForward =
                        normalize(
                            leafForward +
                            up * leafTilt
                        );

                    vec3 leafNormal =
                        normalize(
                            cross(
                                leafAcross,
                                leafForward
                            )
                        );

                    if (leafNormal.y < 0.0)
                        leafNormal = -leafNormal;

                    float roll =
                        (twigRandom - 0.5) * 0.74;

                    leafAcross =
                        normalize(
                            leafAcross +
                            leafNormal * roll
                        );

                    leafNormal =
                        normalize(
                            cross(
                                leafAcross,
                                leafForward
                            )
                        );

                    if (leafNormal.y < 0.0)
                        leafNormal = -leafNormal;

                    vec2 outline[8] = vec2[8](
                        vec2(0.00,  0.00),
                        vec2(0.23, -0.73),
                        vec2(0.50, -1.00),
                        vec2(0.78, -0.66),
                        vec2(1.00,  0.00),
                        vec2(0.78,  0.66),
                        vec2(0.50,  1.00),
                        vec2(0.23,  0.73)
                    );

                    vec2 uv;

                    if (triangleCorner == 0)
                    {
                        uv = vec2(0.47, 0.0);
                    }
                    else
                    {
                        int index =
                            (
                                triangle +
                                triangleCorner - 1
                            ) % 8;

                        uv = outline[index];
                    }

                    float along = uv.x;
                    float lateral = uv.y;

                    float bend =
                        sin(along * PI) *
                        leafLength * 0.105;

                    float droop =
                        along * along *
                        leafLength *
                        mix(0.06, 0.27, twigRandom);

                    float fold =
                        abs(lateral) *
                        leafLength * 0.075;

                    float leafFlutter =
                        sin(
                            uTime * 2.35 +
                            phase +
                            leafIndex * 1.73 +
                            branchIndex * 0.81
                        ) *
                        leafLength *
                        0.027 *
                        along;

                    world =
                        leafBase +
                        leafForward *
                        leafLength * along +
                        leafAcross *
                        leafWidth * lateral +
                        leafNormal *
                        (bend - fold + leafFlutter) -
                        up * droop;

                    normal =
                        normalize(
                            leafNormal +
                            leafAcross *
                            lateral * 0.23 +
                            leafForward *
                            (along - 0.45) * 0.32
                        );

                    vec3 matureGreen =
                        mix(
                            vec3(0.054, 0.086, 0.021),
                            vec3(0.032, 0.105, 0.028),
                            tint
                        );

                    vec3 newGreen =
                        mix(
                            vec3(0.126, 0.168, 0.039),
                            vec3(0.085, 0.171, 0.041),
                            tint
                        );

                    float maturity =
                        clamp(
                            attachment * 0.43 +
                            leafFraction * 0.22 +
                            leafRandom * 0.35,
                            0.0,
                            1.0
                        );

                    color =
                        mix(
                            matureGreen,
                            newGreen,
                            maturity
                        );

                    color *=
                        0.86 +
                        colorSeed * 0.18 +
                        leafRandom * 0.14;

                    color *=
                        mix(
                            0.83,
                            1.06,
                            along
                        );

                    ambient =
                        clamp(
                            0.68 +
                            attachment * 0.18 +
                            leafFraction * 0.11 +
                            leafRandom * 0.055,
                            0.0,
                            1.0
                        );

                    vLeafUV = vec3(
                        along,
                        lateral,
                        1.0
                    );
                }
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

        return;
    }

    // PELAGOS PROCEDURAL CLOVER V1

    if (species == 4)
    {
        if (id >= 96)
        {
            gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
            vColor = vec3(0.0);
            vNormal = vec3(0.0, 1.0, 0.0);
            vAmbient = 0.0;
            vDistance = distanceToCamera;
            return;
        }

        int stemIndex =
            id < 24
            ? id / 6
            : (id - 24) / 18;

        float stemAngle =
            rotation +
            float(stemIndex) * 2.39996323;

        float stemFraction =
            0.67 +
            0.29 *
            (0.5 + 0.5 *
                sin(
                    float(stemIndex) * 3.17 +
                    phase
                )
            );

        vec3 outward =
            horizontal(stemAngle);

        vec3 joint =
            root +
            plantOffset(
                stemFraction,
                height,
                rotation,
                phase,
                lean,
                root
            ) +
            outward * height * 0.46;

        vec3 cloverGreen =
            mix(
                vec3(0.031, 0.082, 0.018),
                vec3(0.096, 0.202, 0.048),
                tint
            );

        if (id < 24)
        {
            int corner =
                quadCorners[id % 6];

            float side =
                (corner == 0 || corner == 2)
                ? -1.0
                : 1.0;

            float fraction =
                corner >= 2 ? 1.0 : 0.0;

            vec3 across =
                horizontal(stemAngle + PI * 0.5);

            float thickness =
                0.00135 * visibility;

            world =
                mix(root, joint, fraction)
                + across * side * thickness;

            color =
                cloverGreen *
                mix(0.68, 0.98, fraction);

            normal =
                normalize(
                    vec3(0.0, 1.0, 0.0)
                    - outward * 0.24
                );

            ambient =
                mix(0.68, 0.94, fraction);
        }
        else
        {
            int local = id - 24;

            int leaflet =
                (local % 18) / 6;

            int corner = local % 6;

            float angle =
                stemAngle +
                float(leaflet) * TAU / 3.0;

            vec3 radial =
                horizontal(angle);

            vec3 across =
                horizontal(angle + PI * 0.5);

            float leafLength =
                height *
                0.255 *
                leafScale;

            float leafWidth =
                leafLength * 0.49;

            vec3 base = joint;

            vec3 middle =
                base +
                radial * leafLength * 0.57 +
                vec3(
                    0.0,
                    leafLength * 0.20,
                    0.0
                );

            vec3 tip =
                base +
                radial * leafLength +
                vec3(
                    0.0,
                    leafLength * 0.12,
                    0.0
                );

            vec3 left =
                middle - across * leafWidth;

            vec3 right =
                middle + across * leafWidth;

            if (corner == 0 || corner == 3)
                world = base;
            else if (corner == 1)
                world = left;
            else if (corner == 2 || corner == 4)
                world = tip;
            else
                world = right;

            float variation =
                0.91 +
                0.13 * sin(
                    float(leaflet) * 3.41 +
                    float(stemIndex) +
                    phase
                );

            color =
                cloverGreen * variation;

            if (corner == 1 || corner == 5)
                color *= vec3(1.16, 1.13, 1.08);

            normal =
                normalize(
                    vec3(0.0, 1.0, 0.0)
                    - radial * 0.16
                );

            ambient =
                0.87 + stemFraction * 0.12;
        }

        vColor = color;
        vNormal = normal;
        vAmbient = ambient;
        vDistance = distanceToCamera;

        gl_Position =
            uProjection *
            uView *
            vec4(world, 1.0);

        return;
    }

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
