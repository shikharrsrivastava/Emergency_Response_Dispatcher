#pragma once

#include <memory>
#include <string>
#include <vector>

#include "EventHistory.h"
#include "Incident.h"

class IncidentManager {
private:
    std::vector<std::unique_ptr<Incident>> incidents;
    int nextID = 1;

    EventHistory& history;

public:
    IncidentManager(EventHistory& history);

    Incident& reportIncident(
        Type type,
        Zone location,
        const std::string& description
    );

    Incident* findIncident(int id);

    const std::vector<std::unique_ptr<Incident>>& getIncidents() const;

    void assignPriority(int incidentID, Priority priority);

    void markIncidentAsQueued(int incidentID);

    void loadIncident(
        int id,
        Type type,
        Zone location,
        const std::string& description,
        Priority priority,
        Status status,
        const std::string& assignedVehicleCallsign
    );

    void setNextID(int nextID);

};