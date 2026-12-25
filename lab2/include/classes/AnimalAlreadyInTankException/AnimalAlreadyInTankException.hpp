#pragma once
#include "../AnimalNotFoundException/AnimalNotFoundException.hpp"

namespace oceanarium {

class AnimalAlreadyInTankException : public OceanariumException {
public:
    explicit AnimalAlreadyInTankException(const std::string& message) : OceanariumException(message) {}
};

}
