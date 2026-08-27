#pragma once
#include <string>
#include "Priority.h"
#include "Status.h"
#include "Zone.h"
#include "Type.h"

class Incident{
    private:
    int id;
    Type type;
    Zone location;
    std::string description;
    Priority priority = Priority::UNASSIGNED;
    Status status = Status::UNTRIAGED;
    std::string assignedVehicleCallsign;

    public:
    Incident(int id, Type type, Zone location, std::string description);

    int getID() const;
    Type getType() const;
    Zone getLocation() const;
    std::string getDescription() const;
    Priority getPriority() const;
    Status getStatus() const;

    void assignPriority(Priority priority);

    void markAsQueued();
    void markAsPending();
    void markAsDispatched();
    void markAsIn_Progress();
    void markAsResolved();

    std::string getAssignedVehicleCallsign() const;
    void assignVehicle(const std::string& callsign);
};