#include "domain.hpp"
#include <cmath>
#include <iostream>

using namespace oceanarium;

static int failures = 0;

void checkTrue(bool condition, const char* description, int line) {
    if (!condition) {
        std::cerr << "ОШИБКА, строка " << line << ": " << description << "\n";
        ++failures;
    }
}

template<typename ExceptionType, typename Action>
void checkThrow(Action action, int line) {
    bool thrown = false;
    try {
        action();
    } catch (const ExceptionType&) {
        thrown = true;
    }
    if (!thrown) {
        std::cerr << "ОШИБКА, строка " << line
                  << ": ожидаемое исключение не выброшено\n";
        ++failures;
    }
}

void testRemainingDomainTypes() {
    Identifiable record(50, "Объект");
    record.setDescription("Описание");
    checkTrue(record.description() == "Описание", "описание объекта сохраняется", __LINE__);
    record.deactivate();
    checkTrue(!record.active(), "объект деактивируется", __LINE__);
    record.activate();

    Location location("Зал", 2, 15);
    checkTrue(location.zone() == "Зал" && location.floor() == 2
              && location.room() == 15 && location.text() == "Зал 2-15",
              "местоположение формируется корректно", __LINE__);

    WaterParameters water(24.0, 34.0, 8.1, 7.5, 4.0);
    checkTrue(water.temperature() == 24.0 && water.salinity() == 34.0
              && water.ph() == 8.1 && water.oxygen() == 7.5 && water.nitrate() == 4.0,
              "параметры воды доступны", __LINE__);
    water.setSalinity(33.0);
    water.setPh(8.0);
    checkTrue(water.salinity() == 33.0 && water.ph() == 8.0,
              "параметры воды обновляются", __LINE__);

    Clownfish fish(50, "Рыба", 1, 0.3);
    checkTrue(fish.species() == "рыба-клоун" && fish.weight() == 0.3
              && fish.length() == 10.0 && fish.sex() == "неизвестен"
              && fish.diet() == "планктон" && fish.swimSpeed() == 20.0
              && !fish.reefDweller(),
              "характеристики рыбы доступны", __LINE__);
    fish.setReefDweller(true);
    fish.setScaleColor("оранжевый");
    checkTrue(fish.reefDweller(), "рыба назначается обитателем рифа", __LINE__);
    fish.assignTank(3);
    fish.markInTreatment();
    fish.gainWeight(0.1);
    fish.grow(1.0);
    checkTrue(fish.tankId() == 3 && fish.health() == "на лечении"
              && fish.weight() == 0.4 && fish.length() == 11.0 && !fish.isAdult(),
              "состояние и рост животного обновляются", __LINE__);

    Shark shark(51, "Акула", 5, 50.0, 100.0);
    Ray ray(52, "Скат", 4, 20.0, 60.0);
    Seahorse seahorse(53, "Конёк", 2, 0.2);
    Pufferfish pufferfish(54, "Фугу", 3, 1.0);
    Tuna tuna(55, "Тунец", 4, 10.0);
    CoralFish coralFish(56, "Коралловая рыба", 2, 0.5);
    checkTrue(shark.biteForce() > 0.0 && shark.dangerous() && shark.teethCount() > 0,
              "характеристики акулы инициализируются", __LINE__);
    checkTrue(ray.species() == "скат" && seahorse.species() == "морской конёк"
              && pufferfish.species() == "рыба-фугу" && tuna.species() == "тунец"
              && coralFish.species() == "коралловая рыба",
              "специализированные виды рыб создаются", __LINE__);

    Dolphin dolphin(57, "Дельфин", 8, 100.0);
    Whale whale(58, "Кит", 20, 1000.0);
    Seal seal(59, "Тюлень", 6, 70.0);
    Otter otter(60, "Выдра", 3, 15.0);
    checkTrue(dolphin.diveDepth() == 100.0 && dolphin.diveTime() == 20
              && !dolphin.echolocation() && dolphin.callPattern() == "неизвестно"
              && whale.species() == "кит" && seal.species() == "тюлень"
              && otter.species() == "выдра",
              "морские млекопитающие создаются", __LINE__);
    Penguin penguin(61, "Пингвин", 5, 20.0);
    Reptile reptile(62, "Рептилия", "ящерица", 4, 3.0, 40.0);
    Turtle turtle(63, "Черепаха", 20, 80.0);
    SeaSnake seaSnake(64, "Морская змея", 6, 4.0);
    Crocodile crocodile(65, "Крокодил", 12, 300.0);
    Invertebrate invertebrate(66, "Беспозвоночное", "морская звезда", 3, 1.0, 20.0);
    Octopus octopus(67, "Осьминог", 4, 5.0);
    Jellyfish jellyfish(68, "Медуза", 1, 0.5);
    Lobster lobster(69, "Омар", 8, 3.0);
    Squid squid(70, "Кальмар", 2, 2.0);
    checkTrue(penguin.species() == "пингвин" && reptile.species() == "ящерица"
              && turtle.species() == "черепаха" && seaSnake.species() == "морская змея"
              && crocodile.species() == "крокодил"
              && invertebrate.species() == "морская звезда"
              && octopus.species() == "осьминог" && jellyfish.species() == "медуза"
              && lobster.species() == "омар" && squid.species() == "кальмар",
              "прочие группы морских животных создаются", __LINE__);

    Tank plainTank(70, "Обычный", 500.0, 20.0, 12.0, 8.0, 2,
                   location, water);
    ShowTank showTank(71, "Шоу", 1000.0, 20, location, water);
    QuarantineTank quarantineTank(72, "Карантин", 50.0, location, water);
    NurseryTank nurseryTank(73, "Мальки", 60.0, location, water);
    ReefTank reefTank(74, "Риф", 300.0, location, water);
    OpenOceanTank openOceanTank(75, "Океан", 3000.0, location, water);
    checkTrue(plainTank.volume() == 500.0 && plainTank.length() == 20.0
              && plainTank.width() == 12.0 && plainTank.depth() == 8.0
              && plainTank.capacity() == 2 && plainTank.location().text() == "Зал 2-15"
              && plainTank.water().isHealthy() && plainTank.hasCapacity()
              && !plainTank.containsAnimal(123),
              "характеристики аквариума и свободное место доступны", __LINE__);
    plainTank.mutableWater().setTemperature(25.0);
    checkTrue(plainTank.water().temperature() == 25.0,
              "параметры воды аквариума изменяются", __LINE__);

    Aquarist aquarist(76, "Аквариумист", 4);
    Veterinarian veterinarian(77, "Ветеринар", 5);
    Biologist biologist(78, "Биолог", 6);
    Trainer trainer(79, "Тренер", 3);
    Cashier cashier(80, "Кассир");
    SecurityGuard guard(81, "Охранник");
    MaintenanceWorker maintenance(82, "Техник");
    Guide guide(83, "Гид");
    checkTrue(aquarist.role() == "аквариумист" && veterinarian.role() == "ветеринар"
              && biologist.role() == "биолог" && trainer.role() == "тренер"
              && cashier.role() == "кассир" && guard.role() == "охранник"
              && maintenance.role() == "техник" && guide.role() == "экскурсовод",
              "специализации сотрудников назначаются", __LINE__);
    aquarist.setPhone("+1000000");
    aquarist.startShift();
    checkTrue(aquarist.phone() == "+1000000" && aquarist.onDuty()
              && aquarist.salary() > 0 && aquarist.experience() == 4,
              "сотрудник начинает смену и хранит контакты", __LINE__);
    aquarist.endShift();

    MedicalRecord medicalRecord(84, 50, "простуда");
    medicalRecord.prescribe("лечение");
    medicalRecord.setDate("2026-12-11");
    medicalRecord.close();
    checkTrue(medicalRecord.animalId() == 50 && medicalRecord.diagnosis() == "простуда"
              && medicalRecord.treatment() == "лечение"
              && medicalRecord.date() == "2026-12-11" && medicalRecord.closed(),
              "медицинская запись хранит назначение и закрывается", __LINE__);

    WaterTest goodWaterTest(85, 70, 24.0, 8.0, 7.0);
    WaterTest badWaterTest(86, 70, 24.0, 9.0, 4.0);
    checkTrue(goodWaterTest.passed() && goodWaterTest.tankId() == 70
              && goodWaterTest.temperature() == 24.0 && goodWaterTest.ph() == 8.0
              && goodWaterTest.oxygen() == 7.0 && !badWaterTest.passed(),
              "анализ воды оценивает pH", __LINE__);

    CleaningSupply cleaner(87, "Очиститель");
    Medicine medicine(88, "Лекарство");
    checkTrue(cleaner.unit() == "л" && medicine.unit() == "доза",
              "специализированные запасы создаются", __LINE__);
    Supply lowSupply(89, "Мало", "шт", 5.0, 1.0);
    checkTrue(lowSupply.low() && lowSupply.price() == 1.0
              && lowSupply.minimum() == 10.0,
              "система предупреждает о низком запасе", __LINE__);
    checkThrow<SupplyNotFoundException>([&] {
        lowSupply.consume(10.0);
    }, __LINE__);

    ChildTicket childTicket(90, "2026-12-11", 10);
    FamilyTicket familyTicket(91, "2026-12-11");
    AnnualPass annualPass(92, "2026-12-11");
    checkTrue(childTicket.type() == "детский" && childTicket.price() == 12.0
              && childTicket.visitDate() == "2026-12-11"
              && familyTicket.type() == "семейный" && annualPass.type() == "годовой",
              "разновидности билетов создаются с правильным типом", __LINE__);

    FeedingShow feedingShow(93, "14:00");
    checkTrue(feedingShow.theme() == "Рацион морских животных"
              && feedingShow.time() == "14:00" && feedingShow.durationMinutes() == 20
              && feedingShow.capacity() == 150 && !feedingShow.running(),
              "параметры шоу доступны", __LINE__);
    feedingShow.start();
    feedingShow.stop();

    AquariumSystem fullSystem(94, "Полная система", 1000.0);
    fullSystem.addTank(&plainTank);
    fullSystem.addAnimal(&fish);
    fullSystem.addEmployee(&aquarist);
    fullSystem.addShow(&feedingShow);
    fullSystem.addMedicalRecord(medicalRecord);
    fullSystem.addTicket(childTicket);
    fullSystem.replenishBudget(100.0);
    checkTrue(fullSystem.tankCount() == 1 && fullSystem.animalCount() == 1
              && fullSystem.employeeCount() == 1 && fullSystem.ticketCount() == 1
              && fullSystem.budget() == 1100.0,
              "система хранит основные объекты и бюджет", __LINE__);

    checkThrow<OceanariumException>([] { throw OceanariumException("base"); }, __LINE__);
    checkThrow<TankNotFoundException>([] { throw TankNotFoundException("tank"); }, __LINE__);
    checkThrow<AnimalNotFoundException>([] { throw AnimalNotFoundException("animal"); }, __LINE__);
    checkThrow<AnimalAlreadyInTankException>([] {
        throw AnimalAlreadyInTankException("duplicate");
    }, __LINE__);
    checkThrow<InvalidAnimalDataException>([] {
        throw InvalidAnimalDataException("data");
    }, __LINE__);
    checkThrow<TankOvercapacityException>([] {
        throw TankOvercapacityException("capacity");
    }, __LINE__);
    checkThrow<WaterParametersException>([] {
        throw WaterParametersException("water");
    }, __LINE__);
    checkThrow<MedicalRecordException>([] {
        throw MedicalRecordException("medical");
    }, __LINE__);
    checkThrow<EmployeeNotFoundException>([] {
        throw EmployeeNotFoundException("employee");
    }, __LINE__);
    checkThrow<InsufficientBudgetException>([] {
        throw InsufficientBudgetException("budget");
    }, __LINE__);
    checkThrow<ScheduleConflictException>([] {
        throw ScheduleConflictException("schedule");
    }, __LINE__);
}

