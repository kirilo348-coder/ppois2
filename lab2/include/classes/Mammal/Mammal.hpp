#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../CoralFish/CoralFish.hpp"

namespace oceanarium {

class Mammal : public Animal {
    double diveDepth_;
    int diveTime_;
    bool echolocation_;
protected:
    std::string callPattern_;
public:
    Mammal(int id, std::string name, std::string species, int age, double weight,
           double length, std::string sex)
        : Animal(id, std::move(name), std::move(species), age, weight, length, std::move(sex)),
          diveDepth_(100.0), diveTime_(20), echolocation_(false), callPattern_("неизвестно") {}
    double diveDepth() const { return diveDepth_; }
    int diveTime() const { return diveTime_; }
    bool echolocation() const { return echolocation_; }
    std::string callPattern() const { return callPattern_; }
    bool canDiveTo(double depth) const { return depth >= 0.0 && depth <= diveDepth_; }
    bool canStayUnderwater(int minutes) const { return minutes >= 0 && minutes <= diveTime_; }
};

}
