#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Clownfish/Clownfish.hpp"

namespace oceanarium {

class Seahorse : public Fish {
    bool malePregnancy_;
    std::string camouflageColor_;
    double tailGripStrength_;
public:
    Seahorse(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "морской конёк", age, weight, 15.0, "неизвестен", "артемия", 3.0),
          malePregnancy_(true), camouflageColor_("жёлтый"), tailGripStrength_(0.8) {}
    bool canGripPlants() const { return tailGripStrength_ > 0.0; }
    std::string camouflageColor() const { return camouflageColor_; }
    void changeCamouflage(std::string color) {
        if (color.empty()) throw InvalidAnimalDataException("Цвет маскировки не может быть пустым");
        camouflageColor_ = std::move(color);
    }
};

}
