#pragma once
#include<string>

enum class VehicleStatus{
    AVAILABLE,
    DISPATCHED,
    ON_SCENE,
    MAINTENANCE,
    RETIRED
};

std::string VehicleStatusToString(VehicleStatus veh_status);