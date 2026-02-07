#include "MeetingScheduler.h"
#include "User.h"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <ctime>

using Clock = std::chrono::system_clock;
static long now_seconds()
{
    return std::chrono::duration_cast<std::chrono::seconds>(Clock::now().time_since_epoch()).count();
}

std::string tp_to_str(const TimePoint &tp)
{
    std::time_t t = Clock::to_time_t(tp);
    char buf[64];
    std::tm *lt = std::localtime(&t);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
    return std::string(buf);
}

MeetingScheduler &MeetingScheduler::inst()
{
    static MeetingScheduler ms;
    return ms;
}

void MeetingScheduler::addRoom(const std::shared_ptr<MeetingRoom> &r)
{
    std::lock_guard<std::mutex> lk(mtx);
    rooms.push_back(r);
}

std::string MeetingScheduler::scheduleMeeting(const std::shared_ptr<User> &organizer,
                                              const std::vector<std::shared_ptr<User>> &participants,
                                              const Interval &it, const std::string &subject)
{
    std::lock_guard<std::mutex> lk(mtx);
    int needed = (int)participants.size() + 1;
    std::shared_ptr<MeetingRoom> chosen = nullptr;
    for (auto &r : rooms)
    {
        if (r->capacity >= needed && r->isAvailable(it))
        {
            chosen = r;
            break;
        }
    }
    if (!chosen)
    {
        organizer->notify("No room available for requested time");
        return std::string();
    }
    std::string mid = "m-" + std::to_string(now_seconds()) + "-" + std::to_string(rand() % 1000);
    auto meeting = std::make_shared<Meeting>(mid, organizer, it, subject);
    meeting->room = chosen;
    meeting->addParticipant(organizer);
    for (auto &p : participants)
        meeting->addParticipant(p);
    chosen->book(it);
    meetings[mid] = meeting;
    for (auto &kv : meeting->participants)
    {
        kv.second.first->calendar.add(meeting);
        kv.second.first->notify(std::string("Invited to meeting '") + subject + "' at " + tp_to_str(it.start));
    }
    organizer->notify(std::string("Meeting scheduled (id=") + mid + ")");
    return mid;
}

bool MeetingScheduler::cancelMeeting(const std::string &meetingId, const std::shared_ptr<User> &byUser)
{
    std::lock_guard<std::mutex> lk(mtx);
    auto it = meetings.find(meetingId);
    if (it == meetings.end())
        return false;
    auto meeting = it->second;
    if (meeting->organizer->id != byUser->id)
    {
        byUser->notify("Only organizer can cancel the meeting");
        return false;
    }
    if (meeting->room)
        meeting->room->release(meeting->interval);
    for (auto &kv : meeting->participants)
    {
        auto u = kv.second.first;
        u->calendar.remove(meetingId);
        u->notify(std::string("Meeting '") + meeting->subject + "' canceled");
    }
    meetings.erase(it);
    return true;
}

bool MeetingScheduler::respondToInvite(const std::string &meetingId, const std::shared_ptr<User> &user, RSVPStatus resp)
{
    std::lock_guard<std::mutex> lk(mtx);
    auto it = meetings.find(meetingId);
    if (it == meetings.end())
        return false;
    auto meeting = it->second;
    auto pit = meeting->participants.find(user->id);
    if (pit == meeting->participants.end())
        return false;
    pit->second.second = resp;
    if (resp == RSVPStatus::DECLINED)
    {
        user->calendar.remove(meetingId);
        meeting->organizer->notify(user->name + " declined meeting " + meetingId);
        user->notify("You declined meeting " + meeting->subject);
    }
    else if (resp == RSVPStatus::ACCEPTED)
    {
        user->notify("You accepted meeting " + meeting->subject);
        meeting->organizer->notify(user->name + " accepted meeting " + meetingId);
    }
    return true;
}

bool MeetingScheduler::updateMeetingInterval(const std::string &meetingId, const std::shared_ptr<User> &byUser, const Interval &newInterval)
{
    std::lock_guard<std::mutex> lk(mtx);
    auto it = meetings.find(meetingId);
    if (it == meetings.end())
        return false;
    auto meeting = it->second;
    if (meeting->organizer->id != byUser->id)
    {
        byUser->notify("Only organizer can update meeting");
        return false;
    }
    if (meeting->room && meeting->room->isAvailable(newInterval))
    {
        meeting->room->release(meeting->interval);
        meeting->room->book(newInterval);
        meeting->interval = newInterval;
    }
    else
    {
        std::shared_ptr<MeetingRoom> chosen = nullptr;
        int needed = (int)meeting->participants.size();
        for (auto &r : rooms)
        {
            if (r->capacity >= needed && r->isAvailable(newInterval))
            {
                chosen = r;
                break;
            }
        }
        if (!chosen)
        {
            byUser->notify("No room available for new time");
            return false;
        }
        if (meeting->room)
            meeting->room->release(meeting->interval);
        chosen->book(newInterval);
        meeting->room = chosen;
        meeting->interval = newInterval;
    }
    for (auto &kv : meeting->participants)
    {
        kv.second.first->notify(std::string("Meeting '") + meeting->subject + "' moved to " + tp_to_str(newInterval.start));
    }
    return true;
}
