#pragma once
#include "../InsufficientBudgetException/InsufficientBudgetException.hpp"

namespace oceanarium {

class SupplyNotFoundException : public OceanariumException {
public:
    explicit SupplyNotFoundException(const std::string& message) : OceanariumException(message) {}
};

}
