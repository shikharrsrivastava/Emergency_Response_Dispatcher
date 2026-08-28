#pragma once

#include <string>

enum class VehicleStatus {
    AVAILABLE,
    DISPATCHED,
    ON_SCENE,
    MAINTENANCE
};

std::string VehicleStatusToString(VehicleStatus status);