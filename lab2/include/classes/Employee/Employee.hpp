#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../OpenOceanTank/OpenOceanTank.hpp"

namespace oceanarium {

class Employee : public Identifiable {
    std::string role_;
    double salary_;
    int experience_;
    std::string phone_;
    bool onDuty_;
public:
    Employee(int id, std::string name, std::string role, double salary, int experience)
        : Identifiable(id, std::move(name)), role_(std::move(role)), salary_(salary),
          experience_(experience), phone_(""), onDuty_(false) {}
    std::string role() const { return role_; }
    double salary() const { return salary_; }
    int experience() const { return experience_; }
    std::string phone() const { return phone_; }
    bool onDuty() const { return onDuty_; }
    void setPhone(std::string value) { phone_ = std::move(value); }
    void startShift() { onDuty_ = true; }
    void endShift() { onDuty_ = false; }
    bool availableForShift() const { return !onDuty_; }
    double annualSalary() const { return salary_ * 12.0; }
    bool hasExperience(int years) const { return years >= 0 && experience_ >= years; }
    void grantBonus(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Размер премии должен быть положительным");
        salary_ += amount;
    }
};

}
