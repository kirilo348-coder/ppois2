#pragma once

#include "exceptions.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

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

class Location {
    std::string zone_;
    int floor_;
    int room_;
public:
    Location(std::string zone, int floor, int room)
        : zone_(std::move(zone)), floor_(floor), room_(room) {}
    std::string zone() const { return zone_; }
    int floor() const { return floor_; }
    int room() const { return room_; }
    std::string text() const { return zone_ + " " + std::to_string(floor_) + "-" + std::to_string(room_); }
};

class WaterParameters {
    double temperature_;
    double salinity_;
    double ph_;
    double oxygen_;
    double nitrate_;
public:
    WaterParameters(double temperature, double salinity, double ph, double oxygen, double nitrate)
        : temperature_(temperature), salinity_(salinity), ph_(ph), oxygen_(oxygen), nitrate_(nitrate) {}
    double temperature() const { return temperature_; }
    double salinity() const { return salinity_; }
    double ph() const { return ph_; }
    double oxygen() const { return oxygen_; }
    double nitrate() const { return nitrate_; }
    void setTemperature(double value) { temperature_ = value; }
    void setSalinity(double value) { salinity_ = value; }
    void setPh(double value) { ph_ = value; }
    bool isHealthy() const { return temperature_ >= 18.0 && temperature_ <= 30.0
        && salinity_ >= 20.0 && salinity_ <= 40.0 && ph_ >= 7.5 && ph_ <= 8.5
        && oxygen_ >= 5.0 && nitrate_ <= 20.0; }
    bool needsWaterChange() const {
        return nitrate_ > 20.0 || salinity_ < 20.0 || salinity_ > 40.0;
    }
    bool needsAeration() const { return oxygen_ < 5.0; }
    void correctPh(double value) {
        if (value < 7.0 || value > 9.0) {
            throw WaterParametersException("Невозможно скорректировать pH до указанного значения");
        }
        ph_ = value;
    }
};

class Animal : public Identifiable {
    std::string species_;
    int age_;
    double weight_;
    double length_;
    std::string health_;
    std::string sex_;
protected:
    int tankId_;
public:
    Animal(int id, std::string name, std::string species, int age, double weight,
           double length, std::string sex)
        : Identifiable(id, std::move(name)), species_(std::move(species)), age_(age),
          weight_(weight), length_(length), health_("здоров"), sex_(std::move(sex)), tankId_(-1) {
        if (age < 0 || weight <= 0.0 || length <= 0.0) {
            throw InvalidAnimalDataException("Некорректные данные о размерах животного");
        }
    }
    std::string species() const { return species_; }
    int age() const { return age_; }
    double weight() const { return weight_; }
    double length() const { return length_; }
    std::string health() const { return health_; }
    std::string sex() const { return sex_; }
    int tankId() const { return tankId_; }
    void assignTank(int tankId) { tankId_ = tankId; }
    void markHealthy() { health_ = "здоров"; }
    void markSick() { health_ = "болен"; }
    void markInTreatment() { health_ = "на лечении"; }
    void celebrateBirthday() { ++age_; }
    void gainWeight(double amount) { weight_ += amount; }
    void grow(double amount) { length_ += amount; }
    bool isAdult() const { return age_ >= 2; }
    bool requiresTreatment() const { return health_ == "болен" || health_ == "на лечении"; }
    void beginTreatment() {
        if (health_ != "болен") {
            throw MedicalRecordException("Лечение можно начать только для больного животного");
        }
        health_ = "на лечении";
    }
    void completeTreatment() {
        if (health_ != "на лечении") {
            throw MedicalRecordException("У животного нет активного лечения");
        }
        health_ = "здоров";
    }
    void loseWeight(double amount) {
        if (amount <= 0.0 || weight_ - amount <= 0.0) {
            throw InvalidAnimalDataException("Потеря веса должна оставлять животное с положительным весом");
        }
        weight_ -= amount;
    }
    double bodyConditionIndex() const { return weight_ / (length_ * length_); }
};

