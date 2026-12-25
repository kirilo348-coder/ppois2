#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Otter/Otter.hpp"

namespace oceanarium {

class Penguin : public Animal {
    double waddleSpeed_;
    int swimmingDepth_;
    std::string colony_;
public:
    Penguin(int id, std::string name, int age, double weight)
        : Animal(id, std::move(name), "пингвин", age, weight, 70.0, "неизвестен"),
          waddleSpeed_(5.0), swimmingDepth_(50), colony_("Антарктическая") {}
    bool canSwimAtDepth(int depth) const { return depth >= 0 && depth <= swimmingDepth_; }
    double swimmingSpeed() const { return waddleSpeed_ * 4.0; }
};

}
