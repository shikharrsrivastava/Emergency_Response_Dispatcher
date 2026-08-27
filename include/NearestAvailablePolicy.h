#pragma once

#include "DispatchPolicy.h"

class NearestAvailablePolicy : public DispatchPolicy {
public:
    ResponseVehicle* selectVehicle(
        const std::vector<ResponseVehicle*>& candidates,
        const Incident& incident
    ) const override;

    std::string name() const override;
};