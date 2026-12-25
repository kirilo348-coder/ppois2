#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../WaterTest/WaterTest.hpp"

namespace oceanarium {

class Supply : public Identifiable {
    std::string unit_;
    double quantity_;
    double minimum_;
    double price_;
public:
    Supply(int id, std::string name, std::string unit, double quantity, double price)
        : Identifiable(id, std::move(name)), unit_(std::move(unit)), quantity_(quantity),
          minimum_(10.0), price_(price) {}
    std::string unit() const { return unit_; }
    double quantity() const { return quantity_; }
    double minimum() const { return minimum_; }
    double price() const { return price_; }
    bool low() const { return quantity_ < minimum_; }
    void consume(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Расход должен быть положительным");
        if (amount > quantity_) throw SupplyNotFoundException("Недостаточно запасов");
        quantity_ -= amount;
    }
    void refill(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Поставка должна быть положительной");
        quantity_ += amount;
    }
    bool canCover(double amount) const { return amount >= 0.0 && quantity_ >= amount; }
    double restockCost(double amount) const {
        if (amount < 0.0) throw std::invalid_argument("Объём поставки не может быть отрицательным");
        return amount * price_;
    }
    bool enoughForMaintenance(const Tank& tank, double amountPerVolume) const {
        if (amountPerVolume <= 0.0) {
            throw std::invalid_argument("Норма расхода должна быть положительной");
        }
        return unit_ == "л" && quantity_ >= tank.volume() * amountPerVolume;
    }
};

inline void MaintenanceWorker::replaceFilter(Tank& tank, Supply& filter) {
    if (tank.animalCount() == 0) {
        throw std::invalid_argument("Нельзя менять фильтр пустого аквариума");
    }
    filter.consume(1.0);
    recordRepair();
}

}
