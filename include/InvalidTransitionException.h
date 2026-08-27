#pragma once

#include <stdexcept>
#include <string>

class InvalidTransitionException : public std::runtime_error {
public:
    explicit InvalidTransitionException(const std::string& message)
        : std::runtime_error(message) {
    }
};