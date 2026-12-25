#pragma once
#include "../TankOvercapacityException/TankOvercapacityException.hpp"

namespace oceanarium {

class WaterParametersException : public OceanariumException {
public:
    explicit WaterParametersException(const std::string& message) : OceanariumException(message) {}
};

}
