#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Medicine/Medicine.hpp"

namespace oceanarium {

class Show : public Identifiable {
    std::string theme_;
    std::string time_;
    int durationMinutes_;
    int capacity_;
    bool running_;
public:
    Show(int id, std::string name, std::string theme, std::string time, int duration, int capacity)
        : Identifiable(id, std::move(name)), theme_(std::move(theme)), time_(std::move(time)),
          durationMinutes_(duration), capacity_(capacity), running_(false) {
        if (time_.empty() || durationMinutes_ <= 0 || capacity_ <= 0) {
            throw std::invalid_argument("Шоу должно иметь время, длительность и вместимость");
        }
    }
    std::string theme() const { return theme_; }
    std::string time() const { return time_; }
    int durationMinutes() const { return durationMinutes_; }
    int capacity() const { return capacity_; }
    bool running() const { return running_; }
    void start() { running_ = true; }
    void stop() { running_ = false; }
    int availableSeats(size_t visitors) const {
        return visitors >= static_cast<size_t>(capacity_)
            ? 0
            : capacity_ - static_cast<int>(visitors);
    }
    bool canAccommodate(size_t visitors) const {
        return visitors <= static_cast<size_t>(capacity_);
    }
    double durationHours() const { return static_cast<double>(durationMinutes_) / 60.0; }
};

}
