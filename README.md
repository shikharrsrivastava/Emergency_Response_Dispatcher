# Emergency Response Dispatcher

A **C++17 Object-Oriented Programming project** that simulates an emergency response dispatch system.

The project is designed primarily to demonstrate **encapsulation, abstraction, inheritance, and runtime polymorphism** through a realistic domain model rather than by artificially adding OOP patterns.

---

## Project Focus

The core objective of this project is to demonstrate how object-oriented design can model a real emergency dispatch system.

The project contains two major polymorphic subsystems.

### 1. Response Vehicle Hierarchy

```text
                 ResponseVehicle
                       │
          ┌────────────┼────────────┐
          │            │            │
          ▼            ▼            ▼
      Ambulance    FireTruck    PoliceVehicle
```

Different vehicle types implement their own incident-suitability rules.

### 2. Dispatch Policy Hierarchy

```text
                 DispatchPolicy
                       │
              ┌────────┴────────┐
              ▼                 ▼
   NearestAvailablePolicy   LoadBalancedPolicy
```

The dispatcher can switch between different vehicle-selection strategies at runtime.

These two hierarchies provide the project's primary demonstrations of inheritance and runtime polymorphism.

---

## OOP Concepts Demonstrated

### Encapsulation

Important domain objects protect their internal state and expose controlled operations instead of allowing unrestricted modification.

Examples include:

- Incident
- ResponseVehicle
- IncidentManager
- FleetManager
- IncidentQueue
- EventHistory

For example, an incident cannot simply have its status changed arbitrarily. Lifecycle methods enforce valid transitions.

```text
UNTRIAGED
    ↓
QUEUED
    ↓
DISPATCHED
    ↓
IN_PROGRESS
    ↓
RESOLVED
```

Invalid transitions are rejected using `InvalidTransitionException`.

### Abstraction

The project contains two major abstractions:

- ResponseVehicle
- DispatchPolicy

The rest of the system can work with these interfaces without needing to depend on a particular concrete implementation.

For example:

```cpp
vehicle->isSuitableFor(incident);
```

asks a response vehicle whether it can handle an incident without requiring the dispatcher to know whether that vehicle is an ambulance, fire truck, or police vehicle.

Similarly:

```cpp
policy->selectVehicle(candidates, incident);
```

allows the dispatcher to use different selection algorithms through the same abstraction.

### Inheritance

**Response Vehicle Hierarchy**

```text
ResponseVehicle
├── Ambulance
├── FireTruck
└── PoliceVehicle
```

These are genuine IS-A relationships.

The derived classes contain behavior that genuinely differs, particularly their incident-suitability rules.

**Dispatch Policy Hierarchy**

```text
DispatchPolicy
├── NearestAvailablePolicy
└── LoadBalancedPolicy
```

Both policies solve the same problem—selecting a vehicle—but use different algorithms.

### Runtime Polymorphism

Runtime polymorphism is one of the main goals of the project.

**Vehicle Polymorphism**

```cpp
vehicle->isSuitableFor(incident);
```

The call is made through a `ResponseVehicle*`, while the actual behavior is determined by the concrete runtime type.

For example:

```text
ResponseVehicle*
       │
       ├── Ambulance
       │
       ├── FireTruck
       │
       └── PoliceVehicle
```

**Strategy Polymorphism**

```cpp
policy->selectVehicle(candidates, incident);
```

The same Dispatcher can work with either:

`NearestAvailablePolicy`

or:

`LoadBalancedPolicy`

and the policy can be replaced at runtime.

This gives the project two independent, meaningful uses of runtime polymorphism.

---

## Why Some Things Are Deliberately NOT Inherited

The project does not create unnecessary inheritance hierarchies.

For example, incidents are represented using:

```text
enum class Type
```

rather than:

```text
Incident
├── MedicalIncident
├── FireIncident
├── TheftIncident
└── ...
```

Similarly, `Zone`, `Priority`, `Status`, and `VehicleStatus` are values rather than classes.

This is intentional.

These concepts represent categories and state values, not interchangeable objects with independently varying behavior.

The project therefore uses inheritance where behavior genuinely varies and composition/enums where they provide the better model.

---

## Composition and Ownership

```text
Dispatcher
├── HAS-A DispatchPolicy
├── USES IncidentManager
├── USES FleetManager
├── USES IncidentQueue
└── USES EventHistory
```

The dispatcher owns its current DispatchPolicy using:

```cpp
std::unique_ptr<DispatchPolicy>
```

The fleet is owned by FleetManager through:

