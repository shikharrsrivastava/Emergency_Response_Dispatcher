#include "PoliceVehicle.h"

PoliceVehicle::PoliceVehicle(std::string callsign, Zone zone)
    : ResponseVehicle(callsign, zone) {
}

bool PoliceVehicle::isSuitableFor(const Incident& incident) const {
    if (incident.getType() == Type::THEFT) {
        return true;
    }

    return false;
}

std::string PoliceVehicle::categoryName() const {
    return "Police Vehicle";
}