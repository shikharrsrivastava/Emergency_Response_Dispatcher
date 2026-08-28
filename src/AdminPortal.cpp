#include "AdminPortal.h"

#include <iostream>
#include <limits>
#include <memory>

#include "LoadBalancedPolicy.h"
#include "NearestAvailablePolicy.h"

namespace {

int readInteger() {
    int value;

    while (!(std::cin >> value)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout
            << "Invalid input. Please enter a number: ";
    }

    return value;
}

}

AdminPortal::AdminPortal(
    IncidentManager& incidentManager,
    FleetManager& fleet,
    IncidentQueue& queue,
    Dispatcher& dispatcher
)
    : incidentManager(incidentManager),
      fleet(fleet),
      queue(queue),
      dispatcher(dispatcher) {
}

void AdminPortal::viewIncidents() {

    std::cout << "\n--- All Incidents ---\n";

    const auto& incidents =
        incidentManager.getIncidents();

    if (incidents.empty()) {

        std::cout
            << "No incidents found.\n";

        return;
    }

    for (const auto& incident : incidents) {

        std::cout
            << "\nIncident ID: "
            << incident->getID()
            << '\n';

        std::cout
            << "Type: "
            << typeToString(
                   incident->getType()
               )
            << '\n';

        std::cout
            << "Zone: "
            << zoneToString(
                   incident->getLocation()
               )
            << '\n';

        std::cout
            << "Description: "
            << incident->getDescription()
            << '\n';

        std::cout
            << "Priority: "
            << priorityToString(
                   incident->getPriority()
               )
            << '\n';

        std::cout
            << "Status: "
            << statusToString(
                   incident->getStatus()
               )
            << '\n';

        if (
            incident
                ->getAssignedVehicleCallsign()
                .empty()
        ) {

            std::cout
                << "Assigned Vehicle: None\n";

        } else {

            std::cout
                << "Assigned Vehicle: "
                << incident
                       ->getAssignedVehicleCallsign()
                << '\n';
        }
    }
}

void AdminPortal::triageIncident() {

    std::cout
        << "\n--- Triage Incident ---\n";

    std::cout
        << "Enter Incident ID: ";

    int incidentID = readInteger();

    Incident* incident =
        incidentManager.findIncident(
            incidentID
        );

    if (incident == nullptr) {

        std::cout
            << "Incident not found.\n";

        return;
    }

    if (
        incident->getStatus() !=
        Status::UNTRIAGED
    ) {

        std::cout
            << "Unable to triage incident: "
               "incident must be UNTRIAGED.\n";

        return;
    }

    std::cout
        << "\nSelect priority:\n"
        << "1. Low\n"
        << "2. Medium\n"
        << "3. High\n"
        << "4. Critical\n"
        << "Choice: ";

    int priorityChoice = readInteger();

    Priority priority;

    switch (priorityChoice) {

        case 1:
            priority = Priority::LOW;
            break;

        case 2:
            priority = Priority::MEDIUM;
            break;

        case 3:
            priority = Priority::HIGH;
            break;

        case 4:
            priority = Priority::CRITICAL;
            break;

        default:
            std::cout
                << "Invalid priority.\n";
            return;
    }

    try {

        incidentManager.assignPriority(
            incidentID,
            priority
        );

        incidentManager.markIncidentAsQueued(
            incidentID
        );

        queue.enqueue(incident);

        std::cout
            << "Incident "
            << incidentID
            << " triaged and queued.\n";

    }
    catch (const std::exception& e) {

        std::cout
            << "Unable to triage incident: "
            << e.what()
            << '\n';
    }
}

void AdminPortal::dispatchIncidentById() {

    std::cout
        << "\n--- Dispatch Incident by ID ---\n";

    std::cout
        << "Enter Incident ID: ";

    int incidentID = readInteger();

    Incident* incident =
        incidentManager.findIncident(
            incidentID
        );

    if (incident == nullptr) {

        std::cout
            << "Incident not found.\n";

        return;
    }

    try {

        bool success =
            dispatcher.attemptDispatch(
                *incident
            );

        if (success) {

            std::cout
                << "Incident dispatched successfully.\n";

            std::cout
                << "Assigned vehicle: "
                << incident
                       ->getAssignedVehicleCallsign()
                << '\n';

        } else {

            std::cout
                << "No suitable available vehicle.\n";

            std::cout
                << "Incident is now PENDING.\n";
        }

    }
    catch (const std::exception& e) {

        std::cout
            << "Unable to dispatch incident: "
            << e.what()
            << '\n';
    }
}

void AdminPortal::dispatchNextQueued() {

    std::cout
        << "\n--- Dispatch Next Queued Incident ---\n";

    try {

        bool success =
            dispatcher.dispatchNextQueued();

        if (success) {

            std::cout
                << "Next queued incident dispatched successfully.\n";

        } else {

            std::cout
                << "Unable to dispatch the next queued incident "
                   "(queue empty or no suitable vehicle - "
                   "incident may now be PENDING).\n";
        }

    }
    catch (const std::exception& e) {

        std::cout
            << "Unable to dispatch the next queued incident: "
            << e.what()
            << '\n';
    }
}

