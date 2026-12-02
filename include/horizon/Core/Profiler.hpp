
#pragma once

#include <cstddef>
#include <deque>

namespace horizon
{
    class Profiler
    {
    public:
        explicit Profiler(
            double rollingWindowSeconds = 1.0
        );

        void recordFrame(double frameTimeSeconds);

        void reset();

        double getFPS() const noexcept;

        double getFrameTimeMs() const noexcept;

        std::size_t getSampleCount() const noexcept;

    private:
        double rollingWindowSeconds;

        std::deque<double> frameTimes;

        double accumulatedFrameTimeSeconds = 0.0;

        double framesPerSecond = 0.0;

        double lastFrameTimeMilliseconds = 0.0;
    };
}
