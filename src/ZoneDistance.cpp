#include "ZoneDistance.h"

int ZoneDistance::distanceBetween(Zone first, Zone second) {

    if (first == second) {
        return 0;
    }

    switch (first) {
        case Zone::A:
            switch (second) {
                case Zone::B: return 1;
                case Zone::C: return 2;
                case Zone::D: return 3;
                case Zone::E: return 4;
                default: return 0;
            }

        case Zone::B:
            switch (second) {
                case Zone::A: return 1;
                case Zone::C: return 1;
                case Zone::D: return 2;
                case Zone::E: return 3;
                default: return 0;
            }

        case Zone::C:
            switch (second) {
                case Zone::A: return 2;
                case Zone::B: return 1;
                case Zone::D: return 1;
                case Zone::E: return 2;
                default: return 0;
            }

        case Zone::D:
            switch (second) {
                case Zone::A: return 3;
                case Zone::B: return 2;
                case Zone::C: return 1;
                case Zone::E: return 1;
                default: return 0;
            }

        case Zone::E:
            switch (second) {
                case Zone::A: return 4;
                case Zone::B: return 3;
                case Zone::C: return 2;
                case Zone::D: return 1;
                default: return 0;
            }
    }

    return 0;
}