```cpp
std::vector<std::unique_ptr<ResponseVehicle>>
```

This demonstrates:

- composition
- ownership
- RAII
- `std::unique_ptr`
- polymorphic collections
- references and non-owning pointers

---

## Dispatch Flow

A typical incident follows this lifecycle:

```text
Customer reports incident
          ↓
Incident created
          ↓
Priority assigned
          ↓
Incident queued
          ↓
Dispatcher
          ↓
FleetManager finds suitable + available vehicles
          ↓
DispatchPolicy selects a vehicle
          ↓
Vehicle dispatched
          ↓
Incident IN_PROGRESS
          ↓
Incident RESOLVED
```

If no suitable available vehicle exists:

```text
QUEUED
   ↓
PENDING
   ↓
Vehicle becomes available
   ↓
Pending incidents retried by priority
   ↓
DISPATCHED
```

Priority therefore matters both during initial queue dispatch and when pending incidents compete for a newly available vehicle.

---

## Vehicle Suitability

Suitability is implemented polymorphically.

**Ambulance**

Supports:

- MEDICAL
- ACCIDENT
- critical medical incidents depend on ALS capability

**Fire Truck**

Supports:

- FIRE
- HAZMAT when hazmat-equipped

**Police Vehicle**

Supports:

- THEFT

The important design point is that suitability depends on the actual vehicle's rules and capabilities rather than a central type-checking table.

---

## Dispatch Strategies

**Nearest Available**

Selects the suitable available vehicle with the smallest zone distance.

```text
Incident
   ↓
Suitable vehicles
   ↓
Available vehicles
   ↓
Nearest vehicle selected
```

**Load Balanced**

Selects a suitable available vehicle using its accumulated dispatch count.

```text
Incident
   ↓
Suitable vehicles
   ↓
Available vehicles
   ↓
Least-used vehicle selected
```

The strategy can be changed through the Admin Portal without changing the Dispatcher itself.

---

## Priority Queue

`IncidentQueue` maintains queued incidents and selects the highest-priority incident when `dequeue()` is called.

The queue is implemented using:

```cpp
std::vector<Incident*>
```

with explicit priority comparison.

Example:

```text
Inserted:
LOW
CRITICAL
HIGH

Dispatch order:
CRITICAL
HIGH
LOW
```

The queue is part of the real dispatch workflow through:

`Dispatch Next Queued Incident`

Pending incidents are also retried according to priority when a vehicle becomes available.

---

## Incident and Vehicle State Management

### Incident States

- UNTRIAGED
- QUEUED
- PENDING
- DISPATCHED
- IN_PROGRESS
- RESOLVED

### Vehicle States

- AVAILABLE
- DISPATCHED
- ON_SCENE
- MAINTENANCE

Vehicles form a fixed fleet for the application.

Maintenance is reversible:

```text
AVAILABLE
    ↓
MAINTENANCE
    ↓
AVAILABLE
```

A vehicle in maintenance is temporarily unavailable for dispatch.

---

## Exception Handling

Invalid domain state transitions throw:

`InvalidTransitionException`

which derives from:

`std::runtime_error`

The portal layer catches domain exceptions so invalid operations do not terminate the application.

Example:

```text
Attempt invalid operation
        ↓
InvalidTransitionException
        ↓
AdminPortal catches exception
        ↓
Error shown to user
        ↓
Application continues running
```

---

## Event History

Important system events are recorded separately from incident objects.

Example:

```text
EVT-000001 | INCIDENT_CREATED
EVT-000002 | PRIORITY_ASSIGNED
EVT-000003 | INCIDENT_QUEUED
EVT-000004 | VEHICLE_DISPATCHED
EVT-000005 | INCIDENT_IN_PROGRESS
EVT-000006 | INCIDENT_RESOLVED
```

Incident IDs and event IDs are independent sequences.

Event history therefore provides a chronological audit trail of what happened during the system's operation.

Event IDs continue correctly across application restarts.

---

## Persistence

The application persists:

- incidents
- vehicles
- event history

State is saved to text files and reconstructed when the application starts.

The persistence layer stores enough information to reconstruct the concrete vehicle type and restore its state.

Example:

```text
Application running
      ↓
Objects in memory
      ↓
Serialize to text files
      ↓
Application exits
      ↓
Application restarts
      ↓
Read text files
      ↓
Reconstruct objects
```

Incident IDs and event IDs continue correctly after restart.

Vehicle state, including dispatch count and capability information, is also restored.

---

## Architecture

