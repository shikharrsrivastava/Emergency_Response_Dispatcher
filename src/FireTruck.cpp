#include "FireTruck.h"

FireTruck::FireTruck(std::string callsign, Zone zone, bool hazmatEquipped)
    : ResponseVehicle(callsign, zone),
      hazmatEquipped(hazmatEquipped) {
}

bool FireTruck::isSuitableFor(const Incident& incident) const {
    if (incident.getType() == Type::FIRE) {
        return true;
    }

    if (incident.getType() == Type::HAZMAT) {
        return hazmatEquipped;
    }

    return false;
}

std::string FireTruck::categoryName() const {
    return "Fire Truck";
}

bool FireTruck::isHazmatEquipped() const {
    return hazmatEquipped;
}