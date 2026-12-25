#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Employee/Employee.hpp"

namespace oceanarium {

class Aquarist : public Employee {
    int certificationLevel_;
    bool divingCertified_;
    std::string specialization_;
public:
    Aquarist(int id, std::string name, int experience)
        : Employee(id, std::move(name), "аквариумист", 1400.0, experience),
          certificationLevel_(2), divingCertified_(true), specialization_("морская фауна") {}
    bool canDiveToTank(int depth) const { return divingCertified_ && depth <= certificationLevel_ * 10; }
    bool inspectTank(const Tank& tank) const {
        return canDiveToTank(static_cast<int>(tank.depth())) && tank.water().isHealthy();
    }
    bool shouldInspectWater(const WaterParameters& water) const {
        return !water.isHealthy() || water.needsWaterChange() || water.needsAeration();
    }
    bool specializesIn(std::string speciesGroup) const {
        return specialization_ == speciesGroup;
    }
};

}
