# Emergency Response Dispatcher

A C++17 console-based emergency response dispatch system designed to
demonstrate object-oriented programming, runtime polymorphism,
strategy-based dispatching, resource ownership, persistence, and
layered application design.

## Features

- Incident reporting and tracking
- Incident prioritization
- Priority-based incident queue
- Emergency response vehicle management
- Vehicle suitability matching
- Nearest Available dispatch policy
- Load Balanced dispatch policy
- Runtime dispatch-policy switching
- Pending incident handling and automatic retry
- Incident and vehicle lifecycle management
- Event history with sequential event IDs
- Persistent incidents, vehicles, and event history
- Customer and administrator CLI portals
- Input validation
- Invalid state-transition handling using exceptions
- CMake-based build system

## Architecture

```text
main.cpp
   |
   +-- UserPortal / AdminPortal
   |
   +-- Dispatcher
   |
   +-- IncidentManager
   +-- FleetManager
   +-- IncidentQueue
   |
   +-- Domain entities
   |     +-- Incident
   |     +-- ResponseVehicle
   |            +-- Ambulance
   |            +-- FireTruck
   |            +-- PoliceVehicle
   |
   +-- DispatchPolicy
   |     +-- NearestAvailablePolicy
   |     +-- LoadBalancedPolicy
   |
   +-- EventHistory
   +-- PersistenceManager
   +-- ZoneDistance