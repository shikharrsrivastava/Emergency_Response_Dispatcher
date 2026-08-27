#pragma once

#include <string>

#include "ResponseVehicle.h"

class Ambulance : public ResponseVehicle {
private:
    bool advancedLifeSupport;

public:
    Ambulance(
        std::string callsign,
        Zone zone,
        bool advancedLifeSupport
    );

    bool isSuitableFor(
        const Incident& incident
    ) const override;

    std::string categoryName() const override;

    std::string getCapabilityField() const override;

    bool hasAdvancedLifeSupport() const;
};