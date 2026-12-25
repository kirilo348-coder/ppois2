#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Tuna/Tuna.hpp"

namespace oceanarium {

class CoralFish : public Fish {
    std::string coralSpecies_;
    bool territorial_;
    double reefDepth_;
public:
    CoralFish(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "коралловая рыба", age, weight, 12.0, "неизвестен", "водоросли", 25.0),
          coralSpecies_("акропора"), territorial_(true), reefDepth_(12.0) {}
    bool canLiveAtDepth(double depth) const { return depth >= 0.0 && depth <= reefDepth_; }
    bool defendsTerritory() const { return territorial_ && !coralSpecies_.empty(); }
};

}
