#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Aquarist/Aquarist.hpp"

namespace oceanarium {

class Veterinarian : public Employee {
    std::string licenceNumber_;
    bool surgeryCertified_;
    int treatedAnimals_;
public:
    Veterinarian(int id, std::string name, int experience)
        : Employee(id, std::move(name), "ветеринар", 2200.0, experience),
          licenceNumber_("ВЕТ-000"), surgeryCertified_(true), treatedAnimals_(0) {}
    void treat(Animal& animal) {
        animal.beginTreatment();
        recordTreatment();
    }
    void recordTreatment() { ++treatedAnimals_; }
    bool canPerformSurgery() const { return surgeryCertified_; }
    int treatmentCount() const { return treatedAnimals_; }
};

}