class Fish : public Animal {
    std::string diet_;
    double swimSpeed_;
    bool reefDweller_;
    std::string scaleColor_;
public:
    Fish(int id, std::string name, std::string species, int age, double weight,
         double length, std::string sex, std::string diet, double speed)
        : Animal(id, std::move(name), std::move(species), age, weight, length, std::move(sex)),
          diet_(std::move(diet)), swimSpeed_(speed), reefDweller_(false),
          scaleColor_("серебристый") {}
    std::string diet() const { return diet_; }
    double swimSpeed() const { return swimSpeed_; }
    void setReefDweller(bool value) { reefDweller_ = value; }
    bool reefDweller() const { return reefDweller_; }
    void setScaleColor(std::string value) { scaleColor_ = std::move(value); }
    bool isFastSwimmer() const { return swimSpeed_ >= 30.0; }
    bool canLiveInReef() const { return reefDweller_; }
    void changeDiet(std::string diet) {
        if (diet.empty()) throw InvalidAnimalDataException("Рацион рыбы не может быть пустым");
        diet_ = std::move(diet);
    }
};

class Shark : public Fish {
    double biteForce_;
    bool dangerous_;
    int teethCount_;
public:
    Shark(int id, std::string name, int age, double weight, double length)
        : Fish(id, std::move(name), "акула", age, weight, length, "неизвестен", "рыба", 40.0),
          biteForce_(800.0), dangerous_(true), teethCount_(300) {}
    double biteForce() const { return biteForce_; }
    bool dangerous() const { return dangerous_; }
    int teethCount() const { return teethCount_; }
    bool requiresSecureTank() const { return dangerous_ && teethCount_ > 0; }
    double threatScore() const { return biteForce_ * (dangerous_ ? 1.0 : 0.25); }
};

class Ray : public Fish {
    double wingspan_;
    bool venomous_;
    std::string rayType_;
public:
    Ray(int id, std::string name, int age, double weight, double length)
        : Fish(id, std::move(name), "скат", age, weight, length, "неизвестен", "моллюски", 12.0),
          wingspan_(length * 1.8), venomous_(true), rayType_("скат-хвостокол") {}
    bool canDefendItself() const { return venomous_; }
    double requiredViewingDistance() const { return wingspan_ * 1.5; }
};

class Clownfish : public Fish {
    std::string anemoneSpecies_;
    bool social_;
    int groupSize_;
public:
    Clownfish(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "рыба-клоун", age, weight, 10.0, "неизвестен", "планктон", 20.0),
          anemoneSpecies_("неизвестен"), social_(true), groupSize_(1) {}
    bool needsAnemonePartner() const { return social_ && anemoneSpecies_ == "неизвестен"; }
    std::string anemoneSpecies() const { return anemoneSpecies_; }
    void setAnemoneSpecies(std::string species) {
        if (species.empty()) throw InvalidAnimalDataException("Вид актинии не может быть пустым");
        anemoneSpecies_ = std::move(species);
    }
};

class Seahorse : public Fish {
    bool malePregnancy_;
    std::string camouflageColor_;
    double tailGripStrength_;
public:
    Seahorse(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "морской конёк", age, weight, 15.0, "неизвестен", "артемия", 3.0),
          malePregnancy_(true), camouflageColor_("жёлтый"), tailGripStrength_(0.8) {}
    bool canGripPlants() const { return tailGripStrength_ > 0.0; }
    std::string camouflageColor() const { return camouflageColor_; }
    void changeCamouflage(std::string color) {
        if (color.empty()) throw InvalidAnimalDataException("Цвет маскировки не может быть пустым");
        camouflageColor_ = std::move(color);
    }
};

class Pufferfish : public Fish {
    bool inflated_;
    bool poisonous_;
    double inflationVolume_;
public:
    Pufferfish(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "рыба-фугу", age, weight, 25.0, "неизвестен", "моллюски", 8.0),
          inflated_(false), poisonous_(true), inflationVolume_(1.0) {}
    void inflate() { inflated_ = true; }
    void deflate() { inflated_ = false; }
    double defensiveVolume() const { return inflated_ ? inflationVolume_ : 0.0; }
};

class Tuna : public Fish {
    double migrationDistance_;
    bool warmBlooded_;
    double acceleration_;
public:
    Tuna(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "тунец", age, weight, 200.0, "неизвестен", "рыба", 70.0),
          migrationDistance_(0.0), warmBlooded_(true), acceleration_(50.0) {}
    void recordMigration(double distanceKm) {
        if (distanceKm <= 0.0) throw InvalidAnimalDataException("Дистанция миграции должна быть положительной");
        migrationDistance_ += distanceKm;
    }
    double migrationDistance() const { return migrationDistance_; }
    double sprintSpeed() const { return swimSpeed() + acceleration_; }
};

