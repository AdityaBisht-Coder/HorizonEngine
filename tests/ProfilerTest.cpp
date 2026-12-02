
#include "horizon/Core/Profiler.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>

int main()
{
    int passed = 0;
    int failed = 0;

    const auto check =
        [&passed, &failed](
            bool condition,
            const std::string& description)
        {
            if (condition)
            {
                ++passed;
                std::cout << "[PASS] "
                          << description << '\n';
            }
            else
            {
                ++failed;
                std::cout << "[FAIL] "
                          << description << '\n';
            }
        };

    horizon::Profiler profiler;

    // ---------------------------------------------------------
    // INITIAL STATE
    // ---------------------------------------------------------

    check(
        profiler.getFPS() == 0.0,
        "Initial FPS is zero"
    );

    check(
        profiler.getFrameTimeMs() == 0.0,
        "Initial frame time is zero"
    );

    // ---------------------------------------------------------
    // FRAME TIME MEASUREMENT
    // ---------------------------------------------------------

    profiler.recordFrame(1.0 / 60.0);

    check(
        std::abs(
            profiler.getFrameTimeMs() -
            (1000.0 / 60.0)
        ) < 0.001,
        "Calculate frame time in milliseconds"
    );

    check(
        std::abs(profiler.getFPS() - 60.0) < 0.001,
        "Calculate FPS from frame duration"
    );

    // ---------------------------------------------------------
    // ROLLING FPS WINDOW
    // ---------------------------------------------------------

    profiler.reset();

    for (int i = 0; i < 60; ++i)
    {
        profiler.recordFrame(1.0 / 60.0);
    }

    check(
        std::abs(profiler.getFPS() - 60.0) < 0.001,
        "Maintain approximately 60 FPS"
    );

    profiler.recordFrame(1.0 / 30.0);

    check(
        profiler.getFPS() > 58.0 &&
        profiler.getFPS() < 60.0,
        "Update FPS when frame duration changes"
    );

    // ---------------------------------------------------------
    // INVALID FRAME DURATIONS
    // ---------------------------------------------------------

    const double previousFPS =
        profiler.getFPS();

    const double previousFrameTime =
        profiler.getFrameTimeMs();

    profiler.recordFrame(0.0);
    profiler.recordFrame(-1.0);

    profiler.recordFrame(
        std::numeric_limits<double>::infinity()
    );

    profiler.recordFrame(
        std::numeric_limits<double>::quiet_NaN()
    );

    check(
        profiler.getFPS() == previousFPS,
        "Ignore invalid frame durations"
    );

    check(
        profiler.getFrameTimeMs() == previousFrameTime,
        "Preserve last valid frame time"
    );

    // ---------------------------------------------------------
    // RESET
    // ---------------------------------------------------------

    profiler.reset();

    check(
        profiler.getFPS() == 0.0,
        "Reset FPS"
    );

    check(
        profiler.getFrameTimeMs() == 0.0,
        "Reset frame time"
    );

    check(
        profiler.getSampleCount() == 0,
        "Clear recorded frame samples"
    );

    // ---------------------------------------------------------
    // RESULTS
    // ---------------------------------------------------------

    std::cout
        << "\n================================\n"
        << "Profiler Test Results\n"
        << "================================\n"
        << "Passed: " << passed << '\n'
        << "Failed: " << failed << '\n';

    if (failed == 0)
    {
        std::cout << "\nALL TESTS PASSED!\n";
        return 0;
    }

    std::cout << "\nSOME TESTS FAILED!\n";
    return 1;
}
