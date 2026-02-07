#include "Interval.h"

bool Interval::overlaps(const Interval &o) const
{
    return !(end <= o.start || o.end <= start);
}