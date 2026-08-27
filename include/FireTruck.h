#pragma once

#include "ResponseVehicle.h"

class FireTruck : public ResponseVehicle {
private:
    bool hazmatEquipped;

public:
    FireTruck(std::string callsign, Zone zone, bool hazmatEquipped);

    bool isSuitableFor(const Incident& incident) const override;
    std::string categoryName() const override;
    bool isHazmatEquipped() const;
};