class CoralFish : public Fish {
    std::string coralSpecies_;
    bool territorial_;
    double reefDepth_;
public:
    CoralFish(int id, std::string name, int age, double weight)
        : Fish(id, std::move(name), "коралловая рыба", age, weight, 12.0, "неизвестен", "водоросли", 25.0),
          coralSpecies_("акропора"), territorial_(true), reefDepth_(12.0) {}
    bool canLiveAtDepth(double depth) const { return depth >= 0.0 && depth <= reefDepth_; }
    bool defendsTerritory() const { return territorial_ && !coralSpecies_.empty(); }
};

class Mammal : public Animal {
    double diveDepth_;
    int diveTime_;
    bool echolocation_;
protected:
    std::string callPattern_;
public:
    Mammal(int id, std::string name, std::string species, int age, double weight,
           double length, std::string sex)
        : Animal(id, std::move(name), std::move(species), age, weight, length, std::move(sex)),
          diveDepth_(100.0), diveTime_(20), echolocation_(false), callPattern_("неизвестно") {}
    double diveDepth() const { return diveDepth_; }
    int diveTime() const { return diveTime_; }
    bool echolocation() const { return echolocation_; }
    std::string callPattern() const { return callPattern_; }
    bool canDiveTo(double depth) const { return depth >= 0.0 && depth <= diveDepth_; }
    bool canStayUnderwater(int minutes) const { return minutes >= 0 && minutes <= diveTime_; }
};

class Dolphin : public Mammal {
    int clickFrequency_;
    bool trained_;
    std::string podName_;
public:
    Dolphin(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "дельфин", age, weight, 250.0, "неизвестен"),
          clickFrequency_(150000), trained_(false), podName_("Атлантическая группа") {}
    void train() { trained_ = true; }
    bool readyForShow() const { return trained_ && clickFrequency_ > 0; }
};

class Whale : public Mammal {
    double songLength_;
    bool baleen_;
    double baleenWidth_;
public:
    Whale(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "кит", age, weight, 1200.0, "неизвестен"),
          songLength_(30.0), baleen_(true), baleenWidth_(2.0) {}
    bool canFilterWater() const { return baleen_; }
    double filterCapacity() const { return baleen_ ? baleenWidth_ * length() : 0.0; }
};

class Seal : public Mammal {
    double whiskerSensitivity_;
    bool onIce_;
    std::string furColor_;
public:
    Seal(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "тюлень", age, weight, 180.0, "неизвестен"),
          whiskerSensitivity_(0.95), onIce_(false), furColor_("серый") {}
    void haulOut() { onIce_ = true; }
    void returnToWater() { onIce_ = false; }
    bool onIce() const { return onIce_; }
    bool canDetectPrey() const { return whiskerSensitivity_ >= 0.5; }
};

class Otter : public Mammal {
    double floatingTime_;
    bool toolUser_;
    std::string furDensity_;
public:
    Otter(int id, std::string name, int age, double weight)
        : Mammal(id, std::move(name), "выдра", age, weight, 120.0, "неизвестен"),
          floatingTime_(300.0), toolUser_(true), furDensity_("густой") {}
    bool canUseTools() const { return toolUser_; }
    double maximumFloatMinutes() const { return floatingTime_ / 60.0; }
};

class Penguin : public Animal {
    double waddleSpeed_;
    int swimmingDepth_;
    std::string colony_;
public:
    Penguin(int id, std::string name, int age, double weight)
        : Animal(id, std::move(name), "пингвин", age, weight, 70.0, "неизвестен"),
          waddleSpeed_(5.0), swimmingDepth_(50), colony_("Антарктическая") {}
    bool canSwimAtDepth(int depth) const { return depth >= 0 && depth <= swimmingDepth_; }
    double swimmingSpeed() const { return waddleSpeed_ * 4.0; }
};

class Reptile : public Animal {
    bool coldBlooded_;
    std::string scalePattern_;
    double baskingTemperature_;
public:
    Reptile(int id, std::string name, std::string species, int age, double weight,
            double length)
        : Animal(id, std::move(name), std::move(species), age, weight, length, "неизвестен"),
          coldBlooded_(true), scalePattern_("однотонный"), baskingTemperature_(28.0) {}
    bool needsBasking(double currentTemperature) const {
        return coldBlooded_ && currentTemperature < baskingTemperature_;
    }
    bool canBaskAt(double temperature) const {
        return temperature >= baskingTemperature_ - 2.0 && temperature <= baskingTemperature_ + 2.0;
    }
};

