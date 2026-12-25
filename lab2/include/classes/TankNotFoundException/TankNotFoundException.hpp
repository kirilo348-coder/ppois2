#pragma once
#include "../OceanariumException/OceanariumException.hpp"

namespace oceanarium {

class TankNotFoundException : public OceanariumException {
public:
    explicit TankNotFoundException(const std::string& message) : OceanariumException(message) {}
};

}
