#include<string>
#include "../include/Zone.h"

std::string zoneToString(Zone zone){
    switch(zone){
        case Zone::A:
            return "A";
            break;  
        case Zone::B:
            return "B";
            break; 
        case Zone::C:
            return "C";
            break; 
        case Zone::D:
            return "D";
            break; 
        case Zone::E:
            return "E";
            break;  
        default:
        return "INVALID LOCATION";                     
    }
}