class Turtle : public Reptile {
    double shellLength_;
    bool endangered_;
    int eggCount_;
public:
    Turtle(int id, std::string name, int age, double weight)
        : Reptile(id, std::move(name), "черепаха", age, weight, 60.0),
          shellLength_(55.0), endangered_(true), eggCount_(100) {}
    void layEggs(int count) {
        if (count <= 0) throw InvalidAnimalDataException("Количество яиц должно быть положительным");
        eggCount_ += count;
    }
    int eggCount() const { return eggCount_; }
    bool needsProtection() const { return endangered_; }
};

class SeaSnake : public Reptile {
    bool venomous_;
    double venomPotency_;
    bool marine_;
public:
    SeaSnake(int id, std::string name, int age, double weight)
        : Reptile(id, std::move(name), "морская змея", age, weight, 150.0),
          venomous_(true), venomPotency_(0.8), marine_(true) {}
    bool isVenomous() const { return venomous_ && venomPotency_ > 0.0; }
    bool canLiveInMarineHabitat() const { return marine_; }
};

class Crocodile : public Reptile {
    double biteForce_;
    bool ambushHunter_;
    int toothCount_;
public:
    Crocodile(int id, std::string name, int age, double weight)
        : Reptile(id, std::move(name), "крокодил", age, weight, 300.0),
          biteForce_(5000.0), ambushHunter_(true), toothCount_(64) {}
    bool canAmbush() const { return ambushHunter_; }
    double huntingPower() const { return biteForce_ * toothCount_; }
};

class Invertebrate : public Animal {
    bool hasSkeleton_;
    std::string symmetry_;
    int tentacleCount_;
public:
    Invertebrate(int id, std::string name, std::string species, int age, double weight,
                 double length)
        : Animal(id, std::move(name), std::move(species), age, weight, length, "неизвестен"),
          hasSkeleton_(false), symmetry_("радиальная"), tentacleCount_(0) {}
    bool needsSoftSubstrate() const { return !hasSkeleton_; }
    bool isRadiallySymmetric() const { return symmetry_ == "радиальная"; }
};

class Octopus : public Invertebrate {
    int armCount_;
    bool ink_;
    double intelligenceScore_;
public:
    Octopus(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "осьминог", age, weight, 60.0),
          armCount_(8), ink_(true), intelligenceScore_(0.95) {}
    bool releaseInk() {
        if (!ink_) return false;
        ink_ = false;
        return true;
    }
    void replenishInk() { ink_ = true; }
    bool canSolvePuzzle(double difficulty) const {
        return difficulty >= 0.0 && difficulty <= intelligenceScore_;
    }
};

class Jellyfish : public Invertebrate {
    bool stinging_;
    double bellDiameter_;
    std::string glowColor_;
public:
    Jellyfish(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "медуза", age, weight, 20.0),
          stinging_(true), bellDiameter_(30.0), glowColor_("синий") {}
    bool canSting() const { return stinging_; }
    bool isVisibleInDarkness() const { return !glowColor_.empty(); }
};

class Lobster : public Invertebrate {
    int legCount_;
    double clawStrength_;
    bool moulting_;
public:
    Lobster(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "омар", age, weight, 35.0),
          legCount_(10), clawStrength_(700.0), moulting_(false) {}
    void beginMoulting() { moulting_ = true; }
    void finishMoulting() { moulting_ = false; }
    bool isMoulting() const { return moulting_; }
};

class Squid : public Invertebrate {
    int tentacles_;
    int arms_;
    double jetSpeed_;
public:
    Squid(int id, std::string name, int age, double weight)
        : Invertebrate(id, std::move(name), "кальмар", age, weight, 100.0),
          tentacles_(2), arms_(8), jetSpeed_(25.0) {}
    double escapeDistance(double seconds) const {
        if (seconds < 0.0) throw InvalidAnimalDataException("Время движения не может быть отрицательным");
        return jetSpeed_ * seconds;
    }
    bool canUseJetPropulsion() const { return jetSpeed_ > 0.0; }
};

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

