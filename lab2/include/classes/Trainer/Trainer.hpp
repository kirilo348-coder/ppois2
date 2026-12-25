#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Biologist/Biologist.hpp"

namespace oceanarium {

class Trainer : public Employee {
    std::string speciesExpertise_;
    int showCount_;
    bool safetyCertified_;
public:
    Trainer(int id, std::string name, int experience)
        : Employee(id, std::move(name), "тренер", 1600.0, experience),
          speciesExpertise_("млекопитающие"), showCount_(0), safetyCertified_(true) {}
    void trainDolphin(Dolphin& dolphin) {
        if (!canTrain("млекопитающие")) {
            throw std::invalid_argument("Тренер не имеет допуска к морским млекопитающим");
        }
        dolphin.train();
    }
    void recordShow() { ++showCount_; }
    bool canTrain(std::string speciesGroup) const {
        return safetyCertified_ && speciesExpertise_ == speciesGroup;
    }
    int completedShowCount() const { return showCount_; }
};

}
