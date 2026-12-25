#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Location/Location.hpp"

namespace oceanarium {

class WaterParameters {
    double temperature_;
    double salinity_;
    double ph_;
    double oxygen_;
    double nitrate_;
public:
    WaterParameters(double temperature, double salinity, double ph, double oxygen, double nitrate)
        : temperature_(temperature), salinity_(salinity), ph_(ph), oxygen_(oxygen), nitrate_(nitrate) {}
    double temperature() const { return temperature_; }
    double salinity() const { return salinity_; }
    double ph() const { return ph_; }
    double oxygen() const { return oxygen_; }
    double nitrate() const { return nitrate_; }
    void setTemperature(double value) { temperature_ = value; }
    void setSalinity(double value) { salinity_ = value; }
    void setPh(double value) { ph_ = value; }
    bool isHealthy() const { return temperature_ >= 18.0 && temperature_ <= 30.0
        && salinity_ >= 20.0 && salinity_ <= 40.0 && ph_ >= 7.5 && ph_ <= 8.5
        && oxygen_ >= 5.0 && nitrate_ <= 20.0; }
    bool needsWaterChange() const {
        return nitrate_ > 20.0 || salinity_ < 20.0 || salinity_ > 40.0;
    }
    bool needsAeration() const { return oxygen_ < 5.0; }
    void correctPh(double value) {
        if (value < 7.0 || value > 9.0) {
            throw WaterParametersException("Невозможно скорректировать pH до указанного значения");
        }
        ph_ = value;
    }
};

}