class ShowTank : public Tank {
    bool hasAudience_;
    int seatCapacity_;
    double showDuration_;
public:
    ShowTank(int id, std::string name, double volume, int capacity, Location location,
             WaterParameters water)
        : Tank(id, std::move(name), volume, 20.0, 10.0, 5.0, capacity, std::move(location),
               std::move(water)),
          hasAudience_(true), seatCapacity_(200), showDuration_(30.0) {}
    bool canHostVisitors(size_t visitors) const {
        return hasAudience_ && visitors <= static_cast<size_t>(seatCapacity_);
    }
    double showDurationHours() const { return showDuration_ / 60.0; }
};

class QuarantineTank : public Tank {
    int isolationDays_;
    bool uvLight_;
    bool separateFiltration_;
public:
    QuarantineTank(int id, std::string name, double volume, Location location,
                   WaterParameters water)
        : Tank(id, std::move(name), volume, 5.0, 3.0, 2.0, 3, std::move(location),
               std::move(water)),
          isolationDays_(14), uvLight_(true), separateFiltration_(true) {}
    bool isolationComplete(int days) const { return days >= isolationDays_; }
    bool requiresSpecialFiltration() const { return separateFiltration_; }
    bool requiresUvTreatment() const { return uvLight_; }
};

class NurseryTank : public Tank {
    double temperature_;
    double feedingFrequency_;
    int juvenileCapacity_;
public:
    NurseryTank(int id, std::string name, double volume, Location location,
                WaterParameters water)
        : Tank(id, std::move(name), volume, 6.0, 4.0, 2.0, 20, std::move(location),
               std::move(water)),
          temperature_(26.0), feedingFrequency_(6.0), juvenileCapacity_(20) {}
    bool canHouseJuvenile(int age) const { return age >= 0 && age < 2; }
    bool isAtJuvenileCapacity(size_t juvenileCount) const {
        return juvenileCount >= static_cast<size_t>(juvenileCapacity_);
    }
    int dailyFeedings() const { return static_cast<int>(feedingFrequency_); }
};

class ReefTank : public Tank {
    double coralDensity_;
    bool ledLighting_;
    int rockCount_;
public:
    ReefTank(int id, std::string name, double volume, Location location,
             WaterParameters water)
        : Tank(id, std::move(name), volume, 12.0, 8.0, 4.0, 40, std::move(location),
               std::move(water)),
          coralDensity_(0.7), ledLighting_(true), rockCount_(25) {}
    bool supportsCoralGrowth() const { return coralDensity_ > 0.0 && ledLighting_; }
    bool needsLightingMaintenance() const { return !ledLighting_; }
    double coralCoveragePercent() const { return coralDensity_ * 100.0; }
};

class OpenOceanTank : public Tank {
    double currentSpeed_;
    bool deepZone_;
    int viewingPanels_;
public:
    OpenOceanTank(int id, std::string name, double volume, Location location,
                  WaterParameters water)
        : Tank(id, std::move(name), volume, 50.0, 20.0, 12.0, 10, std::move(location),
               std::move(water)),
          currentSpeed_(2.5), deepZone_(true), viewingPanels_(8) {}
    bool supportsDeepWaterSpecies() const { return deepZone_; }
    bool hasFastCurrent() const { return currentSpeed_ >= 2.0; }
    int viewingPanelCount() const { return viewingPanels_; }
};

class Employee : public Identifiable {
    std::string role_;
    double salary_;
    int experience_;
    std::string phone_;
    bool onDuty_;
public:
    Employee(int id, std::string name, std::string role, double salary, int experience)
        : Identifiable(id, std::move(name)), role_(std::move(role)), salary_(salary),
          experience_(experience), phone_(""), onDuty_(false) {}
    std::string role() const { return role_; }
    double salary() const { return salary_; }
    int experience() const { return experience_; }
    std::string phone() const { return phone_; }
    bool onDuty() const { return onDuty_; }
    void setPhone(std::string value) { phone_ = std::move(value); }
    void startShift() { onDuty_ = true; }
    void endShift() { onDuty_ = false; }
    bool availableForShift() const { return !onDuty_; }
    double annualSalary() const { return salary_ * 12.0; }
    bool hasExperience(int years) const { return years >= 0 && experience_ >= years; }
    void grantBonus(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Размер премии должен быть положительным");
        salary_ += amount;
    }
};

