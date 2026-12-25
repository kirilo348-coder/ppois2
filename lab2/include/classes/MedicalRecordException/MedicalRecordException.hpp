#pragma once
#include "../FeedingScheduleException/FeedingScheduleException.hpp"

namespace oceanarium {

class MedicalRecordException : public OceanariumException {
public:
    explicit MedicalRecordException(const std::string& message) : OceanariumException(message) {}
};

}
