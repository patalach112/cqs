#pragma once

#include <GL/glew.h>

#include <array>
#include <cstddef>

namespace Pelagos
{
    class GpuProfiler
    {
    public:
        enum Stage : unsigned int
        {
            SceneBegin = 0,
            SkyEnd = 1,
            TerrainEnd = 2,
            GeologyEnd = 3,
            GrassEnd = 4,
            MeadowEnd = 5,
            OceanEnd = 6,
            RiversEnd = 7,
            TimestampCount = 8
        };

        struct Result
        {
            double sky = 0.0;
            double terrain = 0.0;
            double geology = 0.0;
            double grass = 0.0;
            double meadow = 0.0;
            double ocean = 0.0;
            double rivers = 0.0;
            double total = 0.0;
        };

        GpuProfiler()
        {
            GLint bits = 0;

            glGetQueryiv(
                GL_TIMESTAMP,
                GL_QUERY_COUNTER_BITS,
                &bits);

            supported = bits > 0;

            if (!supported)
                return;

            for (auto& slot : slots)
            {
                glGenQueries(
                    TimestampCount,
                    slot.queries.data());
            }
        }

        ~GpuProfiler()
        {
            if (!supported)
                return;

            for (auto& slot : slots)
            {
                glDeleteQueries(
                    TimestampCount,
                    slot.queries.data());
            }
        }

        GpuProfiler(const GpuProfiler&) = delete;
        GpuProfiler& operator=(const GpuProfiler&) = delete;

        bool available() const
        {
            return supported;
        }

        void begin()
        {
            recording = false;

            if (!supported)
                return;

            auto& slot = slots[writeIndex];

            if (slot.pending)
            {
                while (slots[readIndex].pending)
                {
                    GLint ready = GL_FALSE;

                    glGetQueryObjectiv(
                        slots[readIndex].queries[RiversEnd],
                        GL_QUERY_RESULT_AVAILABLE,
                        &ready);

                    if (ready != GL_TRUE)
                        break;

                    slots[readIndex].pending = false;
                    readIndex = (readIndex + 1) % slots.size();
                }

                if (slots[writeIndex].pending)
                    return;
            }

            glQueryCounter(
                slot.queries[SceneBegin],
                GL_TIMESTAMP);

            nextStage = SkyEnd;
            recording = true;
        }

        void mark(Stage stage)
        {
            if (!recording)
                return;

            const unsigned int target =
                static_cast<unsigned int>(stage);

            if (target < nextStage ||
                target >= TimestampCount)
                return;

            auto& slot = slots[writeIndex];

            while (nextStage <= target)
            {
                glQueryCounter(
                    slot.queries[nextStage],
                    GL_TIMESTAMP);

                ++nextStage;
            }

            if (stage == RiversEnd)
            {
                slot.pending = true;
                recording = false;

                writeIndex =
                    (writeIndex + 1) % slots.size();
            }
        }

        bool poll(Result& result)
        {
            if (!supported)
                return false;

            auto& slot = slots[readIndex];

            if (!slot.pending)
                return false;

            GLint ready = GL_FALSE;

            glGetQueryObjectiv(
                slot.queries[RiversEnd],
                GL_QUERY_RESULT_AVAILABLE,
                &ready);

            if (ready != GL_TRUE)
                return false;

            std::array<GLuint64, TimestampCount> t{};

            for (std::size_t i = 0; i < t.size(); ++i)
            {
                glGetQueryObjectui64v(
                    slot.queries[i],
                    GL_QUERY_RESULT,
                    &t[i]);
            }

            slot.pending = false;

            readIndex =
                (readIndex + 1) % slots.size();

            const auto milliseconds =
                [](GLuint64 a, GLuint64 b)
                {
                    if (b < a)
                        return 0.0;

                    return static_cast<double>(b - a)
                        / 1000000.0;
                };

            result.sky =
                milliseconds(t[SceneBegin], t[SkyEnd]);

            result.terrain =
                milliseconds(t[SkyEnd], t[TerrainEnd]);

            result.geology =
                milliseconds(t[TerrainEnd], t[GeologyEnd]);

            result.grass =
                milliseconds(t[GeologyEnd], t[GrassEnd]);

            result.meadow =
                milliseconds(t[GrassEnd], t[MeadowEnd]);

            result.ocean =
                milliseconds(t[MeadowEnd], t[OceanEnd]);

            result.rivers =
                milliseconds(t[OceanEnd], t[RiversEnd]);

            result.total =
                milliseconds(t[SceneBegin], t[RiversEnd]);

            return true;
        }

    private:
        struct Slot
        {
            std::array<GLuint, TimestampCount> queries{};
            bool pending = false;
        };

        std::array<Slot, 16> slots{};

        std::size_t writeIndex = 0;
        std::size_t readIndex = 0;

        unsigned int nextStage = SkyEnd;

        bool recording = false;
        bool supported = false;
    };
}
