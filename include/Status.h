#pragma once
#include<string>

enum class Status {
    UNTRIAGED,
    QUEUED,
    PENDING,
    DISPATCHED,
    IN_PROGRESS,
    RESOLVED
};

std::string statusToString(Status status);
