#pragma once

#include <memory>

#include "DispatchPolicy.h"
#include "FleetManager.h"
#include "IncidentManager.h"
#include "IncidentQueue.h"
#include "EventHistory.h"

class Dispatcher {
private:
    std::unique_ptr<DispatchPolicy> policy;

    IncidentManager& incidentManager;
    FleetManager& fleet;
    IncidentQueue& queue;
    EventHistory& history;

public:
    Dispatcher(
        std::unique_ptr<DispatchPolicy> policy,
        IncidentManager& incidentManager,
        FleetManager& fleet,
        IncidentQueue& queue,
        EventHistory& history
    );

    void setPolicy(std::unique_ptr<DispatchPolicy> newPolicy);

    bool attemptDispatch(Incident& incident);

    bool resolveIncident(int incidentID);

    void retryPendingIncidents();
};