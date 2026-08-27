#include "NearestAvailablePolicy.h"
#include "ZoneDistance.h"

ResponseVehicle* NearestAvailablePolicy::selectVehicle(
    const std::vector<ResponseVehicle*>& candidates,
    const Incident& incident
) const {
    if (candidates.empty()) {
        return nullptr;
    }

    ResponseVehicle* nearest = candidates[0];

    int nearestDistance = ZoneDistance::distanceBetween(
        incident.getLocation(),
        nearest->getZone()
    );

    for (std::size_t i = 1; i < candidates.size(); ++i) {

        int currentDistance = ZoneDistance::distanceBetween(
            incident.getLocation(),
            candidates[i]->getZone()
        );

        if (currentDistance < nearestDistance) {
            nearest = candidates[i];
            nearestDistance = currentDistance;
        }
    }

    return nearest;
}

std::string NearestAvailablePolicy::name() const {
    return "Nearest Available";
}