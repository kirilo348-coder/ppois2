#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../DolphinShow/DolphinShow.hpp"

namespace oceanarium {

class FeedingShow : public Show {
    std::string targetSpecies_;
    double portionKg_;
public:
    FeedingShow(int id, std::string time)
        : Show(id, "Показательное кормление", "Рацион морских животных", std::move(time), 20, 150),
          targetSpecies_("акулы"), portionKg_(15.0) {}
    bool targets(std::string species) const { return targetSpecies_ == species; }
    bool targetsAnimal(const Animal& animal) const {
        return animal.species() == targetSpecies_ ||
               (targetSpecies_ == "акулы" && animal.species() == "акула");
    }
    double portionForGroup(size_t animalCount) const {
        return portionKg_ * static_cast<double>(animalCount);
    }
};

}
