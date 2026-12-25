#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Ray/Ray.hpp"

namespace oceanarium {

class Clownfish : public Fish {
    std::string anemoneSpecies_;
    bool social_;
    int groupSize_;
public:
    Clownfish(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "рыба-клоун", age, weight, 10.0, "неизвестен", "планктон", 20.0),
          anemoneSpecies_("неизвестен"), social_(true), groupSize_(1) {}
    bool needsAnemonePartner() const { return social_ && anemoneSpecies_ == "неизвестен"; }
    std::string anemoneSpecies() const { return anemoneSpecies_; }
    void setAnemoneSpecies(std::string species) {
        if (species.empty()) throw InvalidAnimalDataException("Вид актинии не может быть пустым");
        anemoneSpecies_ = std::move(species);
    }
};

}
