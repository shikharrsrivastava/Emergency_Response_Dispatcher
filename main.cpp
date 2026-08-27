#include <iostream>
#include <limits>
#include <memory>

#include "AdminPortal.h"
#include "Ambulance.h"
#include "Dispatcher.h"
#include "EventHistory.h"
#include "FireTruck.h"
#include "IncidentManager.h"
#include "IncidentQueue.h"
#include "NearestAvailablePolicy.h"
#include "PersistenceManager.h"
#include "PoliceVehicle.h"
#include "UserPortal.h"

int main() {

    // --------------------------------
    // Core application components
    // --------------------------------

    PersistenceManager persistence;
    EventHistory history;

    IncidentManager incidentManager(history);
    FleetManager fleet;
    IncidentQueue queue;


    // --------------------------------
    // Load persisted state
    // --------------------------------

    persistence.loadEventHistory(
        history,
        "data/event_history.txt"
    );

    persistence.loadIncidents(
        incidentManager,
        "data/incidents.txt"
    );

    persistence.loadVehicles(
        fleet,
        "data/vehicles.txt"
    );


    // --------------------------------
    // Rebuild queue from loaded incidents
    // --------------------------------

    for (const auto& incident :
         incidentManager.getIncidents()) {

        if (incident->getStatus() == Status::QUEUED ||
            incident->getStatus() == Status::PENDING) {

            queue.enqueue(incident.get());
        }
    }


    // --------------------------------
    // Create default fleet if none
    // exists in persisted storage
    // --------------------------------

    if (fleet.getVehicles().empty()) {

        fleet.addVehicle(
            std::make_unique<Ambulance>(
                "A01",
                Zone::C,
                true
            )
        );

        fleet.addVehicle(
            std::make_unique<FireTruck>(
                "F01",
                Zone::B,
                true
            )
        );

        fleet.addVehicle(
            std::make_unique<PoliceVehicle>(
                "P01",
                Zone::D
            )
        );
    }


    // --------------------------------
    // Create dispatcher
    // --------------------------------

    Dispatcher dispatcher(
        std::make_unique<NearestAvailablePolicy>(),
        incidentManager,
        fleet,
        queue,
        history
    );


    // --------------------------------
    // Main application menu
    // --------------------------------

    int choice;

    do {

        std::cout
            << "\n============================\n"
            << " EMERGENCY RESPONSE SYSTEM\n"
            << "============================\n"
            << "1. Customer Portal\n"
            << "2. Admin Portal\n"
            << "3. Exit\n"
            << "Choice: ";

        while (!(std::cin >> choice)) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout
                << "Invalid input. Please enter a number: ";
        }


        switch (choice) {

            case 1: {

                UserPortal portal(
                    incidentManager
                );

                portal.run();

                break;
            }


            case 2: {

                AdminPortal portal(
                    incidentManager,
                    fleet,
                    queue,
                    dispatcher
                );

                portal.run();

                break;
            }


            case 3:

                std::cout
                    << "Exiting application...\n";

                break;


            default:

                std::cout
                    << "Invalid choice.\n";
        }

    } while (choice != 3);


    // --------------------------------
    // Save application state
    // --------------------------------

    persistence.saveIncidents(
        incidentManager,
        "data/incidents.txt"
    );

    persistence.saveVehicles(
        fleet,
        "data/vehicles.txt"
    );

    persistence.saveEventHistory(
        history,
        "data/event_history.txt"
    );

    std::cout
        << "Application state saved.\n";


    return 0;
}