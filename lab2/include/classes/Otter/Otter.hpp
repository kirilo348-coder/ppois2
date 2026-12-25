#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Seal/Seal.hpp"

namespace oceanarium {

class Otter : public Mammal {
    double floatingTime_;
    bool toolUser_;
    std::string furDensity_;
public:
    Otter(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "выдра", age, weight, 120.0, "неизвестен"),
          floatingTime_(300.0), toolUser_(true), furDensity_("густой") {}
    bool canUseTools() const { return toolUser_; }
    double maximumFloatMinutes() const { return floatingTime_ / 60.0; }
};

}
