#include "Meeting.h"
#include "User.h"

Meeting::Meeting(const std::string &i, std::shared_ptr<User> org, const Interval &it, const std::string &subj)
    : id(i), organizer(org), interval(it), subject(subj) {}

void Meeting::addParticipant(const std::shared_ptr<User> &u)
{
    participants[u->id] = {u, RSVPStatus::PENDING};
}

void Meeting::removeParticipant(const std::string &userId)
{
    participants.erase(userId);
}