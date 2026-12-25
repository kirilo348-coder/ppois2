#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../FishFood/FishFood.hpp"

namespace oceanarium {

class CleaningSupply : public Supply {
    std::string safetyLevel_;
    bool toxic_;
    double dilution_;
public:
    CleaningSupply(int id, std::string name)
        : Supply(id, std::move(name), "л", 50.0, 8.0),
          safetyLevel_("средний"), toxic_(true), dilution_(0.05) {}
};

}
