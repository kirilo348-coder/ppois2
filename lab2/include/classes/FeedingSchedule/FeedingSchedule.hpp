#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Guide/Guide.hpp"

namespace oceanarium {

class FeedingSchedule : public Identifiable {
    int tankId_;
    std::string time_;
    std::string food_;
    double portionKg_;
    bool completed_;
public:
    FeedingSchedule(int id, int tankId, std::string time, std::string food, double portionKg)
        : Identifiable(id, "кормление-" + std::to_string(id)), tankId_(tankId),
          time_(std::move(time)), food_(std::move(food)), portionKg_(portionKg),
          completed_(false) {
        if (portionKg <= 0.0) throw FeedingScheduleException("Некорректный объём корма");
    }
    int tankId() const { return tankId_; }
    std::string time() const { return time_; }
    std::string food() const { return food_; }
    double portionKg() const { return portionKg_; }
    bool completed() const { return completed_; }
    void complete() { completed_ = true; }
    double portionPerAnimal(size_t animalCount) const {
        return animalCount == 0 ? 0.0 : portionKg_ / static_cast<double>(animalCount);
    }
    bool appliesTo(const Tank& tank) const { return tank.id() == tankId_; }
    void reschedule(std::string time) {
        if (completed_) throw FeedingScheduleException("Нельзя менять завершённое кормление");
        if (time.empty()) throw FeedingScheduleException("Время кормления не может быть пустым");
        time_ = std::move(time);
    }
};

}
