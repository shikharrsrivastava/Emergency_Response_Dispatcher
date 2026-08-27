#pragma once

#include "ResponseVehicle.h"

class PoliceVehicle : public ResponseVehicle {
public:
    PoliceVehicle(std::string callsign, Zone zone);

    bool isSuitableFor(const Incident& incident) const override;
    std::string categoryName() const override;
};