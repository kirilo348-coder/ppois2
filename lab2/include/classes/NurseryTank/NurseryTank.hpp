#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../QuarantineTank/QuarantineTank.hpp"

namespace oceanarium {

class NurseryTank : public Tank {
    double temperature_;
    double feedingFrequency_;
    int juvenileCapacity_;
public:
    NurseryTank(int id, std::string name, double volume, Location location,
                WaterParameters water)
        : Tank(id, std::move(name), volume, 6.0, 4.0, 2.0, 20, std::move(location),
               std::move(water)),
          temperature_(26.0), feedingFrequency_(6.0), juvenileCapacity_(20) {}
    bool canHouseJuvenile(int age) const { return age >= 0 && age < 2; }
    bool isAtJuvenileCapacity(size_t juvenileCount) const {
        return juvenileCount >= static_cast<size_t>(juvenileCapacity_);
    }
    int dailyFeedings() const { return static_cast<int>(feedingFrequency_); }
};

}
