#include "LoadBalancedPolicy.h"

ResponseVehicle* LoadBalancedPolicy::selectVehicle(
    const std::vector<ResponseVehicle*>& candidates,
    const Incident& incident
) const {
    if (candidates.empty()) {
        return nullptr;
    }

    ResponseVehicle* leastUsed = candidates[0];

    for (std::size_t i = 1; i < candidates.size(); ++i) {
        if (candidates[i]->getTimesDispatched() <
            leastUsed->getTimesDispatched()) {

            leastUsed = candidates[i];
        }
    }

    return leastUsed;
}

std::string LoadBalancedPolicy::name() const {
    return "Load Balanced";
}