#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../FeedingSchedule/FeedingSchedule.hpp"

namespace oceanarium {

class MedicalRecord : public Identifiable {
    int animalId_;
    std::string diagnosis_;
    std::string treatment_;
    std::string date_;
    bool closed_;
public:
    MedicalRecord(int id, int animalId, std::string diagnosis)
        : Identifiable(id, "медкарта-" + std::to_string(id)), animalId_(animalId),
          diagnosis_(std::move(diagnosis)), treatment_(""), date_(""), closed_(false) {}
    int animalId() const { return animalId_; }
    std::string diagnosis() const { return diagnosis_; }
    std::string treatment() const { return treatment_; }
    std::string date() const { return date_; }
    bool closed() const { return closed_; }
    void prescribe(std::string value) { treatment_ = std::move(value); }
    void setDate(std::string value) { date_ = std::move(value); }
    void close() { closed_ = true; }
    bool hasTreatmentPlan() const { return !treatment_.empty(); }
    bool belongsTo(const Animal& animal) const { return animal.id() == animalId_; }
    bool needsFollowUp() const { return !closed_ && !diagnosis_.empty(); }
    void reopen() {
        if (!closed_) throw MedicalRecordException("Медицинская карта уже открыта");
        closed_ = false;
    }
};

}
