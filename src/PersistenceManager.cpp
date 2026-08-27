#include "PersistenceManager.h"

#include "Ambulance.h"
#include "FireTruck.h"
#include "PoliceVehicle.h"

#include <fstream>
#include <sstream>
#include <vector>

void PersistenceManager::saveEventHistory(
    const EventHistory& history,
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file) {
        return;
    }

    for (const Event& event : history.getAllEvents()) {

        file << event.getEventId() << '|'
             << event.getIncidentId() << '|'
             << event.getTimestamp() << '|'
             << static_cast<int>(event.getEventType()) << '|'
             << event.getDetails()
             << '\n';
    }
}

void PersistenceManager::loadEventHistory(
    EventHistory& history,
    const std::string& filename
) const {

    std::ifstream file(filename);

    if (!file) {
        return;
    }

    std::string line;
    int largestEventNumber = 0;

    while (std::getline(file, line)) {

        std::stringstream stream(line);

        std::string eventId;
        std::string incidentIdString;
        std::string timestamp;
        std::string eventTypeString;
        std::string details;

        std::getline(stream, eventId, '|');
        std::getline(stream, incidentIdString, '|');
        std::getline(stream, timestamp, '|');
        std::getline(stream, eventTypeString, '|');
        std::getline(stream, details);

        int incidentId =
            std::stoi(incidentIdString);

        int eventTypeValue =
            std::stoi(eventTypeString);

        EventType eventType =
            static_cast<EventType>(eventTypeValue);

        Event event(
            eventId,
            incidentId,
            timestamp,
            eventType,
            details
        );

        history.addLoadedEvent(event);

        // EVT-000006 → 6
        int eventNumber =
            std::stoi(eventId.substr(4));

        if (eventNumber > largestEventNumber) {
            largestEventNumber = eventNumber;
        }
    }

    history.setNextEventId(
        largestEventNumber + 1
    );
}

void PersistenceManager::saveIncidents(
    const IncidentManager& incidentManager,
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file) {
        return;
    }

    for (const auto& incident :
         incidentManager.getIncidents()) {

        file << incident->getID() << '|'
             << static_cast<int>(incident->getType()) << '|'
             << static_cast<int>(incident->getLocation()) << '|'
             << incident->getDescription() << '|'
             << static_cast<int>(incident->getPriority()) << '|'
             << static_cast<int>(incident->getStatus()) << '|'
             << incident->getAssignedVehicleCallsign()
             << '\n';
    }
}

void PersistenceManager::loadIncidents(
    IncidentManager& incidentManager,
    const std::string& filename
) const {

    std::ifstream file(filename);

    if (!file) {
        return;
    }

    std::string line;

    while (std::getline(file, line)) {

        std::stringstream stream(line);

        std::string idString;
        std::string typeString;
        std::string zoneString;
        std::string description;
        std::string priorityString;
        std::string statusString;
        std::string assignedVehicleCallsign;

        std::getline(stream, idString, '|');
        std::getline(stream, typeString, '|');
        std::getline(stream, zoneString, '|');
        std::getline(stream, description, '|');
        std::getline(stream, priorityString, '|');
        std::getline(stream, statusString, '|');
        std::getline(
            stream,
            assignedVehicleCallsign
        );

        int id =
            std::stoi(idString);

        Type type =
            static_cast<Type>(
                std::stoi(typeString)
            );

        Zone zone =
            static_cast<Zone>(
                std::stoi(zoneString)
            );

        Priority priority =
            static_cast<Priority>(
                std::stoi(priorityString)
            );

        Status status =
            static_cast<Status>(
                std::stoi(statusString)
            );

        incidentManager.loadIncident(
            id,
            type,
            zone,
            description,
            priority,
            status,
            assignedVehicleCallsign
        );
    }
}

void PersistenceManager::saveVehicles(
    const FleetManager& fleet,
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file) {
        return;
    }

    for (const auto& vehicle :
         fleet.getVehicles()) {

        file << vehicle->categoryName() << '|'
             << vehicle->getCallsign() << '|'
             << static_cast<int>(
                    vehicle->getZone()
                ) << '|'
             << static_cast<int>(
                    vehicle->getStatus()
                ) << '|'
             << vehicle->getTimesDispatched() << '|'
             << vehicle->getCapabilityField()
             << '\n';
    }
}

void PersistenceManager::loadVehicles(
    FleetManager& fleet,
    const std::string& filename
) const {

    std::ifstream file(filename);

    if (!file) {
        return;
    }

    std::string line;

    while (std::getline(file, line)) {

        std::stringstream stream(line);

        std::string category;
        std::string callsign;
        std::string zoneString;
        std::string statusString;
        std::string timesDispatchedString;
        std::string capabilityString;

        std::getline(stream, category, '|');
        std::getline(stream, callsign, '|');
        std::getline(stream, zoneString, '|');
        std::getline(stream, statusString, '|');
        std::getline(
            stream,
            timesDispatchedString,
            '|'
        );
        std::getline(
            stream,
            capabilityString
        );

        Zone zone =
            static_cast<Zone>(
                std::stoi(zoneString)
            );

        VehicleStatus status =
            static_cast<VehicleStatus>(
                std::stoi(statusString)
            );

        int timesDispatched =
            std::stoi(timesDispatchedString);

        bool capability =
            std::stoi(capabilityString) != 0;

        std::unique_ptr<ResponseVehicle> vehicle;

        if (category == "Ambulance") {

            vehicle =
                std::make_unique<Ambulance>(
                    callsign,
                    zone,
                    capability
                );

        } else if (category == "Fire Truck") {

            vehicle =
                std::make_unique<FireTruck>(
                    callsign,
                    zone,
                    capability
                );

        } else if (category == "Police Vehicle") {

            vehicle =
                std::make_unique<PoliceVehicle>(
                    callsign,
                    zone
                );
        }

        if (vehicle == nullptr) {
            continue;
        }

        vehicle->restoreState(
            status,
            timesDispatched
        );

        fleet.addVehicle(
            std::move(vehicle)
        );
    }
}