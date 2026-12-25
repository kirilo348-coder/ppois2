#pragma once
#include "../InvalidAnimalDataException/InvalidAnimalDataException.hpp"

namespace oceanarium {

class TankOvercapacityException : public OceanariumException {
public:
    explicit TankOvercapacityException(const std::string& message) : OceanariumException(message) {}
};

}
