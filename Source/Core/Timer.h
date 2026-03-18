#pragma once

#include <chrono>

class Timer
{
public:
    void Reset();

    float Tick();

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point previousTime_ = Clock::now();
};
