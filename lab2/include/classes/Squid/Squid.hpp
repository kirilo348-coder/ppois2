#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Lobster/Lobster.hpp"

namespace oceanarium {

class Squid : public Invertebrate {
    int tentacles_;
    int arms_;
    double jetSpeed_;
public:
    Squid(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "кальмар", age, weight, 100.0),
          tentacles_(2), arms_(8), jetSpeed_(25.0) {}
    double escapeDistance(double seconds) const {
        if (seconds < 0.0) throw InvalidAnimalDataException("Время движения не может быть отрицательным");
        return jetSpeed_ * seconds;
    }
    bool canUseJetPropulsion() const { return jetSpeed_ > 0.0; }
};

}
