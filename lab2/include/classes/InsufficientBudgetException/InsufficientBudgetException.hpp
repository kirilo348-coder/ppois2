#pragma once
#include "../EmployeeNotFoundException/EmployeeNotFoundException.hpp"

namespace oceanarium {

class InsufficientBudgetException : public OceanariumException {
public:
    explicit InsufficientBudgetException(const std::string& message) : OceanariumException(message) {}
};

}
