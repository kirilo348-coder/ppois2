#pragma once
#include "../AnimalAlreadyInTankException/AnimalAlreadyInTankException.hpp"

namespace oceanarium {

class InvalidAnimalDataException : public OceanariumException {
public:
    explicit InvalidAnimalDataException(const std::string& message) : OceanariumException(message) {}
};

}
