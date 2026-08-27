#include "EventHistory.h"

#include <ctime>
#include <iomanip>
#include <sstream>

std::string EventHistory::generateEventId() {

    std::ostringstream output;

    output << "EVT-"
           << std::setw(6)
           << std::setfill('0')
           << nextEventId;

    ++nextEventId;

    return output.str();
}

void EventHistory::recordEvent(
    int incidentId,
    EventType eventType,
    const std::string& details
) {
    std::string eventId = generateEventId();

    std::time_t currentTime = std::time(nullptr);

    std::tm* localTime = std::localtime(&currentTime);

    std::ostringstream timestampStream;

    timestampStream << std::put_time(
        localTime,
        "%Y-%m-%d %H:%M:%S"
    );

    events.emplace_back(
        eventId,
        incidentId,
        timestampStream.str(),
        eventType,
        details
    );
}

std::vector<Event> EventHistory::getHistoryForIncident(
    int incidentId
) const {
    std::vector<Event> history;

    for (const Event& event : events) {
        if (event.getIncidentId() == incidentId) {
            history.push_back(event);
        }
    }

    return history;
}

const std::vector<Event>& EventHistory::getAllEvents() const {
    return events;
}

void EventHistory::addLoadedEvent(const Event& event) {
    events.push_back(event);
}

void EventHistory::setNextEventId(int nextId) {
    nextEventId = nextId;
}