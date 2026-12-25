# Лабораторная работа №2: Океанариум

Проект на C++20 моделирует работу океанариума. Пользовательский интерфейс,
демонстрационные данные и сообщения программы представлены на русском языке.
Английские имена классов и методов сохранены, чтобы совпадать с исходным кодом.

## Скачать готовую версию

Архив для Windows публикуется на странице [Releases](https://github.com/kirilo348-coder/ppois2/releases).
Распакуйте `oceanarium-windows-x64.zip` и запустите `oceanarium_cli.exe`.

## Сборка и запуск

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
.\build\oceanarium_cli.exe
```

## Структура репозитория

- `include/classes/<ИмяКласса>/<ИмяКласса>.hpp` — отдельный заголовок для каждого класса;
- `include/domain.hpp` и `include/exceptions.hpp` — общие заголовки для подключения классов;
- `include/oceanarium.hpp` — общий заголовок проекта;
- `src/main.cpp` — консольное меню;
- `tests/oceanarium_tests.cpp` — модульные тесты, запускаемые из консоли;
- `.github/workflows/ci.yml` — сборка и запуск тестов на GitHub Actions.

## Проверка покрытия тестами

Для GCC/Clang настройте отдельную сборку с покрытием, запустите тесты и получите отчёт:

```powershell
py -m pip install gcovr
cmake -S . -B build-coverage -G Ninja -DOCEANARIUM_ENABLE_COVERAGE=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-coverage --parallel
ctest --test-dir build-coverage --output-on-failure
gcovr -r . --filter 'include/.*' --filter 'src/.*' --exclude 'tests/.*'
```

В CTest входят unit-тесты модели и автоматический сценарий проверки CLI.
Команда gcovr выводит покрытие строк без сводки ветвей.

## Основная структура

Формат описания: `Класс | поля | методы | связи`.

| Класс | Поля | Методы | Связи |
|---|---:|---:|---|
| OceanariumException | 0 | 0 | runtime_error |
| Identifiable | 4 | 7 | — |
| Location | 3 | 4 | — |
| WaterParameters | 5 | 12 | — |
| Animal | 7 | 20 | Identifiable |
| Fish | 4 | 8 | Animal |
| Shark | 3 | 5 | Fish |
| Ray | 3 | 2 | Fish |
| Clownfish | 3 | 3 | Fish |
| Seahorse | 3 | 3 | Fish |
| Pufferfish | 3 | 3 | Fish |
| Tuna | 3 | 3 | Fish |
| CoralFish | 3 | 2 | Fish |
| Mammal | 4 | 6 | Animal |
| Dolphin | 3 | 2 | Mammal |
| Whale | 3 | 2 | Mammal |
| Seal | 3 | 4 | Mammal |
| Otter | 3 | 2 | Mammal |
| Penguin | 3 | 2 | Animal |
| Reptile | 3 | 2 | Animal |
| Turtle | 3 | 3 | Reptile |
| SeaSnake | 3 | 2 | Reptile |
| Crocodile | 3 | 2 | Reptile |
| Invertebrate | 3 | 2 | Animal |
| Octopus | 3 | 3 | Invertebrate |
| Jellyfish | 3 | 2 | Invertebrate |
| Lobster | 3 | 3 | Invertebrate |
| Squid | 3 | 2 | Invertebrate |
| Tank | 8 | 18 | Location, WaterParameters |
| ShowTank | 3 | 2 | Tank (наследование), Location, WaterParameters |
| QuarantineTank | 3 | 3 | Tank (наследование), Location, WaterParameters |
| NurseryTank | 3 | 3 | Tank (наследование), Location, WaterParameters |
| ReefTank | 3 | 3 | Tank (наследование), Location, WaterParameters |
| OpenOceanTank | 3 | 3 | Tank (наследование), Location, WaterParameters |
| Employee | 5 | 12 | Identifiable |
| Aquarist | 3 | 4 | Employee (наследование), Tank, WaterParameters |
| Veterinarian | 3 | 4 | Employee (наследование), Animal |
| Biologist | 3 | 4 | Employee (наследование), Animal, WaterParameters |
| Trainer | 3 | 4 | Employee (наследование), Dolphin |
| Cashier | 3 | 4 | Employee |
| SecurityGuard | 3 | 4 | Employee (наследование), Tank |
| MaintenanceWorker | 3 | 4 | Employee (наследование), Tank, Supply |
| Guide | 3 | 4 | Employee (наследование), Tank |
| FeedingSchedule | 5 | 9 | Identifiable (наследование), Tank |
| MedicalRecord | 5 | 12 | Identifiable (наследование), Animal |
| WaterTest | 5 | 9 | Identifiable (наследование), Tank |
| Supply | 4 | 10 | Identifiable (наследование), Tank |
| FishFood | 3 | 0 | Supply |
| CleaningSupply | 3 | 0 | Supply |
| Medicine | 3 | 0 | Supply |
| Show | 5 | 10 | Identifiable |
| DolphinShow | 4 | 7 | Show (наследование), Dolphin |
| FeedingShow | 2 | 3 | Show (наследование), Animal |
| AquariumSystem | 7 | 35 | Tank, Animal, Employee, FeedingSchedule, MedicalRecord, Show |

Итоговая статистика модели:

| Показатель | Значение |
|---|---:|
| Классы предметной области | 53 |
| Поля | 188 |
| Методы, включая геттеры и сеттеры | 282 |
| Собственные классы исключений, включая базовый | 13 |
| Ассоциации по полям и типизированным параметрам | 34 |

Число методов включает геттеры и сеттеры; конструкторы не учитываются.
Число ассоциаций — это уникальные направленные пары классов, связанные полем
или типизированным параметром метода/конструктора; наследование не учитывается.
Следующий перечень выделяет 100 содержательных поведений, не считая простые
геттеры и сеттеры.

## 100 содержательных поведений

- `WaterParameters` (4): `isHealthy`, `needsWaterChange`, `needsAeration`, `correctPh`.
- `Animal` (12): `markHealthy`, `markSick`, `markInTreatment`, `celebrateBirthday`,
  `gainWeight`, `grow`, `isAdult`, `requiresTreatment`, `beginTreatment`,
  `completeTreatment`, `loseWeight`, `bodyConditionIndex`.
- Рыбы и виды животных (44):
  - `Fish`: `isFastSwimmer`, `canLiveInReef`, `changeDiet`;
  - `Shark`: `requiresSecureTank`, `threatScore`; `Ray`: `requiredViewingDistance`;
  - `Clownfish`: `needsAnemonePartner`; `Seahorse`: `canGripPlants`;
  - `Pufferfish`: `inflate`, `deflate`, `defensiveVolume`;
    `Tuna`: `recordMigration`, `sprintSpeed`;
  - `CoralFish`: `canLiveAtDepth`, `defendsTerritory`;
    `Mammal`: `canDiveTo`, `canStayUnderwater`;
  - `Dolphin`: `train`, `readyForShow`; `Whale`: `filterCapacity`;
  - `Seal`: `haulOut`, `returnToWater`, `canDetectPrey`;
    `Otter`: `maximumFloatMinutes`;
  - `Penguin`: `canSwimAtDepth`, `swimmingSpeed`;
    `Reptile`: `needsBasking`, `canBaskAt`;
  - `Turtle`: `layEggs`; `SeaSnake`: `isVenomous`, `canLiveInMarineHabitat`;
  - `Crocodile`: `canAmbush`, `huntingPower`;
    `Invertebrate`: `needsSoftSubstrate`, `isRadiallySymmetric`;
  - `Octopus`: `releaseInk`, `replenishInk`, `canSolvePuzzle`;
    `Jellyfish`: `canSting`;
  - `Lobster`: `beginMoulting`, `finishMoulting`, `isMoulting`;
    `Squid`: `escapeDistance`, `canUseJetPropulsion`.
- Аквариумы (16):
  - `Tank`: `hasCapacity`, `containsAnimal`, `addAnimal`, `removeAnimal`,
    `freeCapacity`, `occupancyRate`, `volumePerAnimal`, `canAddBatch`, `addAnimals`;
  - `ShowTank`: `canHostVisitors`; `QuarantineTank`: `isolationComplete`;
  - `NurseryTank`: `canHouseJuvenile`, `isAtJuvenileCapacity`;
  - `ReefTank`: `supportsCoralGrowth`;
  - `OpenOceanTank`: `supportsDeepWaterSpecies`, `hasFastCurrent`.
- Персонал (12):
  - `Employee`: `startShift`, `endShift`, `grantBonus`;
  - `Aquarist`: `inspectTank`; `Veterinarian`: `treat`;
  - `Biologist`: `assessHabitat`; `Trainer`: `trainDolphin`;
  - `Cashier`: `registerPayment`, `issueRefund`; `SecurityGuard`: `recordPatrol`;
  - `MaintenanceWorker`: `replaceFilter`; `Guide`: `tourBriefing`.

- Остальные операции (12): `FeedingSchedule::complete`, `appliesTo`,
  `reschedule`; `MedicalRecord::prescribe`, `close`, `reopen`;
  `Supply::consume`, `refill`; `DolphinShow::perform`, `canPerformWith`;
  `AquariumSystem::completeSchedule`, `moveAnimal`.

Дополнительно система реализует расписание кормлений, медицинские записи,
учёт запасов, управление шоу, перенос животных, проверку бюджета и отчёты
по животным, аквариумам и сотрудникам.

## Исключения

- `OceanariumException`
- `TankNotFoundException`
- `AnimalNotFoundException`
- `AnimalAlreadyInTankException`
- `InvalidAnimalDataException`
- `TankOvercapacityException`
- `WaterParametersException`
- `FeedingScheduleException`
- `MedicalRecordException`
- `EmployeeNotFoundException`
- `InsufficientBudgetException`
- `SupplyNotFoundException`
- `ScheduleConflictException`

## Возможности консольного интерфейса

Программа позволяет просматривать состояние океанариума, переносить животных между аквариумами,
создавать и завершать график кормления, изменять состояние здоровья животного,
начинать и завершать лечение животного ветеринаром,
регистрировать сотрудников с выбранной должностью, выполнять анализ воды и корректировать pH,
управлять запасами, медкартами, кормлениями и сменами персонала, выполнять видовые действия
животных, проводить шоу, учитывать число зрителей, просматривать зарплаты и начислять премии,
а также смотреть содержимое аквариума. Новые сотрудники сохраняются в системе, а перенос животного
проверяет вместимость и не меняет исходный аквариум при ошибке.
