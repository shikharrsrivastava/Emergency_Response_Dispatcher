#include "ResponseVehicle.h"
#include "InvalidTransitionException.h"

ResponseVehicle::ResponseVehicle(
    std::string callsign,
    Zone zone
)
    : callsign(callsign),
      zone(zone) {
}

std::string ResponseVehicle::getCapabilityField() const {
    return "0";
}

void ResponseVehicle::dispatch() {

    if (status != VehicleStatus::AVAILABLE) {

        throw InvalidTransitionException(
            "Vehicle must be AVAILABLE before dispatch."
        );
    }

    status = VehicleStatus::DISPATCHED;

    ++timesDispatched;
}

void ResponseVehicle::arriveOnScene() {

    if (status != VehicleStatus::DISPATCHED) {

        throw InvalidTransitionException(
            "Vehicle must be DISPATCHED before arriving on scene."
        );
    }

    status = VehicleStatus::ON_SCENE;
}

void ResponseVehicle::becomeAvailable() {

    if (status != VehicleStatus::ON_SCENE &&
        status != VehicleStatus::DISPATCHED) {

        throw InvalidTransitionException(
            "Vehicle can only become AVAILABLE from DISPATCHED or ON_SCENE."
        );
    }

    status = VehicleStatus::AVAILABLE;
}

void ResponseVehicle::sendToMaintenance() {

    if (status != VehicleStatus::AVAILABLE) {

        throw InvalidTransitionException(
            "Vehicle must be AVAILABLE before entering MAINTENANCE."
        );
    }

    status = VehicleStatus::MAINTENANCE;
}

void ResponseVehicle::retire() {

    if (status != VehicleStatus::AVAILABLE &&
        status != VehicleStatus::MAINTENANCE) {

        throw InvalidTransitionException(
            "Vehicle can only be RETIRED from AVAILABLE or MAINTENANCE."
        );
    }

    status = VehicleStatus::RETIRED;
}

std::string ResponseVehicle::getCallsign() const {
    return callsign;
}

Zone ResponseVehicle::getZone() const {
    return zone;
}

VehicleStatus ResponseVehicle::getStatus() const {
    return status;
}

int ResponseVehicle::getTimesDispatched() const {
    return timesDispatched;
}

void ResponseVehicle::restoreState(
    VehicleStatus status,
    int timesDispatched
) {
    this->status = status;
    this->timesDispatched = timesDispatched;
}