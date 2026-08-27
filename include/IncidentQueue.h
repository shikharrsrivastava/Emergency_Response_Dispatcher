#pragma once

#include <vector>

#include "Incident.h"

class IncidentQueue {
private:
    std::vector<Incident*> incidents;

public:
    void enqueue(Incident* incident);

    Incident* dequeue();

    bool empty() const;

    int size() const;
};