#include "../include/Priority.h"
#include<string>

std::string priorityToString(Priority priority){
    if(priority==Priority::CRITICAL){
        return "CRITICAL";
    }
    else if(priority==Priority::HIGH){
        return "HIGH";
    }
    else if(priority==Priority::LOW){
        return "LOW";
    }
    else if(priority==Priority::MEDIUM){
        return "MEDIUM";
    }
    else if(priority==Priority::LOW){
        return "LOW";
    }
    else{
        return "UNASSIGNED";
    }
}
