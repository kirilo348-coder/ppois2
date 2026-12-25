#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Reptile/Reptile.hpp"

namespace oceanarium {

class Turtle : public Reptile {
    double shellLength_;
    bool endangered_;
    int eggCount_;
public:
    Turtle(int id, std::string name, int age, double weight)
        : Reptile(id, std::move(name), "черепаха", age, weight, 60.0),
          shellLength_(55.0), endangered_(true), eggCount_(100) {}
    void layEggs(int count) {
        if (count <= 0) throw InvalidAnimalDataException("Количество яиц должно быть положительным");
        eggCount_ += count;
    }
    int eggCount() const { return eggCount_; }
    bool needsProtection() const { return endangered_; }
};

}
