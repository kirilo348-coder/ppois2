#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../NurseryTank/NurseryTank.hpp"

namespace oceanarium {

class ReefTank : public Tank {
    double coralDensity_;
    bool ledLighting_;
    int rockCount_;
public:
    ReefTank(int id, std::string name, double volume, Location location,
             WaterParameters water)
        : Tank(id, std::move(name), volume, 12.0, 8.0, 4.0, 40, std::move(location),
               std::move(water)),
          coralDensity_(0.7), ledLighting_(true), rockCount_(25) {}
    bool supportsCoralGrowth() const { return coralDensity_ > 0.0 && ledLighting_; }
    bool needsLightingMaintenance() const { return !ledLighting_; }
    double coralCoveragePercent() const { return coralDensity_ * 100.0; }
};

}
