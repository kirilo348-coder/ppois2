#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Seahorse/Seahorse.hpp"

namespace oceanarium {

class Pufferfish : public Fish {
    bool inflated_;
    bool poisonous_;
    double inflationVolume_;
public:
    Pufferfish(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "рыба-фугу", age, weight, 25.0, "неизвестен", "моллюски", 8.0),
          inflated_(false), poisonous_(true), inflationVolume_(1.0) {}
    void inflate() { inflated_ = true; }
    void deflate() { inflated_ = false; }
    double defensiveVolume() const { return inflated_ ? inflationVolume_ : 0.0; }
};

}
