#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Jellyfish/Jellyfish.hpp"

namespace oceanarium {

class Lobster : public Invertebrate {
    int legCount_;
    double clawStrength_;
    bool moulting_;
public:
    Lobster(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "омар", age, weight, 35.0),
          legCount_(10), clawStrength_(700.0), moulting_(false) {}
    void beginMoulting() { moulting_ = true; }
    void finishMoulting() { moulting_ = false; }
    bool isMoulting() const { return moulting_; }
};

}
