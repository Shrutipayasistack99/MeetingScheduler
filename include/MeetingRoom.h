#pragma once
#include <string>
#include <vector>
#include "Interval.h"

struct MeetingRoom
{
    std::string id;
    int capacity;
    std::vector<Interval> bookings;
    MeetingRoom() = default;
    MeetingRoom(const std::string &i, int cap);
    bool isAvailable(const Interval &it) const;
    void book(const Interval &it);
    void release(const Interval &it);
};