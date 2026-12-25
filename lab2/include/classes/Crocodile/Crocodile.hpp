#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../SeaSnake/SeaSnake.hpp"

namespace oceanarium {

class Crocodile : public Reptile {
    double biteForce_;
    bool ambushHunter_;
    int toothCount_;
public:
    Crocodile(int id, std::string name, int age, double weight)
        : Reptile(id, std::move(name), "крокодил", age, weight, 300.0),
          biteForce_(5000.0), ambushHunter_(true), toothCount_(64) {}
    bool canAmbush() const { return ambushHunter_; }
    double huntingPower() const { return biteForce_ * toothCount_; }
};

}
