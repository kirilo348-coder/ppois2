#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Mammal/Mammal.hpp"

namespace oceanarium {

class Dolphin : public Mammal {
    int clickFrequency_;
    bool trained_;
    std::string podName_;
public:
    Dolphin(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "дельфин", age, weight, 250.0, "неизвестен"),
          clickFrequency_(150000), trained_(false), podName_("Атлантическая группа") {}
    void train() { trained_ = true; }
    bool readyForShow() const { return trained_ && clickFrequency_ > 0; }
};

}
