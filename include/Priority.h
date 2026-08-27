#pragma once
#include<string>

enum class Priority{
    UNASSIGNED, 
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

std::string priorityToString(Priority priority);