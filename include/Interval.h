#pragma once
#include <chrono>
using Clock = std::chrono::system_clock;
using TimePoint = std::chrono::time_point<Clock>;

struct Interval
{
    TimePoint start;
    TimePoint end;
    bool overlaps(const Interval &o) const;
};