#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Veterinarian/Veterinarian.hpp"

namespace oceanarium {

class Biologist : public Employee {
    std::string researchArea_;
    int publications_;
    bool fieldWork_;
public:
    Biologist(int id, std::string name, int experience)
        : Employee(id, std::move(name), "биолог", 1800.0, experience),
          researchArea_("морская биология"), publications_(0), fieldWork_(true) {}
    bool assessHabitat(const Animal& animal, const WaterParameters& water) const {
        return animal.health() == "здоров" && water.isHealthy();
    }
    void publishResearch() { ++publications_; }
    bool canConductFieldWork() const { return fieldWork_; }
    int publicationCount() const { return publications_; }
};

}
