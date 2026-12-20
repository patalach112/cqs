    // PELAGOS LEAF MATERIAL V2

    if (vLeafUV.z > 0.5)
    {
        float along =
            clamp(vLeafUV.x, 0.0, 1.0);

        float lateral =
            clamp(vLeafUV.y, -1.0, 1.0);

        float edge = abs(lateral);

        float detail =
            1.0 -
            smoothstep(
                1.5,
                8.5,
                vDistance
            );

        float mainVein =
            1.0 -
            smoothstep(
                0.014,
                0.058,
                edge
            );

        float veinPhase =
            along * 5.0 -
            edge * 0.81;

        float veinDistance =
            abs(fract(veinPhase) - 0.5);

        float sideVeins =
            1.0 -
            smoothstep(
                0.012,
                0.052,
                veinDistance
            );

        sideVeins *=
            smoothstep(0.03, 0.18, edge) *
            (1.0 - smoothstep(0.78, 1.0, edge));

        float pigmentation =
            sin(
                along * 18.1 +
                lateral * 7.6
            ) *
            sin(
                along * 9.7 -
                lateral * 13.2
            );

        color *=
            1.0 +
            pigmentation * 0.038 * detail;

        color *=
            1.0 +
            mainVein * 0.19 * detail;

        color *=
            1.0 +
            sideVeins * 0.075 * detail;

        color *=
            1.0 +
            smoothstep(0.67, 1.0, edge)
            * 0.075;

        color +=
            vColor *
            backlight *
            vec3(0.065, 0.105, 0.027);

        color *=
            mix(0.92, 1.025, along);
    }

