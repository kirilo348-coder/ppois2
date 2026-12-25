#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Octopus/Octopus.hpp"

namespace oceanarium {

class Jellyfish : public Invertebrate {
    bool stinging_;
    double bellDiameter_;
    std::string glowColor_;
public:
    Jellyfish(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "медуза", age, weight, 20.0),
          stinging_(true), bellDiameter_(30.0), glowColor_("синий") {}
    bool canSting() const { return stinging_; }
    bool isVisibleInDarkness() const { return !glowColor_.empty(); }
};

}
