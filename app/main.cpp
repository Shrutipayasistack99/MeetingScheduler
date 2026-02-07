#include "MeetingScheduler.h"
#include "User.h"
#include "MeetingRoom.h"
#include <memory>
#include <iostream>

int main() {
    auto& scheduler = MeetingScheduler::inst();

    auto alice = std::make_shared<User>("u1", "Alice", "alice@test.com");
    auto bob   = std::make_shared<User>("u2", "Bob", "bob@test.com");

    // NOTE: MeetingRoom constructor takes (id, capacity)
    auto room1 = std::make_shared<MeetingRoom>("r1", 5);
    scheduler.addRoom(room1);

    Interval interval{
        std::chrono::system_clock::now(),
        std::chrono::system_clock::now() + std::chrono::hours(1)
    };

    std::vector<std::shared_ptr<User>> participants{bob};

    scheduler.scheduleMeeting(alice, participants, interval, "Design Discussion");

    return 0;
}
