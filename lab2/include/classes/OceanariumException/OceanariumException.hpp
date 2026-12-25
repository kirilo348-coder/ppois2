#pragma once
#include <stdexcept>
#include <string>

namespace oceanarium {

class OceanariumException : public std::runtime_error {
public:
    explicit OceanariumException(const std::string& message) : std::runtime_error(message) {}
};

}
