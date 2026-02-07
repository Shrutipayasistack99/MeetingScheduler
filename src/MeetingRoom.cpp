#include "MeetingRoom.h"
#include <algorithm>

MeetingRoom::MeetingRoom(const std::string &i, int cap) : id(i), capacity(cap) {}

bool MeetingRoom::isAvailable(const Interval &it) const
{
    for (auto &b : bookings)
        if (b.overlaps(it))
            return false;
    return true;
}

void MeetingRoom::book(const Interval &it) { bookings.push_back(it); }

void MeetingRoom::release(const Interval &it)
{
    bookings.erase(std::remove_if(bookings.begin(), bookings.end(), [&](const Interval &b)
                                  { return b.start == it.start && b.end == it.end; }),
                   bookings.end());
}