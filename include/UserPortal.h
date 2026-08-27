#pragma once

#include "IncidentManager.h"

class UserPortal {
private:
    IncidentManager& incidentManager;

    void reportIncident();
    void trackIncident();

public:
    UserPortal(IncidentManager& incidentManager);

    void run();
};