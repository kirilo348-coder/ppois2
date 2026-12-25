#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../ReefTank/ReefTank.hpp"

namespace oceanarium {

class OpenOceanTank : public Tank {
    double currentSpeed_;
    bool deepZone_;
    int viewingPanels_;
public:
    OpenOceanTank(int id, std::string name, double volume, Location location,
                  WaterParameters water)
        : Tank(id, std::move(name), volume, 50.0, 20.0, 12.0, 10, std::move(location),
               std::move(water)),
          currentSpeed_(2.5), deepZone_(true), viewingPanels_(8) {}
    bool supportsDeepWaterSpecies() const { return deepZone_; }
    bool hasFastCurrent() const { return currentSpeed_ >= 2.0; }
    int viewingPanelCount() const { return viewingPanels_; }
};

}
