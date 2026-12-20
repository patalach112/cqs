#pragma once

#include <GL/glew.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace Pelagos
{
    class ShadowGpuTimer
    {
    public:
        ShadowGpuTimer()
        {
            glGenQueries(
                static_cast<GLsizei>(queries.size()),
                queries.data()
            );
        }

        ~ShadowGpuTimer()
        {
            glDeleteQueries(
                static_cast<GLsizei>(queries.size()),
                queries.data()
            );
        }

        ShadowGpuTimer(const ShadowGpuTimer&) = delete;

        ShadowGpuTimer& operator=(
            const ShadowGpuTimer&
        ) = delete;

        void poll()
        {
            while (pending[readIndex])
            {
                GLint ready = GL_FALSE;

                glGetQueryObjectiv(
                    queries[readIndex],
                    GL_QUERY_RESULT_AVAILABLE,
                    &ready
                );

                if (ready != GL_TRUE)
                    break;

                GLuint64 nanoseconds = 0;

                glGetQueryObjectui64v(
                    queries[readIndex],
                    GL_QUERY_RESULT,
                    &nanoseconds
                );

                const double milliseconds =
                    static_cast<double>(nanoseconds) /
                    1000000.0;

                accumulated += milliseconds;

                peak = std::max(
                    peak,
                    milliseconds
                );

                ++samples;

                pending[readIndex] = false;

                readIndex =
                    (readIndex + 1) % queries.size();
            }
        }

        void begin()
        {
            recording = false;

            if (pending[writeIndex])
                return;

            glBeginQuery(
                GL_TIME_ELAPSED,
                queries[writeIndex]
            );

            recording = true;
        }

        void end()
        {
            if (!recording)
                return;

            glEndQuery(GL_TIME_ELAPSED);

            pending[writeIndex] = true;

            writeIndex =
                (writeIndex + 1) % queries.size();

            recording = false;
        }

        double averageMs() const
        {
            return samples > 0 ?
                accumulated /
                static_cast<double>(samples) :
                0.0;
        }

        double peakMs() const
        {
            return peak;
        }

        std::uint64_t sampleCount() const
        {
            return samples;
        }

        void resetStatistics()
        {
            accumulated = 0.0;
            peak = 0.0;
            samples = 0;
        }

    private:
        std::array<GLuint, 16> queries{};
        std::array<bool, 16> pending{};

        std::size_t readIndex = 0;
        std::size_t writeIndex = 0;

        bool recording = false;

        double accumulated = 0.0;
        double peak = 0.0;

        std::uint64_t samples = 0;
    };
}
