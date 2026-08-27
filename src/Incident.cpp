#include "../include/Incident.h"
#include "../include/InvalidTransitionException.h"

Incident::Incident(int id, Type type, Zone location, std::string description) {
    this->id = id;
    this->type = type;
    this->location = location;
    this->description = description;
}

int Incident::getID() const{
    return this->id;
}
Type Incident::getType() const{
    return this->type;
}
Zone Incident::getLocation() const {
    return this->location;
}
std::string Incident::getDescription() const{
    return this->description;
}
Priority Incident::getPriority() const{
    return this->priority;
}
Status Incident::getStatus() const{
    return this->status;
}

void Incident::assignPriority(Priority priority){
    this->priority=priority;
}

void Incident::markAsQueued() {

    if (status != Status::UNTRIAGED) {
        throw InvalidTransitionException(
            "Incident can only move to QUEUED from UNTRIAGED."
        );
    }

    status = Status::QUEUED;
}

void Incident::markAsPending() {

    if (status != Status::QUEUED) {
        throw InvalidTransitionException(
            "Incident can only move to PENDING from QUEUED."
        );
    }

    status = Status::PENDING;
}

void Incident::markAsDispatched() {

    if (status != Status::QUEUED &&
        status != Status::PENDING) {

        throw InvalidTransitionException(
            "Incident can only move to DISPATCHED from QUEUED or PENDING."
        );
    }

    status = Status::DISPATCHED;
}

void Incident::markAsIn_Progress() {

    if (status != Status::DISPATCHED) {
        throw InvalidTransitionException(
            "Incident can only move to IN_PROGRESS from DISPATCHED."
        );
    }

    status = Status::IN_PROGRESS;
}

void Incident::markAsResolved() {

    if (status != Status::IN_PROGRESS) {
        throw InvalidTransitionException(
            "Incident can only move to RESOLVED from IN_PROGRESS."
        );
    }

    status = Status::RESOLVED;
}

std::string Incident::getAssignedVehicleCallsign() const {
    return assignedVehicleCallsign;
}

void Incident::assignVehicle(const std::string& callsign) {
    assignedVehicleCallsign = callsign;
}
