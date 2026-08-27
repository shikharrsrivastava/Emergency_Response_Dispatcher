#include "FleetManager.h"

void FleetManager::addVehicle(std::unique_ptr<ResponseVehicle> vehicle) {
    vehicles.push_back(std::move(vehicle));
}

ResponseVehicle* FleetManager::findVehicle(const std::string& callsign) {
    for (const auto& vehicle : vehicles) {
        if (vehicle->getCallsign() == callsign) {
            return vehicle.get();
        }
    }

    return nullptr;
}

std::vector<ResponseVehicle*> FleetManager::getAvailableSuitableVehicles(
    const Incident& incident
) const {
    std::vector<ResponseVehicle*> candidates;

    for (const auto& vehicle : vehicles) {

        if (vehicle->getStatus() != VehicleStatus::AVAILABLE) {
            continue;
        }

        if (!vehicle->isSuitableFor(incident)) {
            continue;
        }

        candidates.push_back(vehicle.get());
    }

    return candidates;
}

const std::vector<std::unique_ptr<ResponseVehicle>>&
FleetManager::getVehicles() const {
    return vehicles;
}