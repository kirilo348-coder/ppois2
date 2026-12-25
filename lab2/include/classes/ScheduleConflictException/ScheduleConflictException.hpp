#pragma once
#include "../SupplyNotFoundException/SupplyNotFoundException.hpp"

namespace oceanarium {

class ScheduleConflictException : public OceanariumException {
public:
    explicit ScheduleConflictException(const std::string& message) : OceanariumException(message) {}
};

}
