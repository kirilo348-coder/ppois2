#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Pufferfish/Pufferfish.hpp"

namespace oceanarium {

class Tuna : public Fish {
    double migrationDistance_;
    bool warmBlooded_;
    double acceleration_;
public:
    Tuna(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "тунец", age, weight, 200.0, "неизвестен", "рыба", 70.0),
          migrationDistance_(0.0), warmBlooded_(true), acceleration_(50.0) {}
    void recordMigration(double distanceKm) {
        if (distanceKm <= 0.0) throw InvalidAnimalDataException("Дистанция миграции должна быть положительной");
        migrationDistance_ += distanceKm;
    }
    double migrationDistance() const { return migrationDistance_; }
    double sprintSpeed() const { return swimSpeed() + acceleration_; }
};

}
