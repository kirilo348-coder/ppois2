#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../ShowTank/ShowTank.hpp"

namespace oceanarium {

class QuarantineTank : public Tank {
    int isolationDays_;
    bool uvLight_;
    bool separateFiltration_;
public:
    QuarantineTank(int id, std::string name, double volume, Location location,
                   WaterParameters water)
        : Tank(id, std::move(name), volume, 5.0, 3.0, 2.0, 3, std::move(location),
               std::move(water)),
          isolationDays_(14), uvLight_(true), separateFiltration_(true) {}
    bool isolationComplete(int days) const { return days >= isolationDays_; }
    bool requiresSpecialFiltration() const { return separateFiltration_; }
    bool requiresUvTreatment() const { return uvLight_; }
};

}
