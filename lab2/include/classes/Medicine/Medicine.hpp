#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../CleaningSupply/CleaningSupply.hpp"

namespace oceanarium {

class Medicine : public Supply {
    std::string targetDisease_;
    int doseMg_;
    bool prescription_;
public:
    Medicine(int id, std::string name)
        : Supply(id, std::move(name), "доза", 30.0, 20.0),
          targetDisease_("общее назначение"), doseMg_(50), prescription_(true) {}
};

}
