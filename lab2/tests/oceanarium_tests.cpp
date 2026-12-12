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

void testExpandedDomainBehaviors() {
    WaterParameters healthyWater(24.0, 34.0, 8.1, 7.5, 4.0);
    checkTrue(!healthyWater.needsWaterChange() && !healthyWater.needsAeration(),
              "нормальная вода не требует подмены или аэрации", __LINE__);
    healthyWater.correctPh(8.0);
    checkTrue(healthyWater.ph() == 8.0, "коррекция pH обновляет параметр", __LINE__);
    checkThrow<WaterParametersException>([&] { healthyWater.correctPh(9.5); }, __LINE__);
    WaterParameters poorWater(24.0, 45.0, 9.0, 4.0, 25.0);
    checkTrue(poorWater.needsWaterChange() && poorWater.needsAeration()
              && !poorWater.isHealthy(),
              "отклонения солёности, нитратов и кислорода требуют обслуживания", __LINE__);

    Clownfish clownfish(1, "Немо", 3, 0.4);
    clownfish.markSick();
    checkTrue(clownfish.requiresTreatment(), "больному животному требуется лечение", __LINE__);
    clownfish.beginTreatment();
    checkTrue(clownfish.health() == "на лечении", "лечение меняет состояние животного", __LINE__);
    clownfish.completeTreatment();
    checkTrue(clownfish.health() == "здоров", "завершение лечения восстанавливает здоровье", __LINE__);
    checkThrow<MedicalRecordException>([&] { clownfish.completeTreatment(); }, __LINE__);
    clownfish.loseWeight(0.1);
    checkTrue(std::fabs(clownfish.weight() - 0.3) < 0.001
              && clownfish.bodyConditionIndex() > 0.0,
              "контроль веса сохраняет положительную массу", __LINE__);
    checkThrow<InvalidAnimalDataException>([&] { clownfish.loseWeight(1.0); }, __LINE__);
    checkTrue(!clownfish.isFastSwimmer() && !clownfish.canLiveInReef(),
              "обычная рыба не считается быстрой обитательницей рифа", __LINE__);
    clownfish.setReefDweller(true);
    clownfish.changeDiet("рачки");
    checkTrue(clownfish.canLiveInReef() && clownfish.diet() == "рачки",
              "параметры среды и рацион рыбы можно изменить", __LINE__);
    checkThrow<InvalidAnimalDataException>([&] { clownfish.changeDiet(""); }, __LINE__);

    Shark shark(2, "Акула", 8, 400.0, 300.0);
    Ray ray(3, "Скат", 5, 20.0, 100.0);
    checkTrue(shark.requiresSecureTank() && shark.threatScore() > 0.0
              && ray.canDefendItself() && ray.requiredViewingDistance() > 0.0,
              "опасные виды требуют условий безопасности", __LINE__);
    checkTrue(clownfish.needsAnemonePartner(), "рыба-клоун без актинии нуждается в партнёре", __LINE__);
    clownfish.setAnemoneSpecies("актиния");
    checkTrue(clownfish.anemoneSpecies() == "актиния" && !clownfish.needsAnemonePartner(),
              "связь рыбы-клоуна с актинией учитывается", __LINE__);

    Seahorse seahorse(4, "Конёк", 2, 0.2);
    seahorse.changeCamouflage("зелёный");
    checkTrue(seahorse.canGripPlants() && seahorse.camouflageColor() == "зелёный",
              "морской конёк закрепляется и меняет маскировку", __LINE__);
    Pufferfish pufferfish(5, "Фугу", 3, 1.0);
    pufferfish.inflate();
    checkTrue(pufferfish.defensiveVolume() > 0.0, "раздувание увеличивает защитный объём", __LINE__);
    pufferfish.deflate();
    checkTrue(pufferfish.defensiveVolume() == 0.0, "сдувание возвращает обычный объём", __LINE__);
    Tuna tuna(6, "Тунец", 4, 10.0);
    tuna.recordMigration(120.0);
    checkTrue(tuna.migrationDistance() == 120.0 && tuna.sprintSpeed() > tuna.swimSpeed(),
              "миграция и ускорение тунца учитываются", __LINE__);
    checkThrow<InvalidAnimalDataException>([&] { tuna.recordMigration(-1.0); }, __LINE__);
    CoralFish coralFish(7, "Коралловая рыба", 2, 0.5);
    checkTrue(coralFish.canLiveAtDepth(10.0) && coralFish.defendsTerritory(),
              "коралловая рыба учитывает глубину и территорию", __LINE__);

    Dolphin dolphin(8, "Дельфин", 8, 100.0);
    checkTrue(dolphin.canDiveTo(80.0) && dolphin.canStayUnderwater(15),
              "дельфин укладывается в параметры погружения", __LINE__);
    dolphin.train();
    checkTrue(dolphin.readyForShow(), "обученный дельфин готов к представлению", __LINE__);
    Whale whale(9, "Кит", 20, 1000.0);
    checkTrue(whale.canFilterWater() && whale.filterCapacity() > 0.0,
              "кит использует китовый ус для фильтрации", __LINE__);
    Seal seal(10, "Тюлень", 6, 70.0);
    seal.haulOut();
    checkTrue(seal.onIce() && seal.canDetectPrey(), "тюлень выходит на лёд и обнаруживает добычу", __LINE__);
    seal.returnToWater();
    checkTrue(!seal.onIce(), "тюлень возвращается в воду", __LINE__);
    Otter otter(11, "Выдра", 3, 15.0);
    Penguin penguin(12, "Пингвин", 5, 20.0);
    Reptile reptile(13, "Рептилия", "ящерица", 4, 3.0, 40.0);
    checkTrue(otter.canUseTools() && otter.maximumFloatMinutes() > 0.0
              && penguin.canSwimAtDepth(40) && penguin.swimmingSpeed() > 0.0
              && reptile.needsBasking(20.0) && reptile.canBaskAt(28.0),
              "поведение выдры, пингвина и рептилии зависит от их среды", __LINE__);
    Turtle turtle(14, "Черепаха", 20, 80.0);
    turtle.layEggs(5);
    checkTrue(turtle.eggCount() == 105 && turtle.needsProtection(),
              "размножение и охрана редкой черепахи учитываются", __LINE__);
    checkThrow<InvalidAnimalDataException>([&] { turtle.layEggs(0); }, __LINE__);
    SeaSnake seaSnake(15, "Морская змея", 6, 4.0);
    Crocodile crocodile(16, "Крокодил", 12, 300.0);
    Invertebrate invertebrate(17, "Беспозвоночное", "морская звезда", 3, 1.0, 20.0);
    Jellyfish jellyfish(18, "Медуза", 1, 0.5);
    checkTrue(seaSnake.isVenomous() && seaSnake.canLiveInMarineHabitat()
              && crocodile.canAmbush() && crocodile.huntingPower() > 0.0
              && invertebrate.needsSoftSubstrate() && invertebrate.isRadiallySymmetric()
              && jellyfish.canSting() && jellyfish.isVisibleInDarkness(),
              "особые свойства морских видов доступны для проверки", __LINE__);
    Octopus octopus(19, "Осьминог", 4, 5.0);
    checkTrue(octopus.releaseInk() && !octopus.releaseInk(),
              "осьминог расходует запас чернил только один раз", __LINE__);
    octopus.replenishInk();
    checkTrue(octopus.releaseInk() && octopus.canSolvePuzzle(0.9),
              "осьминог восстанавливает чернила и решает посильную задачу", __LINE__);
    Lobster lobster(20, "Омар", 8, 3.0);
    lobster.beginMoulting();
    checkTrue(lobster.isMoulting(), "линька омара начинается", __LINE__);
    lobster.finishMoulting();
    checkTrue(!lobster.isMoulting(), "линька омара завершается", __LINE__);
    Squid squid(21, "Кальмар", 2, 2.0);
    checkTrue(squid.canUseJetPropulsion() && squid.escapeDistance(2.0) == 50.0,
              "кальмар рассчитывает дистанцию реактивного спасения", __LINE__);

    Tank tank(30, "Основной", 300.0, 10.0, 8.0, 4.0, 3,
              Location("Зал", 1, 1), healthyWater);
    checkThrow<std::invalid_argument>([&] {
        Tank invalidTank(29, "Без вместимости", 300.0, 10.0, 8.0, 4.0, 0,
                         Location("Зал", 1, 0), healthyWater);
    }, __LINE__);
    checkTrue(tank.freeCapacity() == 3 && tank.occupancyRate() == 0.0
              && tank.volumePerAnimal() == 0.0 && tank.canAddBatch(2),
              "свободная вместимость аквариума рассчитывается", __LINE__);
    tank.addAnimals({1, 2});
    checkTrue(tank.freeCapacity() == 1 && tank.occupancyRate() > 0.6
              && tank.volumePerAnimal() == 150.0 && !tank.canAddBatch(2),
              "групповое заселение обновляет заполненность", __LINE__);
    Tank duplicateTank(36, "Для проверки группы", 300.0, 10.0, 8.0, 4.0, 4,
                       Location("Зал", 1, 7), healthyWater);
    checkThrow<AnimalAlreadyInTankException>([&] { duplicateTank.addAnimals({3, 3}); }, __LINE__);
    ShowTank showTank(31, "Арена", 1000.0, 200, Location("Зал", 1, 2), healthyWater);
    QuarantineTank quarantine(32, "Карантин", 50.0, Location("Зал", 1, 3), healthyWater);
    NurseryTank nursery(33, "Мальки", 60.0, Location("Зал", 1, 4), healthyWater);
    ReefTank reef(34, "Риф", 300.0, Location("Зал", 1, 5), healthyWater);
    OpenOceanTank openOcean(35, "Океан", 3000.0, Location("Зал", 1, 6), healthyWater);
    checkTrue(showTank.canHostVisitors(150) && showTank.showDurationHours() == 0.5
              && quarantine.isolationComplete(14) && quarantine.requiresSpecialFiltration()
              && quarantine.requiresUvTreatment() && nursery.canHouseJuvenile(1)
              && nursery.isAtJuvenileCapacity(20) && nursery.dailyFeedings() == 6
              && reef.supportsCoralGrowth() && reef.coralCoveragePercent() == 70.0
              && openOcean.supportsDeepWaterSpecies() && openOcean.hasFastCurrent()
              && openOcean.viewingPanelCount() == 8,
              "специализированные аквариумы проверяют свои условия", __LINE__);

    Employee employee(40, "Сотрудник", "биолог", 1000.0, 4);
    checkTrue(employee.availableForShift() && employee.annualSalary() == 12000.0
              && employee.hasExperience(3), "доступность и стаж сотрудника проверяются", __LINE__);
    employee.grantBonus(100.0);
    checkTrue(employee.salary() == 1100.0, "премия увеличивает оклад", __LINE__);
    checkThrow<std::invalid_argument>([&] { employee.grantBonus(0.0); }, __LINE__);
    Aquarist aquarist(41, "Аквариумист", 4);
    Veterinarian veterinarian(42, "Ветеринар", 5);
    Biologist biologist(43, "Биолог", 3);
    Trainer trainer(44, "Тренер", 4);
    Cashier cashier(45, "Кассир");
    SecurityGuard guard(46, "Охранник");
    MaintenanceWorker maintenance(47, "Техник");
    Guide guide(48, "Гид");
    checkTrue(aquarist.canDiveToTank(15) && aquarist.specializesIn("морская фауна")
              && veterinarian.canPerformSurgery() && biologist.canConductFieldWork()
              && trainer.canTrain("млекопитающие") && guide.canLeadTourIn("ru"),
              "квалификации сотрудников соответствуют обязанностям", __LINE__);
    checkTrue(aquarist.inspectTank(tank) && aquarist.shouldInspectWater(poorWater)
              && biologist.assessHabitat(clownfish, healthyWater),
              "аквариумист и биолог оценивают среду обитания", __LINE__);
    Clownfish patient(49, "Пациент", 2, 0.5);
    patient.markSick();
    veterinarian.treat(patient);
    trainer.trainDolphin(dolphin);
    checkTrue(patient.health() == "на лечении" && veterinarian.treatmentCount() == 1
              && dolphin.readyForShow(),
              "ветеринар лечит животное, тренер обучает дельфина", __LINE__);
    Supply filterSupply(49, "Фильтр", "шт", 2.0, 5.0);
    maintenance.replaceFilter(tank, filterSupply);
    checkTrue(filterSupply.quantity() == 1.0 && maintenance.repairCount() == 1,
              "техник заменяет фильтр заселённого аквариума", __LINE__);
    Tank emptyTank(37, "Пустой", 100.0, 10.0, 5.0, 2.0, 2,
                   Location("Зал", 1, 8), healthyWater);
    checkThrow<std::invalid_argument>([&] { maintenance.replaceFilter(emptyTank, filterSupply); }, __LINE__);
    checkTrue(guide.tourBriefing(tank) == "Аквариум «Основной»: 2 животных",
              "гид готовит описание конкретного аквариума", __LINE__);
    veterinarian.recordTreatment();
    biologist.publishResearch();
    trainer.recordShow();
    maintenance.recordRepair();
    checkTrue(veterinarian.treatmentCount() == 2 && biologist.publicationCount() == 1
              && trainer.completedShowCount() == 1 && maintenance.repairCount() == 2
              && !maintenance.canRepairUnderwater(),
              "работы специалистов регистрируются", __LINE__);
    cashier.registerPayment(50.0);
    cashier.issueRefund(10.0);
    checkTrue(cashier.cashBalance() == 40.0 && cashier.transactionCount() == 2,
              "кассир учитывает оплату и возврат", __LINE__);
    checkThrow<InsufficientBudgetException>([&] { cashier.issueRefund(50.0); }, __LINE__);
    guard.setPatrolReadiness(false);
    checkTrue(!guard.recordPatrol(), "неподготовленный охранник не может завершить патруль", __LINE__);
    guard.setPatrolReadiness(true);
    checkTrue(guard.patrolTank(tank) && guard.recordPatrol() && guard.patrolCount() == 2,
              "охранник патрулирует аквариум и регистрирует обход", __LINE__);
    guide.completeTour(4.0);
    guide.completeTour(2.0);
    checkTrue(guide.averageTourRating() == 3.0, "рейтинг гида рассчитывается по экскурсиям", __LINE__);
    checkThrow<std::invalid_argument>([&] { guide.completeTour(6.0); }, __LINE__);

    FeedingSchedule schedule(50, 30, "09:00", "рыба", 6.0);
    checkTrue(schedule.portionPerAnimal(3) == 2.0 && schedule.appliesTo(tank)
              && !schedule.appliesTo(duplicateTank),
              "порция рассчитывается для назначенного аквариума", __LINE__);
    schedule.reschedule("10:00");
    checkTrue(schedule.time() == "10:00", "кормление переносится на новое время", __LINE__);
    schedule.complete();
    checkThrow<FeedingScheduleException>([&] { schedule.reschedule("11:00"); }, __LINE__);
    MedicalRecord record(51, 1, "простуда");
    checkTrue(record.needsFollowUp() && record.belongsTo(clownfish),
              "открытый диагноз связан с пациентом", __LINE__);
    record.prescribe("покой");
    checkTrue(record.hasTreatmentPlan(), "назначение сохраняется в карте", __LINE__);
    record.close();
    record.reopen();
    checkTrue(!record.closed(), "медицинскую карту можно повторно открыть", __LINE__);
    WaterTest waterTest(52, 30, 24.0, 8.0, 7.0);
    WaterTest failedWaterTest(53, 30, 35.0, 9.0, 4.0);
    checkTrue(waterTest.temperatureSafe() && waterTest.oxygenSafe()
              && !waterTest.requiresRetest() && failedWaterTest.requiresRetest()
              && waterTest.tests(tank),
              "анализ определяет необходимость повторной проверки", __LINE__);
    Supply supply(54, "Фильтр", "шт", 10.0, 5.0);
    checkTrue(supply.canCover(5.0) && supply.restockCost(3.0) == 15.0,
              "система проверяет запас и стоимость пополнения", __LINE__);
    Supply waterSupply(55, "Вода", "л", 40.0, 2.0);
    checkTrue(waterSupply.enoughForMaintenance(tank, 0.1)
              && !waterSupply.enoughForMaintenance(tank, 0.2),
              "запас расходного материала сопоставляется с объёмом аквариума", __LINE__);
    checkThrow<std::invalid_argument>([&] { waterSupply.enoughForMaintenance(tank, 0.0); }, __LINE__);
    checkThrow<std::invalid_argument>([&] { supply.consume(-1.0); }, __LINE__);

    DolphinShow dolphinShow(55, "12:30");
    FeedingShow feedingShow(56, "14:00");
    checkThrow<std::invalid_argument>([] {
        Show invalidShow(57, "Пустое", "Тема", "", 30, 100);
    }, __LINE__);
    checkTrue(dolphinShow.availableSeats(50) == 150 && dolphinShow.canAccommodate(200)
              && dolphinShow.durationHours() == 0.5 && dolphinShow.isEducational()
              && dolphinShow.canPerformWith(dolphin),
              "вместимость и длительность шоу рассчитываются", __LINE__);
    checkThrow<OceanariumException>([&] { dolphinShow.perform(dolphin, 0); }, __LINE__);
    checkThrow<OceanariumException>([&] { dolphinShow.perform(dolphin, 201); }, __LINE__);
    Dolphin untrainedDolphin(58, "Необученный дельфин", 3, 80.0);
    checkThrow<OceanariumException>([&] { dolphinShow.perform(untrainedDolphin, 20); }, __LINE__);
    dolphinShow.perform(dolphin, 50);
    checkTrue(!dolphinShow.running() && dolphinShow.performancesCount() == 1
              && dolphinShow.lastAudience() == 50,
              "проведенное шоу сохраняет число зрителей и завершает сеанс", __LINE__);
    dolphinShow.addTrick();
    checkTrue(dolphinShow.trickCount() == 9.0, "номер шоу пополняется трюком", __LINE__);
    checkTrue(feedingShow.targets("акулы") && feedingShow.portionForGroup(3) == 45.0
              && feedingShow.targetsAnimal(shark),
              "показательное кормление учитывает целевой вид и группу", __LINE__);

    AquariumSystem system(57, "Тестовый океанариум", 1000.0);
    Clownfish housedFish(58, "Рыба", 2, 0.5);
    Employee housedEmployee(59, "Штатный сотрудник", "биолог", 1200.0, 3);
    FeedingSchedule systemSchedule(60, 30, "11:00", "корм", 2.0);
    DolphinShow systemShow(61, "16:00");
    system.addTank(&tank);
    system.addAnimal(&housedFish);
    system.addEmployee(&housedEmployee);
    system.addShow(&systemShow);
    system.addSchedule(systemSchedule);
    system.moveAnimal(housedFish.id(), tank.id());
    housedFish.markSick();
    checkTrue(system.canSpend(500.0) && system.totalTankCapacity() == 3
              && system.availableTankCapacity() == 0 && system.sickAnimalCount() == 1
              && system.animalsBySpecies("рыба-клоун").size() == 1
              && system.employeesByRole("биолог").size() == 1
              && system.scheduleCountForTank(30) == 1 && system.monthlyPayroll() == 1200.0
              && system.animalsInTank(tank.id()).size() == 1,
              "система формирует сводки по животным, сотрудникам и ресурсам", __LINE__);
    checkTrue(system.findShow(systemShow.id()) == &systemShow, "шоу находится по идентификатору", __LINE__);
    system.startShow(systemShow.id());
    checkThrow<OceanariumException>([&] { system.startShow(systemShow.id()); }, __LINE__);
    system.stopShow(systemShow.id());
    checkThrow<OceanariumException>([&] { system.stopShow(systemShow.id()); }, __LINE__);
    checkThrow<OceanariumException>([&] { system.findShow(999); }, __LINE__);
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
    fullSystem.replenishBudget(100.0);
    checkTrue(fullSystem.tankCount() == 1 && fullSystem.animalCount() == 1
              && fullSystem.employeeCount() == 1 && fullSystem.budget() == 1100.0,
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

    DolphinShow show(1, "12:30");
    checkTrue(!show.running(), "представление не должно быть запущено", __LINE__);
    show.start();
    checkTrue(show.running(), "представление должно быть запущено", __LINE__);
    show.stop();
    checkTrue(!show.running(), "представление должно быть остановлено", __LINE__);

    testExpandedDomainBehaviors();
    testRemainingDomainTypes();

    if (failures != 0) {
        std::cerr << "Не пройдено тестов: " << failures << "\n";
        return 1;
    }
    std::cout << "Все тесты океанариума пройдены\n";
    return 0;
}
