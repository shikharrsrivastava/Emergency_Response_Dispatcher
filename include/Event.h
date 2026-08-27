#pragma once

#include <string>

#include "EventType.h"

class Event {
private:
    std::string eventId;
    int incidentId;
    std::string timestamp;
    EventType eventType;
    std::string details;

public:
    Event(
        std::string eventId,
        int incidentId,
        std::string timestamp,
        EventType eventType,
        std::string details
    );

    std::string getEventId() const;
    int getIncidentId() const;
    std::string getTimestamp() const;
    EventType getEventType() const;
    std::string getDetails() const;
};