#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Shark/Shark.hpp"

namespace oceanarium {

class Ray : public Fish {
    double wingspan_;
    bool venomous_;
    std::string rayType_;
public:
    Ray(int id, std::string name, int age, double weight, double length)
        : Fish(id, std::move(name), "скат", age, weight, length, "неизвестен", "моллюски", 12.0),
          wingspan_(length * 1.8), venomous_(true), rayType_("скат-хвостокол") {}
    bool canDefendItself() const { return venomous_; }
    double requiredViewingDistance() const { return wingspan_ * 1.5; }
};

}
