#include "domain.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace oceanarium;

static void printMenu() {
    std::cout
        << "\n=== Управление океанариумом ===\n"
        << "1. Показать состояние океанариума\n"
        << "2. Поместить животное в аквариум\n"
        << "3. Убрать животное из аквариума\n"
        << "4. Добавить кормление\n"
        << "5. Завершить кормление\n"
        << "6. Отметить животное как больное\n"
        << "7. Отметить животное как здоровое\n"
        << "8. Добавить сотрудника\n"
        << "9. Проверить параметры воды\n"
        << "10. Провести представление\n"
        << "11. Показать содержимое аквариума\n"
        << "12. Начать лечение у ветеринара\n"
        << "13. Завершить лечение животного\n"
        << "14. Статистика представлений\n"
        << "15. Зарплаты и фонд оплаты труда\n"
        << "16. Выдать премию сотруднику\n"
        << "17. Медицинские карты\n"
        << "18. Проверка и коррекция воды\n"
        << "19. Складские запасы\n"
        << "20. Перенести кормление\n"
        << "21. Смены и задачи сотрудников\n"
        << "22. Поведение животного\n"
        << "0. Выход\n"
        << "Выберите действие: ";
}

static void printAnimals(const AquariumSystem& oceanarium) {
    std::cout << "Доступные животные:\n";
    if (oceanarium.animals().empty()) {
        std::cout << "Животных пока нет.\n";
        return;
    }

    for (const Animal* animal : oceanarium.animals()) {
        std::cout << "[#" << animal->id() << "] " << animal->name()
                  << " (" << animal->species() << ", " << animal->health();
        if (animal->tankId() >= 0) {
            std::cout << ", аквариум: "
                      << oceanarium.findTank(animal->tankId())->name();
        } else {
            std::cout << ", не размещено";
        }
        std::cout << ")\n";
    }
}

static void printEmployees(const AquariumSystem& oceanarium) {
    std::cout << "Сотрудники:\n";
    if (oceanarium.employees().empty()) {
        std::cout << "Сотрудников пока нет.\n";
        return;
    }

    for (const Employee* employee : oceanarium.employees()) {
        std::cout << "[#" << employee->id() << "] " << employee->name()
                  << " (" << employee->role() << "): "
                  << employee->salary() << " в месяц, "
                  << employee->annualSalary() << " в год, смена: "
                  << (employee->onDuty() ? "идет" : "не начата") << ".\n";
    }
}

static void printMedicalRecords(AquariumSystem& oceanarium) {
    const std::vector<MedicalRecord>& records = oceanarium.medicalRecords();
    if (records.empty()) {
        std::cout << "Медицинских карт пока нет.\n";
        return;
    }

    std::cout << "Медицинские карты:\n";
    for (const MedicalRecord& record : records) {
        Animal* animal = oceanarium.findAnimal(record.animalId());
        std::cout << "[#" << record.id() << "] " << animal->name()
                  << ": " << record.diagnosis()
                  << ", назначение: " << record.treatment()
                  << ", дата: " << record.date()
                  << ", статус: " << (record.closed() ? "закрыта" : "открыта") << "\n";
    }
}

static void printSupplies(const std::vector<Supply*>& supplies) {
    std::cout << "Складские запасы:\n";
    for (const Supply* supply : supplies) {
        std::cout << "[#" << supply->id() << "] " << supply->name()
                  << ": " << supply->quantity() << " " << supply->unit()
                  << (supply->low() ? " (ниже минимального запаса)" : "") << "\n";
    }
}

static bool readInteger(const char* prompt, int& value) {
    std::cout << prompt;
    if (std::cin >> value) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Ожидалось целое число.\n";
    return false;
}

static bool readNumber(const char* prompt, double& value) {
    std::cout << prompt;
    if (std::cin >> value && std::isfinite(value)) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Ожидалось конечное число.\n";
    return false;
}

static bool readLine(const char* prompt, std::string& value) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin >> std::ws, value));
}

static Supply* findSupply(const std::vector<Supply*>& supplies, int id) {
    for (Supply* supply : supplies) {
        if (supply->id() == id) return supply;
    }
    throw SupplyNotFoundException("Запас не найден: " + std::to_string(id));
}

