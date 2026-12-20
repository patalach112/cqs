
// ============================================================
// PELAGOS ENGINE
// NATURAL GRASS DISTRIBUTION V4
// ============================================================

uint pgGrassHash(uint x)
{
    x ^= x >> 16u;
    x *= 0x7feb352du;

    x ^= x >> 15u;
    x *= 0x846ca68bu;

    x ^= x >> 16u;

    return x;
}

float pgGrassRandom(uint x)
{
    return float(pgGrassHash(x) >> 8u)
        * (1.0 / 16777216.0);
}

vec2 pgGrassDisk(uint seed)
{
    float angle =
        pgGrassRandom(seed ^ 0x91e10da5u)
        * 6.28318530718;

    float radius = sqrt(
        pgGrassRandom(seed ^ 0xd192ed03u)
    );

    return vec2(
        cos(angle),
        sin(angle)
    ) * radius;
}

vec2 pgGrassDistribution(
    uint instanceSeed,
    int bladeIndex,
    bool microGrass,
    bool mediumGrass)
{
    uint bladeSeed = pgGrassHash(
        instanceSeed ^
        (uint(bladeIndex + 1) * 0x9e3779b9u)
    );

    if (microGrass)
    {
        int index = bladeIndex - 25;

        // 60 independently scattered ground blades.
        if (index < 60)
        {
            return pgGrassDisk(bladeSeed)
                * 0.275;
        }

        // 10 natural tufts of 4 blades each.
        uint tuft = uint((index - 60) / 4);

        uint tuftSeed = pgGrassHash(
            instanceSeed ^
            (tuft * 0x85ebca6bu) ^
            0x763f143du
        );

        vec2 center =
            pgGrassDisk(tuftSeed) * 0.235;

        vec2 local =
            pgGrassDisk(bladeSeed) * 0.039;

        return center + local;
    }

    if (mediumGrass)
    {
        int index = bladeIndex - 5;

        // 8 independent medium blades.
        if (index < 8)
        {
            return pgGrassDisk(bladeSeed)
                * 0.260;
        }

        // 4 tufts of 3 blades.
        uint tuft = uint((index - 8) / 3);

        uint tuftSeed = pgGrassHash(
            instanceSeed ^
            (tuft * 0xc2b2ae35u) ^
            0x42ab9137u
        );

        vec2 center =
            pgGrassDisk(tuftSeed) * 0.202;

        return center +
            pgGrassDisk(bladeSeed) * 0.052;
    }

    // Taller wild grass.
    return pgGrassDisk(bladeSeed) * 0.175;
}

