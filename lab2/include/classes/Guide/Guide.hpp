#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../MaintenanceWorker/MaintenanceWorker.hpp"

namespace oceanarium {

class Guide : public Employee {
    std::string language_;
    int toursGiven_;
    double rating_;
public:
    Guide(int id, std::string name)
        : Employee(id, std::move(name), "экскурсовод", 1050.0, 2),
          language_("ru"), toursGiven_(0), rating_(0.0) {}
    bool canLeadTourIn(std::string language) const { return language_ == language; }
    std::string tourBriefing(const Tank& tank) const {
        return "Аквариум «" + tank.name() + "»: " + std::to_string(tank.animalCount()) + " животных";
    }
    void completeTour(double rating) {
        if (rating < 1.0 || rating > 5.0) {
            throw std::invalid_argument("Оценка экскурсии должна быть от 1 до 5");
        }
        rating_ = (rating_ * static_cast<double>(toursGiven_) + rating)
            / static_cast<double>(toursGiven_ + 1);
        ++toursGiven_;
    }
    double averageTourRating() const { return toursGiven_ == 0 ? 0.0 : rating_; }
};

}
