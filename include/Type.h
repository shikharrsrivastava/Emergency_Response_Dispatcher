#pragma once
#include<string>

enum class Type{
    MEDICAL,
    FIRE,
    ACCIDENT,
    THEFT, 
    HAZMAT,
    RESCUE
};

std::string typeToString(Type type);