class Aquarist : public Employee {
    int certificationLevel_;
    bool divingCertified_;
    std::string specialization_;
public:
    Aquarist(int id, std::string name, int experience)
        : Employee(id, std::move(name), "аквариумист", 1400.0, experience),
          certificationLevel_(2), divingCertified_(true), specialization_("морская фауна") {}
    bool canDiveToTank(int depth) const { return divingCertified_ && depth <= certificationLevel_ * 10; }
    bool inspectTank(const Tank& tank) const {
        return canDiveToTank(static_cast<int>(tank.depth())) && tank.water().isHealthy();
    }
    bool shouldInspectWater(const WaterParameters& water) const {
        return !water.isHealthy() || water.needsWaterChange() || water.needsAeration();
    }
    bool specializesIn(std::string speciesGroup) const {
        return specialization_ == speciesGroup;
    }
};

class Veterinarian : public Employee {
    std::string licenceNumber_;
    bool surgeryCertified_;
    int treatedAnimals_;
public:
    Veterinarian(int id, std::string name, int experience)
        : Employee(id, std::move(name), "ветеринар", 2200.0, experience),
          licenceNumber_("ВЕТ-000"), surgeryCertified_(true), treatedAnimals_(0) {}
    void treat(Animal& animal) {
        animal.beginTreatment();
        recordTreatment();
    }
    void recordTreatment() { ++treatedAnimals_; }
    bool canPerformSurgery() const { return surgeryCertified_; }
    int treatmentCount() const { return treatedAnimals_; }
};

class Biologist : public Employee {
    std::string researchArea_;
    int publications_;
    bool fieldWork_;
public:
    Biologist(int id, std::string name, int experience)
        : Employee(id, std::move(name), "биолог", 1800.0, experience),
          researchArea_("морская биология"), publications_(0), fieldWork_(true) {}
    bool assessHabitat(const Animal& animal, const WaterParameters& water) const {
        return animal.health() == "здоров" && water.isHealthy();
    }
    void publishResearch() { ++publications_; }
    bool canConductFieldWork() const { return fieldWork_; }
    int publicationCount() const { return publications_; }
};

class Trainer : public Employee {
    std::string speciesExpertise_;
    int showCount_;
    bool safetyCertified_;
public:
    Trainer(int id, std::string name, int experience)
        : Employee(id, std::move(name), "тренер", 1600.0, experience),
          speciesExpertise_("млекопитающие"), showCount_(0), safetyCertified_(true) {}
    void trainDolphin(Dolphin& dolphin) {
        if (!canTrain("млекопитающие")) {
            throw std::invalid_argument("Тренер не имеет допуска к морским млекопитающим");
        }
        dolphin.train();
    }
    void recordShow() { ++showCount_; }
    bool canTrain(std::string speciesGroup) const {
        return safetyCertified_ && speciesExpertise_ == speciesGroup;
    }
    int completedShowCount() const { return showCount_; }
};

class Cashier : public Employee {
    double cashBalance_;
    int transactionsCount_;
    std::string registerId_;
public:
    Cashier(int id, std::string name)
        : Employee(id, std::move(name), "кассир", 900.0, 1),
          cashBalance_(0.0), transactionsCount_(0), registerId_("К-1") {}
    void registerPayment(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Сумма платежа должна быть положительной");
        cashBalance_ += amount;
        ++transactionsCount_;
    }
    void issueRefund(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Сумма возврата должна быть положительной");
        if (amount > cashBalance_) throw InsufficientBudgetException("В кассе недостаточно средств для возврата");
        cashBalance_ -= amount;
        ++transactionsCount_;
    }
    double cashBalance() const { return cashBalance_; }
    int transactionCount() const { return transactionsCount_; }
};

class SecurityGuard : public Employee {
    std::string shift_;
    bool patrolReady_;
    int patrolCount_;
public:
    SecurityGuard(int id, std::string name)
        : Employee(id, std::move(name), "охранник", 950.0, 2),
          shift_("дневная"), patrolReady_(true), patrolCount_(0) {}
    bool recordPatrol() {
        if (!patrolReady_) return false;
        ++patrolCount_;
        return true;
    }
    bool patrolTank(const Tank& tank) {
        return tank.animalCount() <= static_cast<size_t>(tank.capacity()) && recordPatrol();
    }
    void setPatrolReadiness(bool ready) { patrolReady_ = ready; }
    int patrolCount() const { return patrolCount_; }
};

