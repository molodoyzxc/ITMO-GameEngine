#include "Timer.h"

void Timer::Reset()
{
    previousTime_ = Clock::now();
}

float Timer::Tick()
{
    const auto currentTime = Clock::now();
    const std::chrono::duration<float> delta = currentTime - previousTime_;
    previousTime_ = currentTime;
    return delta.count();
}
