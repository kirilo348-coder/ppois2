#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Dolphin/Dolphin.hpp"

namespace oceanarium {

class Whale : public Mammal {
    double songLength_;
    bool baleen_;
    double baleenWidth_;
public:
    Whale(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "кит", age, weight, 1200.0, "неизвестен"),
          songLength_(30.0), baleen_(true), baleenWidth_(2.0) {}
    bool canFilterWater() const { return baleen_; }
    double filterCapacity() const { return baleen_ ? baleenWidth_ * length() : 0.0; }
};

}
