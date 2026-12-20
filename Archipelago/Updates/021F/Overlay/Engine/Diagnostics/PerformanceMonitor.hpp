#pragma once

#include "Engine/Diagnostics/GpuProfiler.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

namespace Pelagos
{
    class PerformanceMonitor
    {
    public:
        using Clock = std::chrono::steady_clock;

        PerformanceMonitor()
        {
            frameTimes.reserve(4096);

            std::cout
                << "\n[PELAGOS PERFORMANCE MONITOR]\n"
                << "Version: 2.0\n"
                << "GPU timestamp queries: "
                << (gpu.available() ? "SUPPORTED" : "UNAVAILABLE")
                << "\n"
                << "Asynchronous GPU timing: "
                << (gpu.available() ? "YES" : "NO")
                << "\n"
                << "Diagnostics: OFF\n"
                << "Press F3 to toggle diagnostics.\n"
                << std::endl;
        }

        std::uint64_t reportNumber() const
        {
            return completedReports;
        }

        void beginFrame()
        {
            const bool* keys =
                SDL_GetKeyboardState(nullptr);

            const bool f3 =
                keys[SDL_SCANCODE_F3];

            if (f3 && !previousF3)
            {
                enabled = !enabled;

                reset();

                previousFrame = Clock::now();
                hasPreviousFrame = false;

                std::cout
                    << "\n[PERFORMANCE MONITOR] "
                    << (enabled ? "ENABLED" : "DISABLED")
                    << std::endl;
            }

            previousF3 = f3;

            GpuProfiler::Result result;

            while (gpu.poll(result))
            {
                if (!enabled)
                    continue;

                gpuSky += result.sky;
                gpuTerrain += result.terrain;
                gpuGeology += result.geology;
                gpuGrass += result.grass;
                gpuMeadow += result.meadow;
                gpuOcean += result.ocean;
                gpuRivers += result.rivers;
                gpuTotal += result.total;

                ++gpuSamples;
            }

            if (!enabled)
                return;

            const auto now = Clock::now();

            if (hasPreviousFrame)
            {
                const double ms =
                    elapsed(previousFrame, now);

                if (ms > 0.0)
                {
                    frameTimes.push_back(ms);
                    frameTotal += ms;

                    if (ms > 33.333)
                        ++slow33;

                    if (ms > 50.0)
                        ++slow50;

                    if (ms > 100.0)
                        ++slow100;
                }
            }

            previousFrame = now;
            hasPreviousFrame = true;

            cpuStart = Clock::now();

            gpu.begin();
        }

