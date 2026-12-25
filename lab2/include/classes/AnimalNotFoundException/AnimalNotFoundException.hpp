#pragma once
#include "../TankNotFoundException/TankNotFoundException.hpp"

namespace oceanarium {

class AnimalNotFoundException : public OceanariumException {
public:
    explicit AnimalNotFoundException(const std::string& message) : OceanariumException(message) {}
};

}
