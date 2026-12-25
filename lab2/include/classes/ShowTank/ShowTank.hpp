#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Tank/Tank.hpp"

namespace oceanarium {

class ShowTank : public Tank {
    bool hasAudience_;
    int seatCapacity_;
    double showDuration_;
public:
    ShowTank(int id, std::string name, double volume, int capacity, Location location,
             WaterParameters water)
        : Tank(id, std::move(name), volume, 20.0, 10.0, 5.0, capacity, std::move(location),
               std::move(water)),
          hasAudience_(true), seatCapacity_(200), showDuration_(30.0) {}
    bool canHostVisitors(size_t visitors) const {
        return hasAudience_ && visitors <= static_cast<size_t>(seatCapacity_);
    }
    double showDurationHours() const { return showDuration_ / 60.0; }
};

}
