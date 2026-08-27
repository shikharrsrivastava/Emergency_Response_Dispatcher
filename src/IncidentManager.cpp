#include "IncidentManager.h"

IncidentManager::IncidentManager(EventHistory& history)
    : history(history) {
}

Incident& IncidentManager::reportIncident(
    Type type,
    Zone location,
    const std::string& description
) {
    auto incident = std::make_unique<Incident>(
        nextID,
        type,
        location,
        description
    );

    Incident* incidentPtr = incident.get();

    incidents.push_back(std::move(incident));

    ++nextID;

    history.recordEvent(
        incidentPtr->getID(),
        EventType::INCIDENT_CREATED,
        "Incident created"
    );

    return *incidentPtr;
}

Incident* IncidentManager::findIncident(int id) {
    for (const auto& incident : incidents) {
        if (incident->getID() == id) {
            return incident.get();
        }
    }

    return nullptr;
}

const std::vector<std::unique_ptr<Incident>>&
IncidentManager::getIncidents() const {
    return incidents;
}

void IncidentManager::assignPriority(int incidentID, Priority priority) {

    Incident* incident = findIncident(incidentID);

    if (incident == nullptr) {
        return;
    }

    incident->assignPriority(priority);

    history.recordEvent(
        incident->getID(),
        EventType::PRIORITY_ASSIGNED,
        "Priority assigned: " + std::to_string(
            static_cast<int>(priority)
        )
    );
}

void IncidentManager::markIncidentAsQueued(int incidentID) {

    Incident* incident = findIncident(incidentID);

    if (incident == nullptr) {
        return;
    }

    incident->markAsQueued();

    history.recordEvent(
        incident->getID(),
        EventType::INCIDENT_QUEUED,
        "Incident added to dispatch queue"
    );
}

void IncidentManager::loadIncident(
    int id,
    Type type,
    Zone location,
    const std::string& description,
    Priority priority,
    Status status,
    const std::string& assignedVehicleCallsign
) {
    auto incident = std::make_unique<Incident>(
        id,
        type,
        location,
        description
    );

    incident->assignPriority(priority);

    if (!assignedVehicleCallsign.empty()) {
        incident->assignVehicle(assignedVehicleCallsign);
    }

    switch (status) {

    case Status::UNTRIAGED:
        break;

    case Status::QUEUED:
        incident->markAsQueued();
        break;

    case Status::PENDING:
        incident->markAsQueued();
        incident->markAsPending();
        break;

    case Status::DISPATCHED:
        incident->markAsQueued();
        incident->markAsDispatched();
        break;

    case Status::IN_PROGRESS:
        incident->markAsQueued();
        incident->markAsDispatched();
        incident->markAsIn_Progress();
        break;

    case Status::RESOLVED:
        incident->markAsQueued();
        incident->markAsDispatched();
        incident->markAsIn_Progress();
        incident->markAsResolved();
        break;
}

    incidents.push_back(std::move(incident));

    if (id >= nextID) {
        nextID = id + 1;
    }
}

void IncidentManager::setNextID(int nextID) {
    this->nextID = nextID;
}