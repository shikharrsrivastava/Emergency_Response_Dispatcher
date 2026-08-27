#include "../include/Status.h"
#include<string>

std::string statusToString(Status status){
    if(status==Status::DISPATCHED){
        return "DISPATCHED";
    }
    else if(status==Status::IN_PROGRESS){
        return "IN_PROGRESS";
    }
    else if(status==Status::PENDING){
        return "PENDING";
    }
    else if(status==Status::QUEUED){
        return "QUEUED";
    }
    else if(status==Status::RESOLVED){
        return "RESOLVED";
    }
    else return "UNTRIAGED";
}