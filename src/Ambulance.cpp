#include "Ambulance.h"

Ambulance::Ambulance(
    std::string callsign,
    Zone zone,
    bool advancedLifeSupport
)
    : ResponseVehicle(callsign, zone),
      advancedLifeSupport(advancedLifeSupport) {
}

bool Ambulance::isSuitableFor(
    const Incident& incident
) const {

    if (incident.getType() == Type::MEDICAL) {

        if (incident.getPriority() == Priority::CRITICAL) {
            return advancedLifeSupport;
        }

        return true;
    }

    if (incident.getType() == Type::ACCIDENT) {
        return true;
    }

    return false;
}

std::string Ambulance::categoryName() const {
    return "Ambulance";
}

std::string Ambulance::getCapabilityField() const {
    return advancedLifeSupport ? "1" : "0";
}

bool Ambulance::hasAdvancedLifeSupport() const {
    return advancedLifeSupport;
}