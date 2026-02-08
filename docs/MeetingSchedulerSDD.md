# **Meeting Scheduler – System Design Document (SDD)**

## **Overview**

This project implements an in-memory **Meeting Scheduler system in C++**.
It demonstrates:

* Object-Oriented Design
* SOLID principles
* Common design patterns
* Clean modular architecture
* Thread-safe scheduling logic

The system allows users to schedule, update, and cancel meetings while automatically handling:
* Room assignment
* Participant invitations
* Calendar updates
* RSVP tracking
* Conflict handling
* Notifications

---

## **Functional Requirements (R1 – R12)**

| ID      | Requirement                                         | Implementation                                     |
| ------- | --------------------------------------------------- | -------------------------------------------------- |
| **R1**  | System must support configurable meeting rooms      | `MeetingScheduler` allows adding rooms dynamically |
| **R2**  | Each room must have a capacity                      | `MeetingRoom.capacity` field                       |
| **R3**  | Rooms can be booked for time intervals              | `MeetingRoom.book()` with overlap checking         |
| **R4**  | Notifications on meeting create/update/cancel       | Implemented via `User::notify()`                   |
| **R5**  | Participants get invites regardless of availability | Invites are always sent, RSVP tracked              |
| **R6**  | Each user has a personal calendar                   | `User` owns a `Calendar` object                    |
| **R7**  | Organizer can add/remove participants               | Supported in `Meeting` APIs                        |
| **R8**  | Handle overlapping conflicts                        | Scheduler checks room availability                 |
| **R9**  | Organizer can edit meeting details                  | `updateMeetingInterval()` API                      |
| **R10** | Organizer can cancel meetings                       | `cancelMeeting()` API                              |
| **R11** | Decline removes meeting from user calendar          | Handled in RSVP logic                              |
| **R12** | All updates reflect in calendars                    | Scheduler ensures automatic updates                |

---

# **High Level Architecture**

### Core Entities

The system is built around the following main classes:

| Component            | Responsibility                         |
| -------------------- | -------------------------------------- |
| **User**             | Represents a person using the system   |
| **Calendar**         | Stores meetings for a user             |
| **MeetingRoom**      | Represents a physical room             |
| **Meeting**          | Represents a scheduled meeting         |
| **Interval**         | Represents start and end time          |
| **MeetingScheduler** | Central coordinator for all operations |

---

# **Key Use Cases**

### 1. Schedule a Meeting

* Organizer selects time and participants
* System finds an available room
* Meeting is created
* Participants receive notifications
* Meeting is added to calendars

### 2. Respond to an Invite

* Participant accepts/declines
* RSVP status is updated
* Calendar is updated automatically

### 3. Update a Meeting

* Organizer changes time or details
* System rechecks room availability
* Calendars and notifications are updated

### 4. Cancel a Meeting

* Organizer cancels meeting
* Room is released
* All calendars are updated
* Participants are notified

---

# **UML Diagrams**

### Class Diagram
```mermaid
classDiagram
    class User {
      - id: string
      - name: string
      - email: string
      - calendar: Calendar
      + notify(msg: string)
    }

    class Calendar {
      - meetings: List<Meeting*>
      + addMeeting(m: Meeting*)
      + removeMeeting(m: Meeting*)
    }

    class Interval {
      - start: long
      - end: long
    }

    class MeetingRoom {
      - id: string
      - capacity: int
      - bookings: List<Interval>
      + isAvailable(interval: Interval): bool
      + book(interval: Interval)
      + release(interval: Interval)
    }

    class Meeting {
      - id: string
      - organizer: User*
      - participants: Map<User*, RSVPStatus>
      - interval: Interval
      - room: MeetingRoom*
      - subject: string
    }

    class MeetingScheduler {
      - rooms: List<MeetingRoom>
      - meetings: Map<string, Meeting*>
    }

    class RSVPStatus {
      <<enumeration>>
      PENDING
      ACCEPTED
      DECLINED
    }

    %% Associations / composition / aggregation
    MeetingScheduler "1" *-- "*" Meeting
    Meeting "1" *-- "1" Interval
    Meeting "1" o-- "1" MeetingRoom
    User "1" *-- "1" Calendar
    Meeting "*" -- "*" User
```

---

### Sequence Diagram – Schedule Meeting
```mermaid
sequenceDiagram
    actor Organizer
    participant MeetingScheduler
    participant MeetingRoom
    participant Meeting
    participant Calendar

    Organizer->>MeetingScheduler: scheduleMeeting()
    MeetingScheduler->>MeetingRoom: check availability(interval)
    MeetingRoom-->>MeetingScheduler: available / unavailable

    alt available
        MeetingScheduler->>MeetingRoom: book room (interval)
        MeetingRoom-->>MeetingScheduler: booked
        MeetingScheduler->>Meeting: create meeting(record details)
        MeetingScheduler->>Calendar: update organizer & participant calendars
        MeetingScheduler-->>Organizer: success
    else unavailable
        MeetingScheduler-->>Organizer: failure (no available room)
    end
```


---

# **Design Patterns Used**

| Pattern                   | Where Used          | Why                                |
| ------------------------- | ------------------- | ---------------------------------- |
| **Singleton**             | `MeetingScheduler`  | Only one scheduler instance needed |
| **Observer**              | Notification system | Participants get event updates     |
| **Factory (lightweight)** | Meeting creation    | Centralized object creation        |
| **Mutex Locking**         | Scheduler APIs      | Thread safety                      |

---

# **Design Decisions**

### 1. Centralized Scheduler

All scheduling logic is handled by `MeetingScheduler` to avoid scattered business rules.

### 2. In-Memory Storage

For simplicity and interview readiness:

* All data is stored in memory
* No database dependency
* Easy to understand and test

### 3. Thread Safety

Scheduler operations are protected using:

```cpp
std::lock_guard<std::mutex>
```

This ensures consistent state when accessed concurrently.

---

# **Scalability Considerations**

### Current Model

* Works well for a single-machine system
* Suitable for small organizations
* Easy to test and extend

### Future Improvements

For production-level system, we can add:

* Database persistence
* Distributed locking
* REST APIs
* Timezone handling
* Recurring meetings
* Integration with Google/Outlook

---

# **Project Structure**

```
meeting-scheduler/
├── CMakeLists.txt
├── include/
├── src/
├── app/
│   └── main.cpp
├── tests/
│   └── test_scheduler.cpp
├── examples/
│   └── Program.cs
└── docs/
    └── diagrams.puml
```

This structure keeps the code clean, modular, and production-like.

---

# **How to Build and Run**

### Build Project

```bash
mkdir build && cd build
cmake ..
make
```

### Run Application

```bash
./meeting_app
```

### Run Tests

```bash
./test_scheduler
```

---

# **Sample Output**

```
[Notify:Alice] Invited to meeting 'Design Sync'
[Notify:Bob] Invited to meeting 'Design Sync'
[Notify:Alice] Meeting scheduled
[Notify:Bob] You accepted meeting
[Notify:Alice] Bob accepted meeting
[Notify:Alice] Meeting canceled
```

---

# **Future Enhancements**

The system can be improved with:

* Persistent storage (SQLite/Postgres)
* REST API layer
* Authentication and multi-user support
* Room features (projector, location, etc.)
* Recurring meeting support
* Real email/SMS notifications

---