```text
                         main.cpp
                            │
                ┌───────────┴───────────┐
                ▼                       ▼
          UserPortal              AdminPortal
                │                       │
                └───────────┬───────────┘
                            ▼
                       Dispatcher
                            │
          ┌─────────────────┼─────────────────┐
          ▼                 ▼                 ▼
   Incident side      Vehicle side      Policy side
          │                 │                 │
          ▼                 ▼                 ▼
 IncidentManager       FleetManager     DispatchPolicy
 IncidentQueue         ResponseVehicle      │
                           │          ┌──────┴──────┐
                           ▼          ▼             ▼
                      Ambulance   Nearest       Load
                      FireTruck   Available      Balanced
                      Police
```

Supporting services:

- EventHistory
- PersistenceManager
- ZoneDistance

The architecture separates presentation, orchestration, domain management, and supporting services.

---

## Project Structure

```text
Emergency_Response_Dispatcher/
│
├── CMakeLists.txt
├── README.md
├── main.cpp
│
├── include/
│   ├── AdminPortal.h
│   ├── Ambulance.h
│   ├── DispatchPolicy.h
│   ├── Dispatcher.h
│   ├── Event.h
│   ├── EventHistory.h
│   ├── EventType.h
│   ├── FireTruck.h
│   ├── FleetManager.h
│   ├── Incident.h
│   ├── IncidentManager.h
│   ├── IncidentQueue.h
│   ├── InvalidTransitionException.h
│   ├── LoadBalancedPolicy.h
│   ├── NearestAvailablePolicy.h
│   ├── PersistenceManager.h
│   ├── PoliceVehicle.h
│   ├── Priority.h
│   ├── ResponseVehicle.h
│   ├── Status.h
│   ├── Type.h
│   ├── UserPortal.h
│   ├── VehicleStatus.h
│   ├── Zone.h
│   └── ZoneDistance.h
│
├── src/
│   └── *.cpp
│
└── data/
    └── runtime persistence files
```

---

## Technologies and C++ Concepts

- C++17
- Object-Oriented Programming
- Encapsulation
- Abstraction
- Inheritance
- Runtime polymorphism
- Composition
- Strategy Pattern
- RAII
- `std::unique_ptr`
- `std::vector`
- references and pointers
- `enum class`
- exceptions
- file I/O
- serialization / deserialization
- CMake
- command-line interface

---

## Testing

The project was tested through functional and failure-oriented scenarios, including:

- incident lifecycle transitions
- vehicle lifecycle transitions
- invalid state-transition handling
- vehicle suitability
- runtime polymorphism
- priority ordering
- runtime dispatch-policy switching
- pending incidents
- priority-aware pending retry
- maintenance / return-to-service
- event-history persistence
- incident persistence
- vehicle persistence
- restart recovery
- invalid CLI input
- full end-to-end application workflows

Key behaviors verified include:

```text
CRITICAL > HIGH > MEDIUM > LOW
```

for priority-driven dispatch ordering,

and:

```text
available resource
      ↓
highest-priority pending incident
      ↓
dispatch
```

for pending-incident recovery.

---

## Build

From the project root:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Run

From the project root:

```bash
./build/EmergencyResponseDispatcher
```

---

## Example End-to-End Workflow

```text
Customer
   ↓
Report incident
   ↓
Receive Incident ID
   ↓
Admin
   ↓
Triage / assign priority
   ↓
Incident enters priority queue
   ↓
Dispatch next queued incident
   ↓
Suitable vehicle selected
   ↓
Vehicle dispatched
   ↓
Incident progresses
   ↓
Incident resolved
   ↓
Vehicle becomes available
   ↓
Pending incidents reconsidered by priority
   ↓
Event history updated
   ↓
State persisted
   ↓
Application restarts
   ↓
State reconstructed
```

---

## Design Philosophy

The main goal of the project is not to maximize the number of classes or design patterns.

Instead, it focuses on:

**Using OOP where the domain genuinely benefits from it.**

The strongest examples are the two polymorphic subsystems:

```text
ResponseVehicle
        ↓
different vehicle behavior
```

and:

```text
DispatchPolicy
        ↓
different dispatch algorithms
```

while simpler concepts remain simple:

- Type
- Zone
- Priority
- Status
- VehicleStatus

This distinction is intentional.

The project deliberately avoids creating inheritance hierarchies merely to make the code appear more object-oriented.

---

## Author

**Shikhar Srivastava**

C++ / OOP project focused on object-oriented design, runtime polymorphism, resource management, persistence, and system architecture.