#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Penguin/Penguin.hpp"

namespace oceanarium {

class Reptile : public Animal {
    bool coldBlooded_;
    std::string scalePattern_;
    double baskingTemperature_;
public:
    Reptile(int id, std::string name, std::string species, int age, double weight,
            double length)
        : Animal(id, std::move(name), std::move(species), age, weight, length, "неизвестен"),
          coldBlooded_(true), scalePattern_("однотонный"), baskingTemperature_(28.0) {}
    bool needsBasking(double currentTemperature) const {
        return coldBlooded_ && currentTemperature < baskingTemperature_;
    }
    bool canBaskAt(double temperature) const {
        return temperature >= baskingTemperature_ - 2.0 && temperature <= baskingTemperature_ + 2.0;
    }
};

}
