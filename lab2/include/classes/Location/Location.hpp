#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Identifiable/Identifiable.hpp"

namespace oceanarium {

class Location {
    std::string zone_;
    int floor_;
    int room_;
public:
    Location(std::string zone, int floor, int room)
        : zone_(std::move(zone)), floor_(floor), room_(room) {}
    std::string zone() const { return zone_; }
    int floor() const { return floor_; }
    int room() const { return room_; }
    std::string text() const { return zone_ + " " + std::to_string(floor_) + "-" + std::to_string(room_); }
};

}
