#include "IncidentQueue.h"

void IncidentQueue::enqueue(Incident* incident) {
    incidents.push_back(incident);
}

Incident* IncidentQueue::dequeue() {
    if (incidents.empty()) {
        return nullptr;
    }

    int highestPriorityIndex = 0;

    for (int i = 1; i < static_cast<int>(incidents.size()); ++i) {
        if (static_cast<int>(incidents[i]->getPriority()) >
            static_cast<int>(incidents[highestPriorityIndex]->getPriority())) {
            highestPriorityIndex = i;
        }
    }

    Incident* selected = incidents[highestPriorityIndex];

    incidents.erase(incidents.begin() + highestPriorityIndex);

    return selected;
}

bool IncidentQueue::empty() const {
    return incidents.empty();
}

int IncidentQueue::size() const {
    return static_cast<int>(incidents.size());
}