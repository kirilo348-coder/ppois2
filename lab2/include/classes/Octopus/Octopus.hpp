#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Invertebrate/Invertebrate.hpp"

namespace oceanarium {

class Octopus : public Invertebrate {
    int armCount_;
    bool ink_;
    double intelligenceScore_;
public:
    Octopus(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "осьминог", age, weight, 60.0),
          armCount_(8), ink_(true), intelligenceScore_(0.95) {}
    bool releaseInk() {
        if (!ink_) return false;
        ink_ = false;
        return true;
    }
    void replenishInk() { ink_ = true; }
    bool canSolvePuzzle(double difficulty) const {
        return difficulty >= 0.0 && difficulty <= intelligenceScore_;
    }
};

}
