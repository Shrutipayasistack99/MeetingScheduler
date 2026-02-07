#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include <mutex>
#include "Meeting.h"
#include "MeetingRoom.h"

struct MeetingScheduler
{
    static MeetingScheduler &inst();
    void addRoom(const std::shared_ptr<MeetingRoom> &r);
    std::string scheduleMeeting(const std::shared_ptr<User> &organizer, const std::vector<std::shared_ptr<User>> &participants, const Interval &it, const std::string &subject);
    bool cancelMeeting(const std::string &meetingId, const std::shared_ptr<User> &byUser);
    bool respondToInvite(const std::string &meetingId, const std::shared_ptr<User> &user, RSVPStatus resp);
    bool updateMeetingInterval(const std::string &meetingId,
                               const std::shared_ptr<User> &byUser,
                               const Interval &newInterval);

private:
    std::mutex mtx;
    std::vector<std::shared_ptr<MeetingRoom>> rooms;
    std::unordered_map<std::string, std::shared_ptr<Meeting>> meetings;
    MeetingScheduler() = default;
};