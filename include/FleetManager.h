#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ResponseVehicle.h"

class FleetManager {
private:
    std::vector<std::unique_ptr<ResponseVehicle>> vehicles;

public:
    void addVehicle(std::unique_ptr<ResponseVehicle> vehicle);

    ResponseVehicle* findVehicle(const std::string& callsign);

    std::vector<ResponseVehicle*> getAvailableSuitableVehicles(
        const Incident& incident
    ) const;

    const std::vector<std::unique_ptr<ResponseVehicle>>& getVehicles() const;
};