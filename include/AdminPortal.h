#pragma once

#include "Dispatcher.h"
#include "FleetManager.h"
#include "IncidentManager.h"

class AdminPortal {
private:
    IncidentManager& incidentManager;
    FleetManager& fleet;
    IncidentQueue& queue;
    Dispatcher& dispatcher;

    void viewIncidents();
    void triageIncident();
    void dispatchIncidentById();
    void dispatchNextQueued();
    void viewFleet();
    void changePolicy();
    void manageFleet();
    void resolveIncident();
    void retryPendingIncidents();

public:
    AdminPortal(
        IncidentManager& incidentManager,
        FleetManager& fleet,
        IncidentQueue& queue,
        Dispatcher& dispatcher
    );

    void run();
};