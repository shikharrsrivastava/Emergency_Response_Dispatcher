#include<string>
#include "../include/Type.h"

std::string typeToString(Type type){
    switch(type){
        case Type::ACCIDENT:
        return "ACCIDENT";
    

        case Type::MEDICAL:
        return "MEDICAL";
    

        case Type::FIRE:
        return "FIRE";
    

        case Type::THEFT:
        return "THEFT";
     
        case Type::HAZMAT:
        return "HAZMAT";

        case Type::RESCUE:
        return "RESCUE";
    }    
}