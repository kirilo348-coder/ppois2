#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Fish/Fish.hpp"

namespace oceanarium {

class Shark : public Fish {
    double biteForce_;
    bool dangerous_;
    int teethCount_;
public:
    Shark(int id, std::string name, int age, double weight, double length)
        : Fish(id, std::move(name), "акула", age, weight, length, "неизвестен", "рыба", 40.0),
          biteForce_(800.0), dangerous_(true), teethCount_(300) {}
    double biteForce() const { return biteForce_; }
    bool dangerous() const { return dangerous_; }
    int teethCount() const { return teethCount_; }
    bool requiresSecureTank() const { return dangerous_ && teethCount_ > 0; }
    double threatScore() const { return biteForce_ * (dangerous_ ? 1.0 : 0.25); }
};

}
