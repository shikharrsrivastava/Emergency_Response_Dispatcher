#include "EventType.h"

std::string eventTypeToString(EventType type) {
    switch (type) {
        case EventType::INCIDENT_CREATED:
            return "INCIDENT_CREATED";

        case EventType::PRIORITY_ASSIGNED:
            return "PRIORITY_ASSIGNED";

        case EventType::INCIDENT_QUEUED:
            return "INCIDENT_QUEUED";

        case EventType::INCIDENT_PENDING:
            return "INCIDENT_PENDING";

        case EventType::VEHICLE_DISPATCHED:
            return "VEHICLE_DISPATCHED";

        case EventType::INCIDENT_IN_PROGRESS:
            return "INCIDENT_IN_PROGRESS";

        case EventType::INCIDENT_RESOLVED:
            return "INCIDENT_RESOLVED";
    }

    return "UNKNOWN";
}