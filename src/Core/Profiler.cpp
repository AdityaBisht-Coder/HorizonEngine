
#include "horizon/Core/Profiler.hpp"

#include <cmath>

namespace horizon
{
    Profiler::Profiler(double rollingWindowSeconds)
        : rollingWindowSeconds(
            std::isfinite(rollingWindowSeconds) &&
            rollingWindowSeconds > 0.0
                ? rollingWindowSeconds
                : 1.0
        )
    {
    }

    void Profiler::recordFrame(double frameTimeSeconds)
    {
        // Reject invalid frame durations.
        if (!std::isfinite(frameTimeSeconds) ||
            frameTimeSeconds <= 0.0)
        {
            return;
        }

        lastFrameTimeMilliseconds =
            frameTimeSeconds * 1000.0;

        frameTimes.push_back(frameTimeSeconds);

        accumulatedFrameTimeSeconds +=
            frameTimeSeconds;

        // Keep only the most recent rolling time window.
        while (frameTimes.size() > 1 &&
               accumulatedFrameTimeSeconds >
                   rollingWindowSeconds)
        {
            accumulatedFrameTimeSeconds -=
                frameTimes.front();

            frameTimes.pop_front();
        }

        if (accumulatedFrameTimeSeconds > 0.0)
        {
            framesPerSecond =
                static_cast<double>(frameTimes.size()) /
                accumulatedFrameTimeSeconds;
        }
    }

    void Profiler::reset()
    {
        frameTimes.clear();

        accumulatedFrameTimeSeconds = 0.0;

        framesPerSecond = 0.0;

        lastFrameTimeMilliseconds = 0.0;
    }

    double Profiler::getFPS() const noexcept
    {
        return framesPerSecond;
    }

    double Profiler::getFrameTimeMs() const noexcept
    {
        return lastFrameTimeMilliseconds;
    }

    std::size_t Profiler::getSampleCount() const noexcept
    {
        return frameTimes.size();
    }
}
