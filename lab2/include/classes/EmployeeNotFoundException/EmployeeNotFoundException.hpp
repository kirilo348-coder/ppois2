#pragma once
#include "../MedicalRecordException/MedicalRecordException.hpp"

namespace oceanarium {

class EmployeeNotFoundException : public OceanariumException {
public:
    explicit EmployeeNotFoundException(const std::string& message) : OceanariumException(message) {}
};

}
