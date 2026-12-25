#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Crocodile/Crocodile.hpp"

namespace oceanarium {

class Invertebrate : public Animal {
    bool hasSkeleton_;
    std::string symmetry_;
    int tentacleCount_;
public:
    Invertebrate(int id, std::string name, std::string species, int age, double weight,
                 double length)
        : Animal(id, std::move(name), std::move(species), age, weight, length, "неизвестен"),
          hasSkeleton_(false), symmetry_("радиальная"), tentacleCount_(0) {}
    bool needsSoftSubstrate() const { return !hasSkeleton_; }
    bool isRadiallySymmetric() const { return symmetry_ == "радиальная"; }
};

}
