#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../SecurityGuard/SecurityGuard.hpp"

namespace oceanarium {

class MaintenanceWorker : public Employee {
    std::string tools_;
    bool divingCertified_;
    int repairs_;
public:
    MaintenanceWorker(int id, std::string name)
        : Employee(id, std::move(name), "техник", 1200.0, 3),
          tools_("основные"), divingCertified_(false), repairs_(0) {}
    void replaceFilter(Tank& tank, Supply& filter);
    void recordRepair() { ++repairs_; }
    bool canRepairUnderwater() const { return divingCertified_; }
    int repairCount() const { return repairs_; }
};

}
