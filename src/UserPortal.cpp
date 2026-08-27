#include "UserPortal.h"

#include <iostream>
#include <limits>
#include <string>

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

UserPortal::UserPortal(IncidentManager& incidentManager)
    : incidentManager(incidentManager) {
}

void UserPortal::reportIncident() {

    std::string description;

    std::cout << "\n--- Report Incident ---\n";


    // --------------------------------
    // Select incident type
    // --------------------------------

    Type type;

    while (true) {

        std::cout << "\nSelect incident type:\n";
        std::cout << "1. Medical\n";
        std::cout << "2. Fire\n";
        std::cout << "3. Accident\n";
        std::cout << "4. Theft\n";
        std::cout << "5. Hazmat\n";
        std::cout << "6. Rescue\n";
        std::cout << "Choice: ";

        int typeChoice = readInteger();

        switch (typeChoice) {

            case 1:
                type = Type::MEDICAL;
                break;

            case 2:
                type = Type::FIRE;
                break;

            case 3:
                type = Type::ACCIDENT;
                break;

            case 4:
                type = Type::THEFT;
                break;

            case 5:
                type = Type::HAZMAT;
                break;

            case 6:
                type = Type::RESCUE;
                break;

            default:
                std::cout
                    << "Invalid incident type. "
                       "Please try again.\n";
                continue;
        }

        break;
    }


    // --------------------------------
    // Select zone
    // --------------------------------

    Zone zone;

    while (true) {

        std::cout << "\nSelect zone:\n";
        std::cout << "1. A\n";
        std::cout << "2. B\n";
        std::cout << "3. C\n";
        std::cout << "4. D\n";
        std::cout << "5. E\n";
        std::cout << "Choice: ";

        int zoneChoice = readInteger();

        switch (zoneChoice) {

            case 1:
                zone = Zone::A;
                break;

            case 2:
                zone = Zone::B;
                break;

            case 3:
                zone = Zone::C;
                break;

            case 4:
                zone = Zone::D;
                break;

            case 5:
                zone = Zone::E;
                break;

            default:
                std::cout
                    << "Invalid zone. "
                       "Please try again.\n";
                continue;
        }

        break;
    }


    // --------------------------------
    // Description
    // --------------------------------

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    std::cout << "Description: ";

    std::getline(
        std::cin,
        description
    );


    // --------------------------------
    // Create incident
    // --------------------------------

    Incident& incident =
        incidentManager.reportIncident(
            type,
            zone,
            description
        );

    std::cout
        << "\nIncident reported successfully.\n";

    std::cout
        << "Your Incident ID: "
        << incident.getID()
        << '\n';
}


void UserPortal::trackIncident() {

    std::cout << "\n--- Track Incident ---\n";

    std::cout << "Enter Incident ID: ";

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


void UserPortal::run() {

    int choice;

    do {

        std::cout
            << "\n============================\n"
            << "   EMERGENCY RESPONSE APP\n"
            << "        CUSTOMER PORTAL\n"
            << "============================\n"
            << "1. Report Incident\n"
            << "2. Track Incident\n"
            << "3. Exit\n"
            << "Choice: ";

        choice = readInteger();

        switch (choice) {

            case 1:
                reportIncident();
                break;

            case 2:
                trackIncident();
                break;

            case 3:
                std::cout
                    << "Exiting customer portal...\n";
                break;

            default:
                std::cout
                    << "Invalid choice.\n";
        }

    } while (choice != 3);
}