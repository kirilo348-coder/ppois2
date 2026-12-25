#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../MedicalRecord/MedicalRecord.hpp"

namespace oceanarium {

class WaterTest : public Identifiable {
    int tankId_;
    double temperature_;
    double ph_;
    double oxygen_;
    bool passed_;
public:
    WaterTest(int id, int tankId, double temperature, double ph, double oxygen)
        : Identifiable(id, "анализ-" + std::to_string(id)), tankId_(tankId),
          temperature_(temperature), ph_(ph), oxygen_(oxygen), passed_(ph >= 7.5 && ph <= 8.5) {}
    int tankId() const { return tankId_; }
    bool passed() const { return passed_; }
    double temperature() const { return temperature_; }
    double ph() const { return ph_; }
    double oxygen() const { return oxygen_; }
    bool temperatureSafe() const { return temperature_ >= 18.0 && temperature_ <= 30.0; }
    bool oxygenSafe() const { return oxygen_ >= 5.0; }
    bool requiresRetest() const { return !passed_ || !temperatureSafe() || !oxygenSafe(); }
    bool tests(const Tank& tank) const { return tank.id() == tankId_; }
};

}
