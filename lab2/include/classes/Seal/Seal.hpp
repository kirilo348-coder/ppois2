#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Whale/Whale.hpp"

namespace oceanarium {

class Seal : public Mammal {
    double whiskerSensitivity_;
    bool onIce_;
    std::string furColor_;
public:
    Seal(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "тюлень", age, weight, 180.0, "неизвестен"),
          whiskerSensitivity_(0.95), onIce_(false), furColor_("серый") {}
    void haulOut() { onIce_ = true; }
    void returnToWater() { onIce_ = false; }
    bool onIce() const { return onIce_; }
    bool canDetectPrey() const { return whiskerSensitivity_ >= 0.5; }
};

}
