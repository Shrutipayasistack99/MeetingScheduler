#pragma once
#include <vector>
#include <memory>
#include <string>

struct Meeting;
struct Calendar
{
    std::vector<std::shared_ptr<Meeting>> meetings;
    void add(const std::shared_ptr<Meeting> &m);
    void remove(const std::string &meetingId);
};