#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Supply/Supply.hpp"

namespace oceanarium {

class FishFood : public Supply {
    std::string fishSpecies_;
    double protein_;
    bool frozen_;
public:
    FishFood(int id, std::string name)
        : Supply(id, std::move(name), "кг", 100.0, 12.0),
          fishSpecies_("морская рыба"), protein_(45.0), frozen_(true) {}
};

}
