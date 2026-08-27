#pragma once

#include <string>

#include "Incident.h"
#include "VehicleStatus.h"
#include "Zone.h"

class ResponseVehicle {
protected:
    std::string callsign;
    Zone zone;
    VehicleStatus status = VehicleStatus::AVAILABLE;
    int timesDispatched = 0;

public:
    ResponseVehicle(std::string callsign, Zone zone);

    virtual bool isSuitableFor(
        const Incident& incident
    ) const = 0;

    virtual std::string categoryName() const = 0;

    // Provides vehicle-specific data needed by persistence.
    // Base implementation is "0" for vehicles with no special capability.
    virtual std::string getCapabilityField() const;

    void dispatch();
    void arriveOnScene();
    void becomeAvailable();
    void sendToMaintenance();
    void retire();

    std::string getCallsign() const;
    Zone getZone() const;
    VehicleStatus getStatus() const;
    int getTimesDispatched() const;

    void restoreState(
        VehicleStatus status,
        int timesDispatched
    );

    virtual ~ResponseVehicle() = default;
};