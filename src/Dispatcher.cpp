#include "Dispatcher.h"

#include <algorithm>
#include <iostream>
#include <vector>

Dispatcher::Dispatcher(
    std::unique_ptr<DispatchPolicy> policy,
    IncidentManager& incidentManager,
    FleetManager& fleet,
    IncidentQueue& queue,
    EventHistory& history
)
    : policy(std::move(policy)),
      incidentManager(incidentManager),
      fleet(fleet),
      queue(queue),
      history(history) {
}

void Dispatcher::setPolicy(
    std::unique_ptr<DispatchPolicy> newPolicy
) {
    policy = std::move(newPolicy);
}

bool Dispatcher::attemptDispatch(Incident& incident) {

    auto candidates =
        fleet.getAvailableSuitableVehicles(incident);

    if (candidates.empty()) {

        // Only a QUEUED incident transitions to PENDING.
        // If it is already PENDING, it simply stays PENDING.
        if (incident.getStatus() == Status::QUEUED) {

            incident.markAsPending();

            history.recordEvent(
                incident.getID(),
                EventType::INCIDENT_PENDING,
                "No suitable and available vehicle"
            );
        }

        return false;
    }

    ResponseVehicle* selected =
        policy->selectVehicle(
            candidates,
            incident
        );

    if (selected == nullptr) {

        if (incident.getStatus() == Status::QUEUED) {

            incident.markAsPending();

            history.recordEvent(
                incident.getID(),
                EventType::INCIDENT_PENDING,
                "Dispatch policy did not select a vehicle"
            );
        }

        return false;
    }

    selected->dispatch();

    incident.assignVehicle(
        selected->getCallsign()
    );

    incident.markAsDispatched();

    history.recordEvent(
        incident.getID(),
        EventType::VEHICLE_DISPATCHED,
        "Vehicle " + selected->getCallsign() + " dispatched"
    );

    return true;
}

bool Dispatcher::dispatchNextQueued() {

    Incident* incident =
        queue.dequeue();

    if (incident == nullptr) {
        return false;
    }

    return attemptDispatch(*incident);
}

bool Dispatcher::resolveIncident(int incidentID) {

    Incident* incident =
        incidentManager.findIncident(incidentID);

    if (incident == nullptr) {
        return false;
    }

    const std::string& callsign =
        incident->getAssignedVehicleCallsign();

    if (callsign.empty()) {
        return false;
    }

    ResponseVehicle* vehicle =
        fleet.findVehicle(callsign);

    if (vehicle == nullptr) {
        return false;
    }

    vehicle->arriveOnScene();

    incident->markAsIn_Progress();

    history.recordEvent(
        incident->getID(),
        EventType::INCIDENT_IN_PROGRESS,
        "Incident response in progress"
    );

    incident->markAsResolved();

    history.recordEvent(
        incident->getID(),
        EventType::INCIDENT_RESOLVED,
        "Incident resolved"
    );

    vehicle->becomeAvailable();

    retryPendingIncidents();

    return true;
}

void Dispatcher::retryPendingIncidents() {

    const auto& incidents =
        incidentManager.getIncidents();

    std::vector<Incident*> pendingIncidents;

    // Collect all pending incidents.
    for (const auto& incident : incidents) {

        if (incident->getStatus() == Status::PENDING) {
            pendingIncidents.push_back(incident.get());
        }
    }

    // Highest priority first.
    // stable_sort preserves the original order for incidents
    // having the same priority.
    std::stable_sort(
        pendingIncidents.begin(),
        pendingIncidents.end(),
        [](const Incident* first,
           const Incident* second) {

            return static_cast<int>(
                       first->getPriority()
                   )
                   >
                   static_cast<int>(
                       second->getPriority()
                   );
        }
    );

    // Retry pending incidents in priority order.
    for (Incident* incident : pendingIncidents) {

        std::cout
            << "Retrying pending incident "
            << incident->getID()
            << " | Priority: "
            << priorityToString(
                   incident->getPriority()
               )
            << '\n';

        bool dispatched =
            attemptDispatch(*incident);

        if (dispatched) {

            std::cout
                << "Pending incident "
                << incident->getID()
                << " dispatched successfully.\n";
        }
    }
}