        void skyFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::SkyEnd);
        }

        void terrainFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::TerrainEnd);
        }

        void geologyFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::GeologyEnd);
        }

        void grassFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::GrassEnd);
        }

        void meadowFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::MeadowEnd);
        }

        void oceanFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::OceanEnd);
        }

        void riversFinished()
        {
            if (enabled)
                gpu.mark(GpuProfiler::RiversEnd);
        }

        void beforeSwap()
        {
            if (!enabled)
                return;

            swapStart = Clock::now();

            cpuSubmit += elapsed(cpuStart, swapStart);
        }

        void afterSwap(std::uint32_t seed)
        {
            if (!enabled)
                return;

            const auto now = Clock::now();

            swapTotal += elapsed(swapStart, now);

            ++cpuSamples;

            if (elapsed(reportStart, now) >= 3000.0 &&
                frameTimes.size() >= 2)
            {
                printReport(seed);
                ++completedReports;
                reset();
            }
        }

    private:
        static double elapsed(
            Clock::time_point a,
            Clock::time_point b)
        {
            return std::chrono::duration<double, std::milli>(
                b - a
            ).count();
        }

        void reset()
        {
            frameTimes.clear();

            frameTotal = 0.0;

            gpuSky = 0.0;
            gpuTerrain = 0.0;
            gpuGeology = 0.0;
            gpuGrass = 0.0;
            gpuMeadow = 0.0;
            gpuOcean = 0.0;
            gpuRivers = 0.0;
            gpuTotal = 0.0;

            cpuSubmit = 0.0;
            swapTotal = 0.0;

            gpuSamples = 0;
            cpuSamples = 0;

            slow33 = 0;
            slow50 = 0;
            slow100 = 0;

            reportStart = Clock::now();
        }

        void printReport(std::uint32_t seed)
        {
            if (frameTimes.empty() ||
                frameTotal <= 0.0)
            {
                return;
            }

            std::sort(
                frameTimes.begin(),
                frameTimes.end()
            );

            const double frames =
                static_cast<double>(frameTimes.size());

            const double averageFrame =
                frameTotal / frames;

            const double fps =
                1000.0 / averageFrame;

            const std::size_t slowCount =
                std::max<std::size_t>(
                    1,
                    static_cast<std::size_t>(
                        std::ceil(frames * 0.01)
                    )
                );

            double slowSum = 0.0;

            for (std::size_t i = 0;
                 i < slowCount;
                 ++i)
            {
                slowSum +=
                    frameTimes[frameTimes.size() - 1 - i];
            }

            const double lowFPS =
                1000.0 *
                static_cast<double>(slowCount) /
                std::max(0.0001, slowSum);

            const double cpuDivisor =
                static_cast<double>(
                    std::max<std::uint64_t>(1, cpuSamples)
                );

            std::ostringstream out;

            out << std::fixed
                << std::setprecision(2);

            out << "\n"
                << "========================================\n"
                << " PELAGOS ENGINE - PERFORMANCE REPORT\n"
                << "========================================\n"
                << "Seed: " << seed << "\n"
                << "Frame samples: " << frameTimes.size() << "\n"
                << "Average FPS: " << fps << "\n"
                << "1% Low FPS: " << lowFPS << "\n"
                << "Average frame: " << averageFrame << " ms\n"
                << "Fastest frame: " << frameTimes.front() << " ms\n"
                << "Slowest frame: " << frameTimes.back() << " ms\n"
                << "\n"
                << "[CPU / PRESENTATION]\n"
                << "Render submission: "
                << cpuSubmit / cpuDivisor << " ms\n"
                << "Swap window: "
                << swapTotal / cpuDivisor << " ms\n";

            if (gpuSamples > 0)
            {
                const double count =
                    static_cast<double>(gpuSamples);

                const double total =
                    std::max(0.000001, gpuTotal);

                out << "\n"
                    << "[GPU RENDERING]\n"
                    << "GPU samples: " << gpuSamples << "\n"
                    << "Sky: "
                    << gpuSky / count << " ms  ("
                    << gpuSky / total * 100.0 << "%)\n"
                    << "Terrain: "
                    << gpuTerrain / count << " ms  ("
                    << gpuTerrain / total * 100.0 << "%)\n"
                    << "Geology: "
                    << gpuGeology / count << " ms  ("
                    << gpuGeology / total * 100.0 << "%)\n"
                    << "Grass: "
                    << gpuGrass / count << " ms  ("
                    << gpuGrass / total * 100.0 << "%)\n"
                    << "Meadow: "
                    << gpuMeadow / count << " ms  ("
                    << gpuMeadow / total * 100.0 << "%)\n"
                    << "Ocean: "
                    << gpuOcean / count << " ms  ("
                    << gpuOcean / total * 100.0 << "%)\n"
                    << "Rivers: "
                    << gpuRivers / count << " ms  ("
                    << gpuRivers / total * 100.0 << "%)\n"
                    << "TOTAL GPU: "
                    << gpuTotal / count << " ms\n";
            }
            else
            {
                out << "\n[GPU RENDERING]\n"
                    << "No completed GPU samples.\n";
            }

            out << "\n"
                << "[FRAME STABILITY]\n"
                << "Frames above 33.33 ms: " << slow33 << "\n"
                << "Frames above 50.00 ms: " << slow50 << "\n"
                << "Frames above 100.0 ms: " << slow100 << "\n"
                << "========================================\n";

            std::cout << out.str() << std::flush;
        }

        GpuProfiler gpu;

        std::uint64_t completedReports = 0;

        bool enabled = false;
        bool previousF3 = false;
        bool hasPreviousFrame = false;

        Clock::time_point previousFrame{};
        Clock::time_point reportStart{};
        Clock::time_point cpuStart{};
        Clock::time_point swapStart{};

        std::vector<double> frameTimes;

        double frameTotal = 0.0;

        double gpuSky = 0.0;
        double gpuTerrain = 0.0;
        double gpuGeology = 0.0;
        double gpuGrass = 0.0;
        double gpuMeadow = 0.0;
        double gpuOcean = 0.0;
        double gpuRivers = 0.0;
        double gpuTotal = 0.0;

        double cpuSubmit = 0.0;
        double swapTotal = 0.0;

        std::uint64_t gpuSamples = 0;
        std::uint64_t cpuSamples = 0;

        std::uint64_t slow33 = 0;
        std::uint64_t slow50 = 0;
        std::uint64_t slow100 = 0;
    };
}
