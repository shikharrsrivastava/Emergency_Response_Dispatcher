#include "Event.h"

Event::Event(
    std::string eventId,
    int incidentId,
    std::string timestamp,
    EventType eventType,
    std::string details
)
    : eventId(eventId),
      incidentId(incidentId),
      timestamp(timestamp),
      eventType(eventType),
      details(details) {
}

std::string Event::getEventId() const {
    return eventId;
}

int Event::getIncidentId() const {
    return incidentId;
}

std::string Event::getTimestamp() const {
    return timestamp;
}

EventType Event::getEventType() const {
    return eventType;
}

std::string Event::getDetails() const {
    return details;
}