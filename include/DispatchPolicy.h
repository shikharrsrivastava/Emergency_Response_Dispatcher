#pragma once

#include <string>
#include <vector>

#include "ResponseVehicle.h"
#include "Incident.h"

class DispatchPolicy {
public:
    virtual ResponseVehicle* selectVehicle(
        const std::vector<ResponseVehicle*>& candidates,
        const Incident& incident
    ) const = 0;

    virtual std::string name() const = 0;

    virtual ~DispatchPolicy() = default;
};