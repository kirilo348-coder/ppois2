#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Show/Show.hpp"

namespace oceanarium {

class DolphinShow : public Show {
    double trickCount_;
    bool educational_;
    size_t performancesCount_;
    size_t lastAudience_;
public:
    DolphinShow(int id, std::string time)
        : Show(id, "Представление дельфинов", "Морские млекопитающие", std::move(time), 30, 200),
          trickCount_(8.0), educational_(true), performancesCount_(0), lastAudience_(0) {}
    void addTrick() { trickCount_ += 1.0; }
    bool canPerformWith(const Dolphin& dolphin) const {
        return !running() && dolphin.readyForShow();
    }
    void perform(Dolphin& dolphin, size_t visitors) {
        if (visitors == 0 || !canAccommodate(visitors)) {
            throw OceanariumException("Для шоу нужно от 1 до " + std::to_string(capacity())
                                      + " зрителей");
        }
        if (!canPerformWith(dolphin)) {
            throw OceanariumException("Дельфин не готов к шоу или представление уже идет");
        }
        start();
        lastAudience_ = visitors;
        ++performancesCount_;
        stop();
    }
    bool isEducational() const { return educational_; }
    double trickCount() const { return trickCount_; }
    size_t performancesCount() const { return performancesCount_; }
    size_t lastAudience() const { return lastAudience_; }
};

}
