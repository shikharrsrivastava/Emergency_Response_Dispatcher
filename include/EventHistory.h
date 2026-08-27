#pragma once

#include <string>
#include <vector>

#include "Event.h"

class EventHistory {
private:
    std::vector<Event> events;
    int nextEventId = 1;

    std::string generateEventId();

public:
    void recordEvent(
        int incidentId,
        EventType eventType,
        const std::string& details
    );

    std::vector<Event> getHistoryForIncident(int incidentId) const;

    const std::vector<Event>& getAllEvents() const;

    void addLoadedEvent(const Event& event);

    void setNextEventId(int nextId);
};