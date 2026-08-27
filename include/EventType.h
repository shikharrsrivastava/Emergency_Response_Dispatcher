#pragma once

#include <string>

enum class EventType {
    INCIDENT_CREATED,
    PRIORITY_ASSIGNED,
    INCIDENT_QUEUED,
    INCIDENT_PENDING,
    VEHICLE_DISPATCHED,
    INCIDENT_IN_PROGRESS,
    INCIDENT_RESOLVED
};

std::string eventTypeToString(EventType type);