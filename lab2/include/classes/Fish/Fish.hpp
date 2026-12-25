#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Animal/Animal.hpp"

namespace oceanarium {

class Fish : public Animal {
    std::string diet_;
    double swimSpeed_;
    bool reefDweller_;
    std::string scaleColor_;
public:
    Fish(int id, std::string name, std::string species, int age, double weight,
         double length, std::string sex, std::string diet, double speed)
        : Animal(id, std::move(name), std::move(species), age, weight, length, std::move(sex)),
          diet_(std::move(diet)), swimSpeed_(speed), reefDweller_(false),
          scaleColor_("серебристый") {}
    std::string diet() const { return diet_; }
    double swimSpeed() const { return swimSpeed_; }
    void setReefDweller(bool value) { reefDweller_ = value; }
    bool reefDweller() const { return reefDweller_; }
    void setScaleColor(std::string value) { scaleColor_ = std::move(value); }
    bool isFastSwimmer() const { return swimSpeed_ >= 30.0; }
    bool canLiveInReef() const { return reefDweller_; }
    void changeDiet(std::string diet) {
        if (diet.empty()) throw InvalidAnimalDataException("Рацион рыбы не может быть пустым");
        diet_ = std::move(diet);
    }
};

}