static void runAnimalBehavior(AquariumSystem& oceanarium) {
    printAnimals(oceanarium);
    int animalId;
    if (!readInteger("Номер животного: ", animalId)) return;
    Animal* animal = oceanarium.findAnimal(animalId);

    if (auto* octopus = dynamic_cast<Octopus*>(animal)) {
        int action;
        if (!readInteger("1 - Выпустить чернила, 2 - Восстановить запас, 3 - Решить задачу: ",
                         action)) return;
        if (action == 1) {
            std::cout << (octopus->releaseInk() ? "Осьминог выпустил чернила.\n"
                                                : "Запас чернил уже израсходован.\n");
        } else if (action == 2) {
            octopus->replenishInk();
            std::cout << "Запас чернил восстановлен.\n";
        } else if (action == 3) {
            double difficulty;
            if (!readNumber("Сложность задачи (0-0.95): ", difficulty)) return;
            std::cout << (octopus->canSolvePuzzle(difficulty) ? "Осьминог справится.\n"
                                                              : "Задача слишком сложная.\n");
        } else {
            std::cout << "Неизвестное действие.\n";
        }
    } else if (auto* pufferfish = dynamic_cast<Pufferfish*>(animal)) {
        int action;
        if (!readInteger("1 - Раздуться, 2 - Сдуться: ", action)) return;
        if (action == 1) pufferfish->inflate();
        else if (action == 2) pufferfish->deflate();
        else {
            std::cout << "Неизвестное действие.\n";
            return;
        }
        std::cout << "Защитный объём: " << pufferfish->defensiveVolume() << "\n";
    } else if (auto* tuna = dynamic_cast<Tuna*>(animal)) {
        double distance;
        if (!readNumber("Дистанция миграции (км): ", distance)) return;
        tuna->recordMigration(distance);
        std::cout << "Учтено километров миграции: " << tuna->migrationDistance() << "\n";
    } else if (auto* clownfish = dynamic_cast<Clownfish*>(animal)) {
        std::string species;
        if (!readLine("Вид актинии-партнёра: ", species)) return;
        clownfish->setAnemoneSpecies(species);
        std::cout << "Партнёр рыбы-клоуна: " << clownfish->anemoneSpecies() << "\n";
    } else if (auto* seahorse = dynamic_cast<Seahorse*>(animal)) {
        std::string color;
        if (!readLine("Новый цвет маскировки: ", color)) return;
        seahorse->changeCamouflage(color);
        std::cout << "Цвет маскировки изменён на " << seahorse->camouflageColor() << ".\n";
    } else if (auto* dolphin = dynamic_cast<Dolphin*>(animal)) {
        dolphin->train();
        std::cout << "Дельфин обучен. Готовность к шоу: "
                  << (dolphin->readyForShow() ? "да" : "нет") << ".\n";
    } else if (auto* seal = dynamic_cast<Seal*>(animal)) {
        int action;
        if (!readInteger("1 - Выйти на лёд, 2 - Вернуться в воду: ", action)) return;
        if (action == 1) seal->haulOut();
        else if (action == 2) seal->returnToWater();
        else {
            std::cout << "Неизвестное действие.\n";
            return;
        }
        std::cout << "Тюлень " << (seal->onIce() ? "на льду.\n" : "в воде.\n");
    } else if (auto* turtle = dynamic_cast<Turtle*>(animal)) {
        int eggs;
        if (!readInteger("Сколько яиц отложено: ", eggs)) return;
        turtle->layEggs(eggs);
        std::cout << "Всего яиц: " << turtle->eggCount() << "\n";
    } else if (auto* lobster = dynamic_cast<Lobster*>(animal)) {
        int action;
        if (!readInteger("1 - Начать линьку, 2 - Завершить линьку: ", action)) return;
        if (action == 1) lobster->beginMoulting();
        else if (action == 2) lobster->finishMoulting();
        else {
            std::cout << "Неизвестное действие.\n";
            return;
        }
        std::cout << "Линька " << (lobster->isMoulting() ? "началась.\n" : "завершена.\n");
    } else if (auto* squid = dynamic_cast<Squid*>(animal)) {
        double seconds;
        if (!readNumber("Время реактивного движения (сек): ", seconds)) return;
        std::cout << "Дистанция спасения: " << squid->escapeDistance(seconds) << " м.\n";
    } else if (auto* shark = dynamic_cast<Shark*>(animal)) {
        std::cout << "Требуется защищённый аквариум: "
                  << (shark->requiresSecureTank() ? "да" : "нет")
                  << ", угроза: " << shark->threatScore() << "\n";
    } else if (auto* ray = dynamic_cast<Ray*>(animal)) {
        std::cout << "Может защищаться: " << (ray->canDefendItself() ? "да" : "нет")
                  << ", дистанция наблюдения: " << ray->requiredViewingDistance() << " м.\n";
    } else if (auto* coralFish = dynamic_cast<CoralFish*>(animal)) {
        double depth;
        if (!readNumber("Глубина (м): ", depth)) return;
        std::cout << "Подходит для этой глубины: "
                  << (coralFish->canLiveAtDepth(depth) ? "да" : "нет") << "\n";
    } else if (auto* whale = dynamic_cast<Whale*>(animal)) {
        std::cout << "Объём фильтрации воды: " << whale->filterCapacity() << "\n";
    } else if (auto* otter = dynamic_cast<Otter*>(animal)) {
        std::cout << "Использует инструменты: " << (otter->canUseTools() ? "да" : "нет")
                  << ", держится на воде до " << otter->maximumFloatMinutes() << " мин.\n";
    } else if (auto* penguin = dynamic_cast<Penguin*>(animal)) {
        int depth;
        if (!readInteger("Глубина плавания (м): ", depth)) return;
        std::cout << "Пингвин может плавать на этой глубине: "
                  << (penguin->canSwimAtDepth(depth) ? "да" : "нет") << "\n";
    } else if (auto* seaSnake = dynamic_cast<SeaSnake*>(animal)) {
        std::cout << "Ядовитая: " << (seaSnake->isVenomous() ? "да" : "нет")
                  << ", морская: " << (seaSnake->canLiveInMarineHabitat() ? "да" : "нет") << "\n";
    } else if (auto* crocodile = dynamic_cast<Crocodile*>(animal)) {
        std::cout << "Охотится из засады: " << (crocodile->canAmbush() ? "да" : "нет")
                  << ", сила охоты: " << crocodile->huntingPower() << "\n";
    } else if (auto* jellyfish = dynamic_cast<Jellyfish*>(animal)) {
        std::cout << "Может жалить: " << (jellyfish->canSting() ? "да" : "нет")
                  << ", видна в темноте: " << (jellyfish->isVisibleInDarkness() ? "да" : "нет") << "\n";
    } else if (auto* fish = dynamic_cast<Fish*>(animal)) {
        std::string diet;
        if (!readLine("Новый рацион: ", diet)) return;
        fish->changeDiet(diet);
        std::cout << "Рацион изменён на " << fish->diet() << ".\n";
    } else {
        std::cout << "Для этого вида нет отдельного интерактивного действия.\n";
    }
}

