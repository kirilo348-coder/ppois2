#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Cashier/Cashier.hpp"

namespace oceanarium {

class SecurityGuard : public Employee {
    std::string shift_;
    bool patrolReady_;
    int patrolCount_;
public:
    SecurityGuard(int id, std::string name)
        : Employee(id, std::move(name), "охранник", 950.0, 2),
          shift_("дневная"), patrolReady_(true), patrolCount_(0) {}
    bool recordPatrol() {
        if (!patrolReady_) return false;
        ++patrolCount_;
        return true;
    }
    bool patrolTank(const Tank& tank) {
        return tank.animalCount() <= static_cast<size_t>(tank.capacity()) && recordPatrol();
    }
    void setPatrolReadiness(bool ready) { patrolReady_ = ready; }
    int patrolCount() const { return patrolCount_; }
};

}