class Supply;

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

class WaterTest : public Identifiable {
    int tankId_;
    double temperature_;
    double ph_;
    double oxygen_;
    bool passed_;
public:
    WaterTest(int id, int tankId, double temperature, double ph, double oxygen)
        : Identifiable(id, "анализ-" + std::to_string(id)), tankId_(tankId),
          temperature_(temperature), ph_(ph), oxygen_(oxygen), passed_(ph >= 7.5 && ph <= 8.5) {}
    int tankId() const { return tankId_; }
    bool passed() const { return passed_; }
    double temperature() const { return temperature_; }
    double ph() const { return ph_; }
    double oxygen() const { return oxygen_; }
    bool temperatureSafe() const { return temperature_ >= 18.0 && temperature_ <= 30.0; }
    bool oxygenSafe() const { return oxygen_ >= 5.0; }
    bool requiresRetest() const { return !passed_ || !temperatureSafe() || !oxygenSafe(); }
    bool tests(const Tank& tank) const { return tank.id() == tankId_; }
};

class Supply : public Identifiable {
    std::string unit_;
    double quantity_;
    double minimum_;
    double price_;
public:
    Supply(int id, std::string name, std::string unit, double quantity, double price)
        : Identifiable(id, std::move(name)), unit_(std::move(unit)), quantity_(quantity),
          minimum_(10.0), price_(price) {}
    std::string unit() const { return unit_; }
    double quantity() const { return quantity_; }
    double minimum() const { return minimum_; }
    double price() const { return price_; }
    bool low() const { return quantity_ < minimum_; }
    void consume(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Расход должен быть положительным");
        if (amount > quantity_) throw SupplyNotFoundException("Недостаточно запасов");
        quantity_ -= amount;
    }
    void refill(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Поставка должна быть положительной");
        quantity_ += amount;
    }
    bool canCover(double amount) const { return amount >= 0.0 && quantity_ >= amount; }
    double restockCost(double amount) const {
        if (amount < 0.0) throw std::invalid_argument("Объём поставки не может быть отрицательным");
        return amount * price_;
    }
    bool enoughForMaintenance(const Tank& tank, double amountPerVolume) const {
        if (amountPerVolume <= 0.0) {
            throw std::invalid_argument("Норма расхода должна быть положительной");
        }
        return unit_ == "л" && quantity_ >= tank.volume() * amountPerVolume;
    }
};

inline void MaintenanceWorker::replaceFilter(Tank& tank, Supply& filter) {
    if (tank.animalCount() == 0) {
        throw std::invalid_argument("Нельзя менять фильтр пустого аквариума");
    }
    filter.consume(1.0);
    recordRepair();
}

class FishFood : public Supply {
    std::string fishSpecies_;
    double protein_;
    bool frozen_;
public:
    FishFood(int id, std::string name)
        : Supply(id, std::move(name), "кг", 100.0, 12.0),
          fishSpecies_("морская рыба"), protein_(45.0), frozen_(true) {}
};

class CleaningSupply : public Supply {
    std::string safetyLevel_;
    bool toxic_;
    double dilution_;
public:
    CleaningSupply(int id, std::string name)
        : Supply(id, std::move(name), "л", 50.0, 8.0),
          safetyLevel_("средний"), toxic_(true), dilution_(0.05) {}
};

class Medicine : public Supply {
    std::string targetDisease_;
    int doseMg_;
    bool prescription_;
public:
    Medicine(int id, std::string name)
        : Supply(id, std::move(name), "доза", 30.0, 20.0),
          targetDisease_("общее назначение"), doseMg_(50), prescription_(true) {}
};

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

class FeedingShow : public Show {
    std::string targetSpecies_;
    double portionKg_;
public:
    FeedingShow(int id, std::string time)
        : Show(id, "Показательное кормление", "Рацион морских животных", std::move(time), 20, 150),
          targetSpecies_("акулы"), portionKg_(15.0) {}
    bool targets(std::string species) const { return targetSpecies_ == species; }
    bool targetsAnimal(const Animal& animal) const {
        return animal.species() == targetSpecies_ ||
               (targetSpecies_ == "акулы" && animal.species() == "акула");
    }
    double portionForGroup(size_t animalCount) const {
        return portionKg_ * static_cast<double>(animalCount);
    }
};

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