void AdminPortal::viewFleet() {

    std::cout
        << "\n--- Fleet ---\n";

    const auto& vehicles =
        fleet.getVehicles();

    if (vehicles.empty()) {

        std::cout
            << "No vehicles in fleet.\n";

        return;
    }

    for (const auto& vehicle : vehicles) {

        std::cout
            << "\nVehicle: "
            << vehicle->getCallsign()
            << '\n';

        std::cout
            << "Category: "
            << vehicle->categoryName()
            << '\n';

        std::cout
            << "Zone: "
            << zoneToString(
                   vehicle->getZone()
               )
            << '\n';

        std::cout
            << "Status: "
            << VehicleStatusToString(
                   vehicle->getStatus()
               )
            << '\n';

        std::cout
            << "Times Dispatched: "
            << vehicle->getTimesDispatched()
            << '\n';
    }
}

void AdminPortal::changePolicy() {

    std::cout
        << "\n--- Change Dispatch Policy ---\n";

    std::cout
        << "1. Nearest Available\n"
        << "2. Load Balanced\n"
        << "Choice: ";

    int choice = readInteger();

    switch (choice) {

        case 1:

            dispatcher.setPolicy(
                std::make_unique<
                    NearestAvailablePolicy
                >()
            );

            std::cout
                << "Policy changed to "
                   "Nearest Available.\n";

            break;

        case 2:

            dispatcher.setPolicy(
                std::make_unique<
                    LoadBalancedPolicy
                >()
            );

            std::cout
                << "Policy changed to "
                   "Load Balanced.\n";

            break;

        default:

            std::cout
                << "Invalid policy.\n";
    }
}

void AdminPortal::manageFleet() {

    int choice;

    do {

        std::cout
            << "\n--- Manage Fleet ---\n"
            << "1. Send Vehicle to Maintenance\n"
            << "2. Return Vehicle to Service\n"
            << "3. Exit\n"
            << "Choice: ";

        choice = readInteger();

        switch (choice) {

            case 1: {

                std::cout
                    << "\nEnter vehicle callsign: ";

                std::string callsign;

                std::cin >> callsign;

                ResponseVehicle* vehicle =
                    fleet.findVehicle(callsign);

                if (vehicle == nullptr) {

                    std::cout
                        << "Vehicle not found.\n";

                    break;
                }

                try {

                    vehicle->sendToMaintenance();

                    std::cout
                        << "Vehicle "
                        << callsign
                        << " sent to maintenance.\n";

                }
                catch (const std::exception& e) {

                    std::cout
                        << "Unable to send vehicle to maintenance: "
                        << e.what()
                        << '\n';
                }

                break;
            }

            case 2: {

                std::cout
                    << "\nEnter vehicle callsign: ";

                std::string callsign;

                std::cin >> callsign;

                ResponseVehicle* vehicle =
                    fleet.findVehicle(callsign);

                if (vehicle == nullptr) {

                    std::cout
                        << "Vehicle not found.\n";

                    break;
                }

                try {

                    vehicle->returnToService();

                    std::cout
                        << "Vehicle "
                        << callsign
                        << " returned to service.\n";

                }
                catch (const std::exception& e) {

                    std::cout
                        << "Unable to return vehicle to service: "
                        << e.what()
                        << '\n';
                }

                break;
            }

            case 3:

                std::cout
                    << "Exiting fleet management...\n";

                break;

            default:

                std::cout
                    << "Invalid choice.\n";
        }

    } while (choice != 3);
}

void AdminPortal::resolveIncident() {

    std::cout
        << "\n--- Resolve Incident ---\n";

    std::cout
        << "Enter Incident ID: ";

    int incidentID = readInteger();

    try {

        bool success =
            dispatcher.resolveIncident(
                incidentID
            );

        if (success) {

    std::cout
        << "Incident "
        << incidentID
        << " resolved successfully.\n";

        } else {

            std::cout
                << "Unable to resolve incident.\n";
        }

    }
    catch (const std::exception& e) {

        std::cout
            << "Unable to resolve incident: "
            << e.what()
            << '\n';
    }
}

void AdminPortal::retryPendingIncidents() {

    std::cout
        << "\n--- Retrying Pending Incidents ---\n";

    try {

        dispatcher.retryPendingIncidents();

        std::cout
            << "Pending incident retry completed.\n";

    }
    catch (const std::exception& e) {

        std::cout
            << "Unable to retry pending incidents: "
            << e.what()
            << '\n';
    }
}

void AdminPortal::run() {

    int choice;

    do {

        std::cout
            << "\n============================\n"
            << "   EMERGENCY RESPONSE APP\n"
            << "         ADMIN PORTAL\n"
            << "============================\n"
            << "1. View Incidents\n"
            << "2. Triage Incident\n"
            << "3. Dispatch Incident by ID\n"
            << "4. Dispatch Next Queued Incident\n"
            << "5. View Fleet\n"
            << "6. Change Dispatch Policy\n"
            << "7. Manage Fleet\n"
            << "8. Resolve Incident\n"
            << "9. Retry Pending Incidents\n"
            << "10. Exit\n"
            << "Choice: ";

        choice = readInteger();

        switch (choice) {

            case 1:
                viewIncidents();
                break;

            case 2:
                triageIncident();
                break;

            case 3:
                dispatchIncidentById();
                break;

            case 4:
                dispatchNextQueued();
                break;

            case 5:
                viewFleet();
                break;

            case 6:
                changePolicy();
                break;

            case 7:
                manageFleet();
                break;

            case 8:
                resolveIncident();
                break;

            case 9:
                retryPendingIncidents();
                break;

            case 10:
                std::cout
                    << "Exiting admin portal...\n";
                break;

            default:
                std::cout
                    << "Invalid choice.\n";
        }

    } while (choice != 10);
}