#include "Calendar.h"
#include "Meeting.h"
#include <algorithm>

void Calendar::add(const std::shared_ptr<Meeting> &m)
{
    meetings.push_back(m);
}

void Calendar::remove(const std::string &meetingId)
{
    meetings.erase(std::remove_if(meetings.begin(), meetings.end(), [&](const std::shared_ptr<Meeting> &m)
                                  { return m->id == meetingId; }),
                   meetings.end());
}