int main() {
    WaterParameters water(24.0, 34.0, 8.1, 7.5, 4.0);
    checkTrue(water.isHealthy(), "вода должна быть здоровой", __LINE__);
    water.setTemperature(40.0);
    checkTrue(!water.isHealthy(), "перегретая вода должна быть нездоровой", __LINE__);

    Clownfish fish(1, "Клоун рыба №1", 3, 0.2);
    checkTrue(fish.age() == 3, "возраст рыбы не изменён", __LINE__);
    fish.markSick();
    checkTrue(fish.health() == "болен", "рыба должна быть больна", __LINE__);
    fish.markHealthy();
    checkTrue(fish.health() == "здоров", "рыба должна быть здоровой", __LINE__);
    fish.celebrateBirthday();
    checkTrue(fish.age() == 4, "день рождения должен увеличить возраст", __LINE__);
    checkThrow<InvalidAnimalDataException>([] {
        Clownfish fish(1, "Плохой", -1, 0.2);
    }, __LINE__);
    checkThrow<InvalidAnimalDataException>([] {
        Clownfish fish(1, "Плохой", 1, 0.0);
    }, __LINE__);

    Tank tank(1, "Аквариум", 100.0, 10.0, 5.0, 3.0, 1,
              Location("Главный зал", 1, 1),
              WaterParameters(24.0, 34.0, 8.1, 7.5, 4.0));
    tank.addAnimal(10);
    checkTrue(tank.animalCount() == 1, "животное должно быть добавлено", __LINE__);
    checkThrow<TankOvercapacityException>([&] {
        tank.addAnimal(11);
    }, __LINE__);
    tank.removeAnimal(10);
    checkTrue(tank.animalCount() == 0, "животное должно быть удалено", __LINE__);
    checkThrow<AnimalNotFoundException>([&] {
        tank.removeAnimal(99);
    }, __LINE__);

    AquariumSystem system(1, "Мир океана", 1000.0);
    Tank systemTank(1, "Аквариум", 100.0, 10.0, 5.0, 3.0, 5,
                    Location("Главный зал", 1, 1),
                    WaterParameters(24.0, 34.0, 8.1, 7.5, 4.0));
    Shark shark(2, "Акула №1", 8, 400.0, 300.0);
    Aquarist employee(3, "Анна", 7);
    system.addTank(&systemTank);
    system.addAnimal(&shark);
    system.addEmployee(&employee);
    checkTrue(system.findTank(1) == &systemTank, "аквариум должен быть найден", __LINE__);
    checkTrue(system.findAnimal(2) == &shark, "животное должно быть найдено", __LINE__);
    checkTrue(system.findEmployee(3) == &employee, "сотрудник должен быть найден", __LINE__);
    checkThrow<TankNotFoundException>([&] {
        system.findTank(99);
    }, __LINE__);
    system.spend(300.0);
    checkTrue(std::fabs(system.budget() - 700.0) < 0.001,
              "бюджет должен уменьшиться", __LINE__);
    checkThrow<InsufficientBudgetException>([&] {
        system.spend(800.0);
    }, __LINE__);

    FeedingSchedule schedule(1, 1, "09:00", "рыба", 2.5);
    checkTrue(!schedule.completed(), "кормление не должно быть завершено", __LINE__);
    checkThrow<FeedingScheduleException>([] {
        FeedingSchedule schedule(2, 1, "10:00", "рыба", -1.0);
    }, __LINE__);
    system.addSchedule(schedule);
    checkThrow<ScheduleConflictException>([&] {
        system.addSchedule(FeedingSchedule(2, 1, "09:00", "рыба", 1.0));
    }, __LINE__);
    system.completeSchedule(1);
    checkTrue(system.findSchedule(1).completed(),
              "система должна сохранить завершение кормления", __LINE__);
    checkThrow<FeedingScheduleException>([&] {
        system.completeSchedule(1);
    }, __LINE__);
    checkThrow<FeedingScheduleException>([&] {
        system.completeSchedule(99);
    }, __LINE__);

    Shark movingShark(4, "Акула №2", 5, 200.0, 150.0);
    Shark residentShark(5, "Акула №3", 3, 100.0, 80.0);
    Tank sourceTank(2, "Исходный", 100.0, 10.0, 5.0, 3.0, 2,
                    Location("Зал", 1, 2),
                    WaterParameters(24.0, 34.0, 8.1, 7.5, 4.0));
    Tank fullTank(3, "Заполненный", 100.0, 10.0, 5.0, 3.0, 1,
                  Location("Зал", 1, 3),
                  WaterParameters(24.0, 34.0, 8.1, 7.5, 4.0));
    system.addTank(&sourceTank);
    system.addTank(&fullTank);
    system.addAnimal(&movingShark);
    system.addAnimal(&residentShark);
    sourceTank.addAnimal(movingShark.id());
    fullTank.addAnimal(residentShark.id());
    movingShark.assignTank(sourceTank.id());
    residentShark.assignTank(fullTank.id());
    system.moveAnimal(movingShark.id(), sourceTank.id());
    checkTrue(sourceTank.animalCount() == 1,
              "повторное помещение не должно создавать дубликат", __LINE__);
    checkThrow<TankOvercapacityException>([&] {
        system.moveAnimal(movingShark.id(), fullTank.id());
    }, __LINE__);
    checkTrue(movingShark.tankId() == sourceTank.id()
              && sourceTank.containsAnimal(movingShark.id()),
              "при ошибке переноса животное должно остаться в прежнем аквариуме", __LINE__);
    Tank availableTank(4, "Свободный", 100.0, 10.0, 5.0, 3.0, 2,
                       Location("Зал", 1, 4),
                       WaterParameters(24.0, 34.0, 8.1, 7.5, 4.0));
    system.addTank(&availableTank);
    system.moveAnimal(movingShark.id(), availableTank.id());
    checkTrue(movingShark.tankId() == availableTank.id()
              && availableTank.containsAnimal(movingShark.id())
              && !sourceTank.containsAnimal(movingShark.id()),
              "успешный перенос должен обновить оба аквариума", __LINE__);

    FishFood food(1, "Корм");
    food.consume(10.0);
    checkTrue(std::fabs(food.quantity() - 90.0) < 0.001,
              "количество кормов должно уменьшиться", __LINE__);
    food.refill(20.0);
    checkTrue(std::fabs(food.quantity() - 110.0) < 0.001,
              "количество кормов должно увеличиться", __LINE__);

    AdultTicket ticket(1, "2026-12-11");
    ticket.use();
    checkTrue(ticket.used(), "билет должен быть использован", __LINE__);
    checkThrow<TicketNotFoundException>([&] {
        ticket.use();
    }, __LINE__);

    DolphinShow show(1, "12:30");
    checkTrue(!show.running(), "представление не должно быть запущено", __LINE__);
    show.start();
    checkTrue(show.running(), "представление должно быть запущено", __LINE__);
    show.stop();
    checkTrue(!show.running(), "представление должно быть остановлено", __LINE__);

    testRemainingDomainTypes();

    if (failures != 0) {
        std::cerr << "Не пройдено тестов: " << failures << "\n";
        return 1;
    }
    std::cout << "Все тесты океанариума пройдены\n";
    return 0;
}
