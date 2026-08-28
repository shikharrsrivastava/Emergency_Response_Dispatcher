#include "VehicleStatus.h"

std::string VehicleStatusToString(VehicleStatus status) {

    switch (status) {

        case VehicleStatus::AVAILABLE:
            return "AVAILABLE";

        case VehicleStatus::DISPATCHED:
            return "DISPATCHED";

        case VehicleStatus::ON_SCENE:
            return "ON_SCENE";

        case VehicleStatus::MAINTENANCE:
            return "MAINTENANCE";
    }

    return "UNKNOWN";
}