#include "../include/VehicleStatus.h"
#include<string>

std::string VehicleStatusToString(VehicleStatus veh_stat){
    if(veh_stat == VehicleStatus::AVAILABLE){
        return "AVAILABLE";
    }
    else if(veh_stat == VehicleStatus::DISPATCHED){
        return "DISPATCHED";
    }
    else if(veh_stat == VehicleStatus::MAINTENANCE){
        return "MAINTENANCE";
    }
    else if(veh_stat == VehicleStatus::ON_SCENE){
        return "ON_SCENE";
    }
    else return "RETIRED";
};