#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Turtle/Turtle.hpp"

namespace oceanarium {

class SeaSnake : public Reptile {
    bool venomous_;
    double venomPotency_;
    bool marine_;
public:
    SeaSnake(int id, std::string name, int age, double weight)
        : Reptile(id, std::move(name), "морская змея", age, weight, 150.0),
          venomous_(true), venomPotency_(0.8), marine_(true) {}
    bool isVenomous() const { return venomous_ && venomPotency_ > 0.0; }
    bool canLiveInMarineHabitat() const { return marine_; }
};

}
