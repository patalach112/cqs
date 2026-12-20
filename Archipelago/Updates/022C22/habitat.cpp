                    // PELAGOS NATURAL GRASS HABITAT V4

                    const float tuftPatch = noise(
                        wx * 0.82f + wz * 0.37f,
                        wz * 0.82f - wx * 0.37f,
                        seed ^ 0x5B3C7A91u
                    );

                    const float meadowPatch = noise(
                        wx * 0.117f - wz * 0.073f,
                        wz * 0.117f + wx * 0.073f,
                        seed ^ 0xC517A293u
                    );

                    const float habitatRaw =
                        broadPatch * 0.24f +
                        smallPatch * 0.30f +
                        meadowPatch * 0.28f +
                        tuftPatch * 0.18f;

                    const float habitat = smooth(
                        0.24f,
                        0.76f,
                        habitatRaw
                    );

                    const float wetCoverage =
                        smooth(
                            0.35f,
                            0.85f,
                            localMoisture
                        );

                    const float naturalCoverage =
                        (0.075f +
                            localMoisture * 0.96f) *
                        (0.54f +
                            habitat * 0.82f);

                    const float denseCoverage =
                        0.76f +
                        habitat * 0.30f;

                    const float coverage =
                        naturalCoverage +
                        (denseCoverage -
                            naturalCoverage) *
                        wetCoverage;

                    const float sparsePatch =
                        0.70f +
                        0.30f *
                        smooth(
                            0.15f,
                            0.45f,
                            meadowPatch
                        );

                    const float density =
                        coverage *
                        sparsePatch *
                        beachFactor *
                        slopeFactor *
                        temperatureFactor;
