#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"

namespace oceanarium {

class Identifiable {
protected:
    int id_;
    std::string name_;
    std::string description_;
    bool active_ = true;
public:
    Identifiable(int id, std::string name) : id_(id), name_(std::move(name)) {}
    virtual ~Identifiable() = default;
    int id() const { return id_; }
    std::string name() const { return name_; }
    std::string description() const { return description_; }
    bool active() const { return active_; }
    void setDescription(std::string value) { description_ = std::move(value); }
    void activate() { active_ = true; }
    void deactivate() { active_ = false; }
};

}
