#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../FeedingShow/FeedingShow.hpp"

namespace oceanarium {

class AquariumSystem : public Identifiable {
    double budget_;
    std::vector<Tank*> tanks_;
    std::vector<Animal*> animals_;
    std::vector<Employee*> employees_;
    std::vector<FeedingSchedule> schedules_;
    std::vector<MedicalRecord> medicalRecords_;
    std::vector<Show*> shows_;
public:
    AquariumSystem(int id, std::string name, double budget)
        : Identifiable(id, std::move(name)), budget_(budget) {}
    double budget() const { return budget_; }
    size_t tankCount() const { return tanks_.size(); }
    size_t animalCount() const { return animals_.size(); }
    size_t employeeCount() const { return employees_.size(); }
    size_t scheduleCount() const { return schedules_.size(); }
    const std::vector<Animal*>& animals() const { return animals_; }
    const std::vector<Employee*>& employees() const { return employees_; }
    const std::vector<FeedingSchedule>& schedules() const { return schedules_; }
    std::vector<MedicalRecord>& medicalRecords() { return medicalRecords_; }
    void addTank(Tank* tank) { tanks_.push_back(tank); }
    void addAnimal(Animal* animal) { animals_.push_back(animal); }
    void addEmployee(Employee* employee) { employees_.push_back(employee); }
    void addShow(Show* show) { shows_.push_back(show); }
    void addSchedule(const FeedingSchedule& schedule) {
        findTank(schedule.tankId());
        for (const FeedingSchedule& existing : schedules_) {
            if (existing.id() == schedule.id()) {
                throw FeedingScheduleException("Кормление с таким номером уже существует");
            }
            if (existing.tankId() == schedule.tankId() && existing.time() == schedule.time()) {
                throw ScheduleConflictException("На это время уже назначено кормление");
            }
        }
        schedules_.push_back(schedule);
    }
    void addMedicalRecord(const MedicalRecord& record) { medicalRecords_.push_back(record); }
    bool canSpend(double amount) const { return amount >= 0.0 && amount <= budget_; }
    size_t totalTankCapacity() const {
        size_t total = 0;
        for (const Tank* tank : tanks_) total += static_cast<size_t>(tank->capacity());
        return total;
    }
    size_t availableTankCapacity() const {
        size_t available = 0;
        for (const Tank* tank : tanks_) available += tank->freeCapacity();
        return available;
    }
    size_t sickAnimalCount() const {
        size_t count = 0;
        for (const Animal* animal : animals_) {
            if (animal->requiresTreatment()) ++count;
        }
        return count;
    }
    std::vector<Animal*> animalsBySpecies(const std::string& species) const {
        std::vector<Animal*> matching;
        for (Animal* animal : animals_) {
            if (animal->species() == species) matching.push_back(animal);
        }
        return matching;
    }
    std::vector<Employee*> employeesByRole(const std::string& role) const {
        std::vector<Employee*> matching;
        for (Employee* employee : employees_) {
            if (employee->role() == role) matching.push_back(employee);
        }
        return matching;
    }
    size_t scheduleCountForTank(int tankId) const {
        size_t count = 0;
        for (const FeedingSchedule& schedule : schedules_) {
            if (schedule.tankId() == tankId) ++count;
        }
        return count;
    }
    double monthlyPayroll() const {
        double total = 0.0;
        for (const Employee* employee : employees_) total += employee->salary();
        return total;
    }
    std::vector<Animal*> animalsInTank(int tankId) const {
        findTank(tankId);
        std::vector<Animal*> matching;
        for (Animal* animal : animals_) {
            if (animal->tankId() == tankId) matching.push_back(animal);
        }
        return matching;
    }
    Show* findShow(int id) const {
        for (Show* show : shows_) {
            if (show->id() == id) return show;
        }
        throw OceanariumException("Представление не найдено: " + std::to_string(id));
    }
    void startShow(int id) {
        Show* show = findShow(id);
        if (show->running()) throw OceanariumException("Представление уже запущено");
        show->start();
    }
    void stopShow(int id) {
        Show* show = findShow(id);
        if (!show->running()) throw OceanariumException("Представление не запущено");
        show->stop();
    }
    Tank* findTank(int id) const {
        for (Tank* tank : tanks_) if (tank->id() == id) return tank;
        throw TankNotFoundException("Аквариум не найден: " + std::to_string(id));
    }
    Animal* findAnimal(int id) const {
        for (Animal* animal : animals_) if (animal->id() == id) return animal;
        throw AnimalNotFoundException("Животное не найдено: " + std::to_string(id));
    }
    FeedingSchedule& findSchedule(int id) {
        for (FeedingSchedule& schedule : schedules_) {
            if (schedule.id() == id) return schedule;
        }
        throw FeedingScheduleException("Кормление не найдено: " + std::to_string(id));
    }
    void completeSchedule(int id) {
        FeedingSchedule& schedule = findSchedule(id);
        if (schedule.completed()) {
            throw FeedingScheduleException("Кормление уже завершено");
        }
        schedule.complete();
    }
    void moveAnimal(int animalId, int destinationTankId) {
        Animal* animal = findAnimal(animalId);
        Tank* destination = findTank(destinationTankId);
        const int sourceTankId = animal->tankId();

        if (sourceTankId == destinationTankId && destination->containsAnimal(animalId)) {
            return;
        }

        Tank* source = nullptr;
        if (sourceTankId >= 0) {
            source = findTank(sourceTankId);
            if (!source->containsAnimal(animalId)) {
                throw AnimalNotFoundException("Животное не найдено в исходном аквариуме");
            }
        }

        destination->addAnimal(animalId);
        if (source != nullptr) {
            source->removeAnimal(animalId);
        }
        animal->assignTank(destinationTankId);
    }
    Employee* findEmployee(int id) const {
        for (Employee* employee : employees_) if (employee->id() == id) return employee;
        throw EmployeeNotFoundException("Сотрудник не найден");
    }
    void spend(double amount) {
        if (amount > budget_) throw InsufficientBudgetException("Недостаточно средств в бюджете");
        budget_ -= amount;
    }
    void replenishBudget(double amount) { budget_ += amount; }
};

}
