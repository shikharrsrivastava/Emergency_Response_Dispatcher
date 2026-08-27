#pragma once

#include <string>

#include "EventHistory.h"
#include "IncidentManager.h"
#include "FleetManager.h"

class PersistenceManager {
public:
    void saveEventHistory(
        const EventHistory& history,
        const std::string& filename
    ) const;

    void loadEventHistory(
        EventHistory& history,
        const std::string& filename
    ) const;

    void saveIncidents(
    const IncidentManager& incidentManager,
    const std::string& filename
    ) const;

    void loadIncidents(
    IncidentManager& incidentManager,
    const std::string& filename
    ) const;

    void saveVehicles(
    const FleetManager& fleet,
    const std::string& filename
    ) const;

    void loadVehicles(
    FleetManager& fleet,
    const std::string& filename
    ) const;
};
