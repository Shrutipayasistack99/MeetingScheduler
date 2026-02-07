#pragma once
#include <string>
#include <map>
#include <memory>
#include "Interval.h"

enum class RSVPStatus
{
    PENDING,
    ACCEPTED,
    DECLINED
};
struct User;
struct MeetingRoom;

struct Meeting : std::enable_shared_from_this<Meeting>
{
    std::string id;
    std::shared_ptr<User> organizer;
    std::map<std::string, std::pair<std::shared_ptr<User>, RSVPStatus>> participants;
    Interval interval;
    std::shared_ptr<MeetingRoom> room;
    std::string subject;
    Meeting() = default;
    Meeting(const std::string &i, std::shared_ptr<User> org, const Interval &it, const std::string &subj);
    void addParticipant(const std::shared_ptr<User> &u);
    void removeParticipant(const std::string &userId);
};