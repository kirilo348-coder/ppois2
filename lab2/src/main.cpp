#include "domain.hpp"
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
        << "10. Продать билет\n"
        << "11. Начать представление\n"
        << "12. Показать содержимое аквариума\n"
        << "0. Выход\n"
        << "Выберите действие: ";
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
    Turtle turtle(4, "Черепаха №1", 25, 80.0);
    nemo.assignTank(1);
    shark.assignTank(1);
    dolphin.assignTank(2);
    turtle.assignTank(3);
    oceanarium.addAnimal(&nemo);
    oceanarium.addAnimal(&shark);
    oceanarium.addAnimal(&dolphin);
    oceanarium.addAnimal(&turtle);
    mainTank.addAnimal(1);
    mainTank.addAnimal(2);
    showTank.addAnimal(3);
    reefTank.addAnimal(4);

    Aquarist aquarist(1, "Анна", 7);
    Veterinarian veterinarian(2, "Иван", 10);
    aquarist.startShift();
    veterinarian.startShift();
    oceanarium.addEmployee(&aquarist);
    oceanarium.addEmployee(&veterinarian);
    std::vector<std::unique_ptr<Employee>> registeredEmployees;

    DolphinShow dolphinShow(1, "12:30");
    oceanarium.addShow(&dolphinShow);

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
                std::cout << "До свидания.\n";
                break;
            }
            if (choice == 1) {
                std::cout << "Океанариум: " << oceanarium.name()
                          << "\nБюджет: " << oceanarium.budget()
                          << "\nАквариумы: " << oceanarium.tankCount()
                          << "\nЖивотные: " << oceanarium.animalCount()
                          << "\nСотрудники: " << oceanarium.employeeCount() << "\n";
            } else if (choice == 2) {
                int tankId;
                int animalId;
                std::cout << "Доступные аквариумы:\n";
                std::cout << "1 - Главный риф\n";
                std::cout << "2 - Арена дельфинов\n";
                std::cout << "3 - Галерея кораллов\n";
                std::cout << "Доступные животные:\n";
                std::cout << "1 - Рыба-клоун\n";
                std::cout << "2 - Акула\n";
                std::cout << "3 - Дельфин\n";
                std::cout << "4 - Черепаха\n";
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
                std::cout << "Доступные животные:\n";
                std::cout << "1 - Рыба-клоун\n";
                std::cout << "2 - Акула\n";
                std::cout << "3 - Дельфин\n";
                std::cout << "4 - Черепаха\n";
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
                std::cout << "Номер животного: ";
                std::cin >> animalId;
                oceanarium.findAnimal(animalId)->markSick();
                std::cout << "Статус животного: болен.\n";
            } else if (choice == 7) {
                int animalId;
                std::cout << "Номер животного: ";
                std::cin >> animalId;
                oceanarium.findAnimal(animalId)->markHealthy();
                std::cout << "Статус животного: здоров.\n";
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
                AdultTicket ticket(static_cast<int>(oceanarium.ticketCount() + 1), "2026-12-11");
                oceanarium.addTicket(ticket);
                oceanarium.replenishBudget(ticket.price());
                std::cout << "Билет продан.\n";
            } else if (choice == 11) {
                dolphinShow.start();
                std::cout << "Представление дельфинов началось.\n";
            } else if (choice == 12) {
                int tankId;
                std::cout << "Номер аквариума: ";
                std::cin >> tankId;
                Tank* tank = oceanarium.findTank(tankId);
                std::cout << "Аквариум «" << tank->name() << "»: "
                          << tank->animalCount() << " животных.\n";
            } else {
                std::cout << "Неизвестная команда.\n";
            }
        } catch (const OceanariumException& error) {
            std::cout << "Ошибка операции: " << error.what() << "\n";
        }
    }
    return 0;
}