static void runEmployeeTask(Employee& employee, AquariumSystem& oceanarium,
                            const std::vector<Supply*>& supplies) {
    if (!employee.onDuty()) {
        std::cout << "Сначала начните смену сотрудника.\n";
        return;
    }

    if (auto* aquarist = dynamic_cast<Aquarist*>(&employee)) {
        int tankId;
        if (!readInteger("Номер аквариума для осмотра: ", tankId)) return;
        Tank* tank = oceanarium.findTank(tankId);
        std::cout << "Осмотр "
                  << (aquarist->inspectTank(*tank) ? "пройден" : "требует внимания")
                  << ". Проверить воду: "
                  << (aquarist->shouldInspectWater(tank->water()) ? "да" : "нет") << "\n";
    } else if (auto* veterinarian = dynamic_cast<Veterinarian*>(&employee)) {
        std::cout << "Используйте пункты 12 и 13 для лечебного цикла.\n"
                  << "Проведено лечений: " << veterinarian->treatmentCount() << "\n";
    } else if (auto* biologist = dynamic_cast<Biologist*>(&employee)) {
        int animalId;
        if (!readInteger("Номер животного для наблюдения: ", animalId)) return;
        Animal* animal = oceanarium.findAnimal(animalId);
        if (animal->tankId() < 0) {
            std::cout << "Животное не размещено в аквариуме.\n";
            return;
        }
        Tank* tank = oceanarium.findTank(animal->tankId());
        std::cout << "Среда и состояние "
                  << (biologist->assessHabitat(*animal, tank->water()) ? "в норме" : "требуют изучения")
                  << ".\n";
        biologist->publishResearch();
        std::cout << "Опубликовано исследований: " << biologist->publicationCount() << "\n";
    } else if (auto* trainer = dynamic_cast<Trainer*>(&employee)) {
        int animalId;
        printAnimals(oceanarium);
        if (!readInteger("Номер дельфина для тренировки: ", animalId)) return;
        Animal* animal = oceanarium.findAnimal(animalId);
        auto* dolphin = dynamic_cast<Dolphin*>(animal);
        if (dolphin == nullptr) {
            std::cout << "Выбранное животное не является дельфином.\n";
            return;
        }
        trainer->trainDolphin(*dolphin);
        std::cout << dolphin->name() << " обучен; готовность к шоу: "
                  << (dolphin->readyForShow() ? "да" : "нет") << ".\n";
    } else if (auto* cashier = dynamic_cast<Cashier*>(&employee)) {
        int action;
        if (!readInteger("1 - Принять оплату, 2 - Оформить возврат: ", action)) return;
        double amount;
        if (!readNumber("Сумма: ", amount)) return;
        if (amount <= 0.0) {
            std::cout << "Сумма должна быть положительной.\n";
            return;
        }
        if (action == 1) cashier->registerPayment(amount);
        else if (action == 2) cashier->issueRefund(amount);
        else {
            std::cout << "Неизвестное действие.\n";
            return;
        }
        std::cout << "Баланс кассы: " << cashier->cashBalance()
                  << ", операций: " << cashier->transactionCount() << ".\n";
    } else if (auto* guard = dynamic_cast<SecurityGuard*>(&employee)) {
        int tankId;
        if (!readInteger("Номер аквариума для патруля: ", tankId)) return;
        Tank* tank = oceanarium.findTank(tankId);
        std::cout << (guard->patrolTank(*tank) ? "Патруль зарегистрирован.\n"
                                               : "Охранник не готов к патрулю.\n");
    } else if (auto* worker = dynamic_cast<MaintenanceWorker*>(&employee)) {
        int tankId;
        int supplyId;
        if (!readInteger("Номер заселённого аквариума: ", tankId)) return;
        Tank* tank = oceanarium.findTank(tankId);
        printSupplies(supplies);
        if (!readInteger("Номер фильтра на складе: ", supplyId)) return;
        Supply* filter = findSupply(supplies, supplyId);
        worker->replaceFilter(*tank, *filter);
        std::cout << "Фильтр заменён; выполнено ремонтов: " << worker->repairCount() << ".\n";
    } else if (auto* guide = dynamic_cast<Guide*>(&employee)) {
        double rating;
        if (!readNumber("Оценка экскурсии (1-5): ", rating)) return;
        guide->completeTour(rating);
        std::cout << "Средняя оценка экскурсий: " << guide->averageTourRating() << ".\n";
    } else {
        std::cout << "Для этой должности отдельное действие не задано.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    AquariumSystem oceanarium(1, "Мир океана", 500000.0);
    Tank mainTank(1, "Главный риф", 500.0, 20.0, 12.0, 8.0, 10,
                  Location("Морской зал", 1, 101),
                  WaterParameters(24.0, 34.0, 8.1, 7.5, 4.0));
    ShowTank showTank(2, "Арена дельфинов", 1000.0, 20,
                      Location("Зал представлений", 1, 201),
                      WaterParameters(22.0, 33.0, 8.0, 8.0, 3.0));
    ReefTank reefTank(3, "Галерея кораллов", 300.0,
                      Location("Морской зал", 1, 102),
                      WaterParameters(25.0, 35.0, 8.2, 7.8, 3.5));
    oceanarium.addTank(&mainTank);
    oceanarium.addTank(&showTank);
    oceanarium.addTank(&reefTank);

    Clownfish nemo(1, "Клоун рыба №1", 3, 0.2);
    Shark shark(2, "Акула №1", 8, 400.0, 300.0);
    Dolphin dolphin(3, "Дельфин №1", 12, 180.0);
    dolphin.train();
    Turtle turtle(4, "Черепаха №1", 25, 80.0);
    Octopus octopus(5, "Осьминог №1", 4, 5.0);
    Ray ray(6, "Скат №1", 5, 20.0, 100.0);
    Seahorse seahorse(7, "Морской конёк №1", 2, 0.2);
    Pufferfish pufferfish(8, "Рыба-фугу №1", 3, 1.0);
    Tuna tuna(9, "Тунец №1", 4, 10.0);
    CoralFish coralFish(10, "Коралловая рыба №1", 2, 0.5);
    Whale whale(11, "Кит №1", 20, 1000.0);
    Seal seal(12, "Тюлень №1", 6, 70.0);
    Otter otter(13, "Выдра №1", 3, 15.0);
    Penguin penguin(14, "Пингвин №1", 5, 20.0);
    SeaSnake seaSnake(15, "Морская змея №1", 6, 4.0);
    Crocodile crocodile(16, "Крокодил №1", 12, 300.0);
    Jellyfish jellyfish(17, "Медуза №1", 1, 0.5);
    Lobster lobster(18, "Омар №1", 8, 3.0);
    Squid squid(19, "Кальмар №1", 2, 2.0);
    nemo.assignTank(1);
    shark.assignTank(1);
    dolphin.assignTank(2);
    turtle.assignTank(3);
    octopus.assignTank(3);
    ray.assignTank(1);
    seahorse.assignTank(1);
    pufferfish.assignTank(1);
    tuna.assignTank(1);
    coralFish.assignTank(1);
    whale.assignTank(2);
    seal.assignTank(2);
    otter.assignTank(2);
    penguin.assignTank(2);
    seaSnake.assignTank(3);
    crocodile.assignTank(3);
    jellyfish.assignTank(3);
    lobster.assignTank(3);
    squid.assignTank(3);
    const std::vector<Animal*> demoAnimals{
        &nemo, &shark, &dolphin, &turtle, &octopus, &ray, &seahorse, &pufferfish,
        &tuna, &coralFish, &whale, &seal, &otter, &penguin, &seaSnake, &crocodile,
        &jellyfish, &lobster, &squid
    };
    for (Animal* animal : demoAnimals) {
        oceanarium.addAnimal(animal);
        oceanarium.findTank(animal->tankId())->addAnimal(animal->id());
    }

    Aquarist aquarist(1, "Анна", 7);
    Veterinarian veterinarian(2, "Иван", 10);
    aquarist.startShift();
    veterinarian.startShift();
    oceanarium.addEmployee(&aquarist);
    oceanarium.addEmployee(&veterinarian);
    std::vector<std::unique_ptr<Employee>> registeredEmployees;

    DolphinShow dolphinShow(1, "12:30");
    oceanarium.addShow(&dolphinShow);
    FishFood fishFood(1, "Замороженная рыба");
    CleaningSupply cleaningSupply(2, "Средство для очистки");
    Medicine medicine(3, "Общее лекарство");
    Supply filterSupply(4, "Фильтр", "шт", 12.0, 150.0);
    const std::vector<Supply*> supplies{&fishFood, &cleaningSupply, &medicine, &filterSupply};
    std::vector<WaterTest> waterTests;

    while (true) {
        printMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        try {
            if (choice == 0) {
                break;
            }
            if (choice == 1) {
                std::cout << "Океанариум: " << oceanarium.name()
                          << "\nБюджет: " << oceanarium.budget()
                          << "\nАквариумы: " << oceanarium.tankCount()
                          << "\nЖивотные: " << oceanarium.animalCount()
                          << "\nСотрудники: " << oceanarium.employeeCount()
                          << "\nФонд зарплат в месяц: " << oceanarium.monthlyPayroll() << "\n";
            } else if (choice == 2) {
                int tankId;
                int animalId;
                std::cout << "Доступные аквариумы:\n";
                std::cout << "1 - Главный риф\n";
                std::cout << "2 - Арена дельфинов\n";
                std::cout << "3 - Галерея кораллов\n";
                printAnimals(oceanarium);
                std::cout << "Номер аквариума: ";
                std::cin >> tankId;
                std::cout << "Номер животного: ";
                std::cin >> animalId;
                Tank* tank = oceanarium.findTank(tankId);
                Animal* animal = oceanarium.findAnimal(animalId);
                oceanarium.moveAnimal(animalId, tankId);
                std::cout << animal->name() << " помещён в аквариум «"
                          << tank->name() << "».\n";
            } else if (choice == 3) {
                int tankId;
                int animalId;
                std::cout << "Доступные аквариумы:\n";
                std::cout << "1 - Главный риф\n";
                std::cout << "2 - Арена дельфинов\n";
                std::cout << "3 - Галерея кораллов\n";
                printAnimals(oceanarium);
                std::cout << "Номер аквариума: ";
                std::cin >> tankId;
                std::cout << "Номер животного: ";
                std::cin >> animalId;
                Tank* tank = oceanarium.findTank(tankId);
                Animal* animal = oceanarium.findAnimal(animalId);
                if (animal->tankId() != tankId) {
                    throw AnimalNotFoundException("Это животное не находится в выбранном аквариуме");
                }
                tank->removeAnimal(animalId);
                animal->assignTank(-1);
                std::cout << "Животное удалено из аквариума.\n";
            } else if (choice == 4) {
                int tankId;
                double portion;
                std::string time;
                std::cout << "Доступные аквариумы:\n";
                std::cout << "1 - Главный риф\n";
                std::cout << "2 - Арена дельфинов\n";
                std::cout << "3 - Галерея кораллов\n";
                std::cout << "Номер аквариума: ";
                std::cin >> tankId;
                std::cout << "Время кормления (чч:мм): ";
                std::cin >> time;
                std::cout << "Порция корма (кг): ";
                std::cin >> portion;
                FeedingSchedule schedule(static_cast<int>(oceanarium.scheduleCount() + 1),
                                         tankId, time, "морской корм", portion);
                oceanarium.addSchedule(schedule);
                std::cout << "Кормление №" << schedule.id() << " добавлено.\n";
            } else if (choice == 5) {
                int scheduleId;
                if (oceanarium.schedules().empty()) {
                    std::cout << "Расписание кормлений пусто.\n";
                    continue;
                }
                std::cout << "Расписание кормлений:\n";
                for (const FeedingSchedule& schedule : oceanarium.schedules()) {
                    Tank* tank = oceanarium.findTank(schedule.tankId());
                    std::cout << schedule.id() << " - " << tank->name() << ", "
                              << schedule.time() << ", "
                              << (schedule.completed() ? "завершено" : "ожидает") << "\n";
                }
                std::cout << "Номер кормления: ";
                std::cin >> scheduleId;
                oceanarium.completeSchedule(scheduleId);
                std::cout << "Кормление №" << scheduleId << " завершено.\n";
            } else if (choice == 6) {
                int animalId;
                printAnimals(oceanarium);
                std::cout << "Номер животного: ";
                std::cin >> animalId;
                Animal* animal = oceanarium.findAnimal(animalId);
                animal->markSick();
                std::cout << animal->name() << " теперь болен.\n";
            } else if (choice == 7) {
                int animalId;
                printAnimals(oceanarium);
                std::cout << "Номер животного: ";
                std::cin >> animalId;
                Animal* animal = oceanarium.findAnimal(animalId);
                animal->markHealthy();
                std::cout << animal->name() << " теперь здоров.\n";
            } else if (choice == 8) {
                int roleChoice;
                std::string name;
                std::cout << "1 - Аквариумист\n"
                          << "2 - Ветеринар\n"
                          << "3 - Биолог\n"
                          << "4 - Тренер\n"
                          << "5 - Кассир\n"
                          << "6 - Охранник\n"
                          << "7 - Техник\n"
                          << "8 - Экскурсовод\n"
                          << "9 - Другой специалист\n"
                          << "Выберите должность: ";
                std::cin >> roleChoice;
                std::cout << "Имя сотрудника: ";
                std::getline(std::cin >> std::ws, name);
                int id = static_cast<int>(oceanarium.employeeCount() + 1);
                std::unique_ptr<Employee> employee;
                switch (roleChoice) {
                    case 1: employee = std::make_unique<Aquarist>(id, name, 1); break;
                    case 2: employee = std::make_unique<Veterinarian>(id, name, 1); break;
                    case 3: employee = std::make_unique<Biologist>(id, name, 1); break;
                    case 4: employee = std::make_unique<Trainer>(id, name, 1); break;
                    case 5: employee = std::make_unique<Cashier>(id, name); break;
                    case 6: employee = std::make_unique<SecurityGuard>(id, name); break;
                    case 7: employee = std::make_unique<MaintenanceWorker>(id, name); break;
                    case 8: employee = std::make_unique<Guide>(id, name); break;
                    case 9: employee = std::make_unique<Employee>(
                        id, name, "специалист", 1000.0, 1); break;
                    default:
                        std::cout << "Неизвестная должность.\n";
                        continue;
                }
                oceanarium.addEmployee(employee.get());
                registeredEmployees.push_back(std::move(employee));
                std::cout << "Сотрудник «" << name << "» добавлен, номер "
                          << id << ".\n";
            } else if (choice == 9) {
                int tankId;
                std::cout << "Номер аквариума: ";
                std::cin >> tankId;
                Tank* tank = oceanarium.findTank(tankId);
                std::cout << "Параметры воды: "
                          << "температура=" << tank->water().temperature()
                          << ", pH=" << tank->water().ph()
                          << ", кислород=" << tank->water().oxygen()
                          << ". Норма: " << (tank->water().isHealthy() ? "да" : "нет") << "\n";
            } else if (choice == 10) {
                int visitors;
                std::cout << "Количество зрителей (1-" << dolphinShow.capacity() << "): ";
                std::cin >> visitors;
                if (visitors <= 0) {
                    throw OceanariumException("Количество зрителей должно быть положительным");
                }
                dolphinShow.perform(dolphin, static_cast<size_t>(visitors));
                std::cout << "Представление «" << dolphinShow.name() << "» проведено.\n"
                          << "Исполнитель: " << dolphin.name()
                          << "\nТема: " << dolphinShow.theme()
                          << "\nЗрителей: " << dolphinShow.lastAudience() << "/"
                          << dolphinShow.capacity()
                          << "\nДлительность: " << dolphinShow.durationMinutes() << " мин."
                          << "\nТрюков в программе: " << dolphinShow.trickCount()
                          << "\nВсего проведено: " << dolphinShow.performancesCount() << "\n";
            } else if (choice == 11) {
                int tankId;
                std::cout << "Номер аквариума: ";
                std::cin >> tankId;
                Tank* tank = oceanarium.findTank(tankId);
                const std::vector<Animal*> animals = oceanarium.animalsInTank(tankId);
                std::cout << "Аквариум «" << tank->name() << "»: "
                          << animals.size() << " животных:\n";
                if (animals.empty()) {
                    std::cout << "Животных в этом аквариуме пока нет.\n";
                }
                for (const Animal* animal : animals) {
                    std::cout << "[#" << animal->id() << "] " << animal->name()
                              << " (" << animal->species() << ", " << animal->health() << ")\n";
                }
            } else if (choice == 12) {
                int animalId;
                printAnimals(oceanarium);
                std::cout << "Номер больного животного: ";
                std::cin >> animalId;
                Animal* animal = oceanarium.findAnimal(animalId);
                veterinarian.treat(*animal);
                std::cout << "[#" << animal->id() << "] [ВЕТЕРИНАР] Лечение начато. Ответственный: "
                          << veterinarian.name() << ".\n";
            } else if (choice == 13) {
                int animalId;
                printAnimals(oceanarium);
                std::cout << "Номер животного на лечении: ";
                std::cin >> animalId;
                Animal* animal = oceanarium.findAnimal(animalId);
                animal->completeTreatment();
                std::cout << "[#" << animal->id() << "] [ВЕТЕРИНАР] Лечение завершено.\n";
            } else if (choice == 14) {
                if (dolphinShow.performancesCount() == 0) {
                    std::cout << "Представлений пока не проводили.\n";
                } else {
                    std::cout << "Проведено представлений: " << dolphinShow.performancesCount()
                              << "\nЗрителей на последнем: " << dolphinShow.lastAudience()
                              << "/" << dolphinShow.capacity() << "\n";
                }
            } else if (choice == 15) {
                printEmployees(oceanarium);
                std::cout << "Итого фонд оплаты труда: "
                          << oceanarium.monthlyPayroll() << " в месяц.\n";
            } else if (choice == 16) {
                int employeeId;
                double bonus;
                printEmployees(oceanarium);
                std::cout << "Номер сотрудника для премии: ";
                std::cin >> employeeId;
                Employee* employee = oceanarium.findEmployee(employeeId);
                std::cout << "Размер премии: ";
                if (!(std::cin >> bonus)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Введите числовую сумму премии.\n";
                    continue;
                }
                if (!std::isfinite(bonus) || bonus <= 0.0) {
                    std::cout << "Премия должна быть положительным числом.\n";
                    continue;
                }
                employee->grantBonus(bonus);
                std::cout << "Премия начислена сотруднику " << employee->name()
                          << ". Новая зарплата: " << employee->salary() << " в месяц.\n";
            } else if (choice == 17) {
                int action;
                if (!readInteger("1 - Создать карту, 2 - Список карт, 3 - Закрыть карту, 4 - Открыть карту: ",
                                 action)) continue;
                std::vector<MedicalRecord>& records = oceanarium.medicalRecords();
                if (action == 1) {
                    int animalId;
                    std::string diagnosis;
                    std::string treatment;
                    std::string date;
                    printAnimals(oceanarium);
                    if (!readInteger("Номер пациента: ", animalId)) continue;
                    Animal* animal = oceanarium.findAnimal(animalId);
                    if (!readLine("Диагноз: ", diagnosis)
                        || !readLine("Назначение: ", treatment)
                        || !readLine("Дата: ", date)) continue;
                    if (diagnosis.empty() || treatment.empty() || date.empty()) {
                        throw OceanariumException("Диагноз, назначение и дата обязательны");
                    }
                    MedicalRecord record(static_cast<int>(records.size() + 1), animalId, diagnosis);
                    record.prescribe(treatment);
                    record.setDate(date);
                    oceanarium.addMedicalRecord(record);
                    std::cout << "[#" << record.id() << "] Карта создана для "
                              << animal->name() << ".\n";
                } else if (action == 2) {
                    printMedicalRecords(oceanarium);
                } else if (action == 3 || action == 4) {
                    printMedicalRecords(oceanarium);
                    int recordId;
                    if (!readInteger("Номер медицинской карты: ", recordId)) continue;
                    auto found = std::find_if(records.begin(), records.end(),
                        [recordId](const MedicalRecord& record) { return record.id() == recordId; });
                    if (found == records.end()) {
                        throw MedicalRecordException("Медицинская карта не найдена");
                    }
                    if (action == 3) {
                        found->close();
                        std::cout << "[#" << recordId << "] Карта закрыта.\n";
                    } else {
                        found->reopen();
                        std::cout << "[#" << recordId << "] Карта открыта.\n";
                    }
                } else {
                    std::cout << "Неизвестное действие.\n";
                }
            } else if (choice == 18) {
                int action;
                if (!readInteger("1 - Проверить воду, 2 - Скорректировать pH, 3 - История анализов: ",
                                 action)) continue;
                if (action == 3) {
                    if (waterTests.empty()) {
                        std::cout << "Анализов воды пока нет.\n";
                    }
                    for (const WaterTest& test : waterTests) {
                        Tank* tank = oceanarium.findTank(test.tankId());
                        std::cout << "[#" << test.id() << "] " << tank->name()
                                  << ": pH=" << test.ph()
                                  << ", температура=" << test.temperature()
                                  << ", кислород=" << test.oxygen()
                                  << ", результат: "
                                  << (test.requiresRetest() ? "нужна повторная проверка" : "норма")
                                  << "\n";
                    }
                } else if (action == 1 || action == 2) {
                    std::cout << "Аквариумы: 1 - Главный риф, 2 - Арена дельфинов, "
                              << "3 - Галерея кораллов\n";
                    int tankId;
                    if (!readInteger("Номер аквариума: ", tankId)) continue;
                    Tank* tank = oceanarium.findTank(tankId);
                    if (action == 1) {
                        WaterTest test(static_cast<int>(waterTests.size() + 1), tankId,
                                       tank->water().temperature(), tank->water().ph(),
                                       tank->water().oxygen());
                        waterTests.push_back(test);
                        std::cout << "[#" << test.id() << "] Анализ воды в аквариуме «"
                                  << tank->name() << "»: "
                                  << (test.requiresRetest() ? "нужна повторная проверка" : "норма")
                                  << ".\n";
                    } else {
                        double ph;
                        if (!readNumber("Новое значение pH (7-9): ", ph)) continue;
                        tank->mutableWater().correctPh(ph);
                        std::cout << "pH скорректирован до " << tank->water().ph()
                                  << ". Общее состояние воды: "
                                  << (tank->water().isHealthy() ? "норма" : "требует обслуживания")
                                  << ".\n";
                    }
                } else {
                    std::cout << "Неизвестное действие.\n";
                }
            } else if (choice == 19) {
                int action;
                if (!readInteger("1 - Списать запас, 2 - Пополнить запас: ", action)) continue;
                if (action != 1 && action != 2) {
                    std::cout << "Неизвестное действие.\n";
                    continue;
                }
                printSupplies(supplies);
                int supplyId;
                double amount;
                if (!readInteger("Номер запаса: ", supplyId)
                    || !readNumber("Количество: ", amount)) continue;
                if (amount <= 0.0) {
                    std::cout << "Количество должно быть положительным.\n";
                    continue;
                }
                Supply* supply = findSupply(supplies, supplyId);
                if (action == 1) {
                    supply->consume(amount);
                    std::cout << "[#" << supplyId << "] Остаток: "
                              << supply->quantity() << " " << supply->unit() << ".\n";
                } else {
                    const double cost = supply->restockCost(amount);
                    oceanarium.spend(cost);
                    supply->refill(amount);
                    std::cout << "[#" << supplyId << "] Запас пополнен за " << cost
                              << ". Остаток: " << supply->quantity()
                              << " " << supply->unit() << ".\n";
                }
            } else if (choice == 20) {
                if (oceanarium.schedules().empty()) {
                    std::cout << "Расписание кормлений пусто.\n";
                    continue;
                }
                for (const FeedingSchedule& schedule : oceanarium.schedules()) {
                    Tank* tank = oceanarium.findTank(schedule.tankId());
                    std::cout << "[#" << schedule.id() << "] " << tank->name()
                              << ", " << schedule.time() << ", "
                              << (schedule.completed() ? "завершено" : "ожидает") << "\n";
                }
                int scheduleId;
                std::string time;
                if (!readInteger("Номер кормления: ", scheduleId)
                    || !readLine("Новое время (чч:мм): ", time)) continue;
                FeedingSchedule& schedule = oceanarium.findSchedule(scheduleId);
                for (const FeedingSchedule& other : oceanarium.schedules()) {
                    if (other.id() != scheduleId && other.tankId() == schedule.tankId()
                        && other.time() == time) {
                        throw ScheduleConflictException("На это время уже назначено кормление");
                    }
                }
                schedule.reschedule(time);
                std::cout << "[#" << scheduleId << "] Кормление перенесено на "
                          << schedule.time() << ".\n";
            } else if (choice == 21) {
                printEmployees(oceanarium);
                int employeeId;
                int action;
                if (!readInteger("Номер сотрудника: ", employeeId)
                    || !readInteger("1 - Начать смену, 2 - Завершить, 3 - Рабочая задача: ",
                                    action)) continue;
                Employee* employee = oceanarium.findEmployee(employeeId);
                if (action == 1) {
                    employee->startShift();
                    std::cout << "Смена сотрудника " << employee->name() << " начата.\n";
                } else if (action == 2) {
                    employee->endShift();
                    std::cout << "Смена сотрудника " << employee->name() << " завершена.\n";
                } else if (action == 3) {
                    runEmployeeTask(*employee, oceanarium, supplies);
                } else {
                    std::cout << "Неизвестное действие.\n";
                }
            } else if (choice == 22) {
                runAnimalBehavior(oceanarium);
            } else {
                std::cout << "Неизвестная команда.\n";
            }
        } catch (const OceanariumException& error) {
            std::cout << "Ошибка операции: " << error.what() << "\n";
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка операции: " << error.what() << "\n";
        }
    }
    return 0;
}
