#pragma once
#include "../WaterParametersException/WaterParametersException.hpp"

namespace oceanarium {

class FeedingScheduleException : public OceanariumException {
public:
    explicit FeedingScheduleException(const std::string& message) : OceanariumException(message) {}
};

}
