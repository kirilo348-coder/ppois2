#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Squid/Squid.hpp"

namespace oceanarium {

class Tank : public Identifiable {
    double volume_;
    double length_;
    double width_;
    double depth_;
    int capacity_;
    Location location_;
    WaterParameters water_;
    std::vector<int> animalIds_;
public:
    Tank(int id, std::string name, double volume, double length, double width, double depth,
         int capacity, Location location, WaterParameters water)
        : Identifiable(id, std::move(name)), volume_(volume), length_(length), width_(width),
          depth_(depth), capacity_(capacity), location_(std::move(location)),
          water_(std::move(water)) {
        if (volume_ <= 0.0 || length_ <= 0.0 || width_ <= 0.0 || depth_ <= 0.0 || capacity_ <= 0) {
            throw std::invalid_argument("Размеры и вместимость аквариума должны быть положительными");
        }
    }
    double volume() const { return volume_; }
    double length() const { return length_; }
    double width() const { return width_; }
    double depth() const { return depth_; }
    int capacity() const { return capacity_; }
    Location location() const { return location_; }
    const WaterParameters& water() const { return water_; }
    WaterParameters& mutableWater() { return water_; }
    size_t animalCount() const { return animalIds_.size(); }
    bool hasCapacity() const {
        return capacity_ > 0 && animalIds_.size() < static_cast<size_t>(capacity_);
    }
    size_t freeCapacity() const {
        if (capacity_ <= 0) return 0;
        return animalIds_.size() >= static_cast<size_t>(capacity_)
            ? 0
            : static_cast<size_t>(capacity_) - animalIds_.size();
    }
    double occupancyRate() const {
        return capacity_ <= 0 ? 1.0 : static_cast<double>(animalIds_.size()) / capacity_;
    }
    double volumePerAnimal() const {
        return animalIds_.empty() ? 0.0 : volume_ / static_cast<double>(animalIds_.size());
    }
    bool canAddBatch(size_t count) const { return count <= freeCapacity(); }
    void addAnimals(const std::vector<int>& ids) {
        if (!canAddBatch(ids.size())) {
            throw TankOvercapacityException("В аквариуме недостаточно свободного места для группы");
        }
        for (size_t i = 0; i < ids.size(); ++i) {
            bool duplicateInBatch = false;
            for (size_t j = 0; j < i; ++j) {
                if (ids[j] == ids[i]) duplicateInBatch = true;
            }
            if (containsAnimal(ids[i]) || duplicateInBatch) {
                throw AnimalAlreadyInTankException("В группе есть повторяющееся животное");
            }
        }
        animalIds_.insert(animalIds_.end(), ids.begin(), ids.end());
    }
    bool containsAnimal(int id) const {
        return std::find(animalIds_.begin(), animalIds_.end(), id) != animalIds_.end();
    }
    void addAnimal(int id) {
        if (containsAnimal(id)) {
            throw AnimalAlreadyInTankException("Животное уже находится в этом аквариуме");
        }
        if (!hasCapacity()) throw TankOvercapacityException("В аквариуме нет свободного места");
        animalIds_.push_back(id);
    }
    void removeAnimal(int id) {
        auto it = std::find(animalIds_.begin(), animalIds_.end(), id);
        if (it == animalIds_.end()) throw AnimalNotFoundException("Животное не найдено в аквариуме");
        animalIds_.erase(it);
    }
};

}
