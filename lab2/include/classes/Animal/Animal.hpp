#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../WaterParameters/WaterParameters.hpp"

namespace oceanarium {

class Animal : public Identifiable {
    std::string species_;
    int age_;
    double weight_;
    double length_;
    std::string health_;
    std::string sex_;
protected:
    int tankId_;
public:
    Animal(int id, std::string name, std::string species, int age, double weight,
           double length, std::string sex)
        : Identifiable(id, std::move(name)), species_(std::move(species)), age_(age),
          weight_(weight), length_(length), health_("здоров"), sex_(std::move(sex)), tankId_(-1) {
        if (age < 0 || weight <= 0.0 || length <= 0.0) {
            throw InvalidAnimalDataException("Некорректные данные о размерах животного");
        }
    }
    std::string species() const { return species_; }
    int age() const { return age_; }
    double weight() const { return weight_; }
    double length() const { return length_; }
    std::string health() const { return health_; }
    std::string sex() const { return sex_; }
    int tankId() const { return tankId_; }
    void assignTank(int tankId) { tankId_ = tankId; }
    void markHealthy() { health_ = "здоров"; }
    void markSick() { health_ = "болен"; }
    void markInTreatment() { health_ = "на лечении"; }
    void celebrateBirthday() { ++age_; }
    void gainWeight(double amount) { weight_ += amount; }
    void grow(double amount) { length_ += amount; }
    bool isAdult() const { return age_ >= 2; }
    bool requiresTreatment() const { return health_ == "болен" || health_ == "на лечении"; }
    void beginTreatment() {
        if (health_ != "болен") {
            throw MedicalRecordException("Лечение можно начать только для больного животного");
        }
        health_ = "на лечении";
    }
    void completeTreatment() {
        if (health_ != "на лечении") {
            throw MedicalRecordException("У животного нет активного лечения");
        }
        health_ = "здоров";
    }
    void loseWeight(double amount) {
        if (amount <= 0.0 || weight_ - amount <= 0.0) {
            throw InvalidAnimalDataException("Потеря веса должна оставлять животное с положительным весом");
        }
        weight_ -= amount;
    }
    double bodyConditionIndex() const { return weight_ / (length_ * length_); }
};

}
