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

- `include/` — классы предметной области и классы исключений;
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
gcovr -r . --filter 'include/.*' --filter 'src/.*' --exclude 'tests/.*' --print-summary
```

В CTest входят unit-тесты модели и автоматический сценарий проверки CLI.

## Основная структура

Формат описания: `Класс | поля | методы | ассоциации`.

| Класс | Поля | Методы | Ассоциации |
|---|---:|---:|---|
| OceanariumException | 0 | 1 | runtime_error |
| Identifiable | 4 | 7 | — |
| Location | 3 | 4 | — |
| WaterParameters | 5 | 9 | — |
| Animal | 7 | 16 | Identifiable |
| Fish | 4 | 5 | Animal |
| Shark | 3 | 3 | Fish |
| Ray | 3 | 0 | Fish |
| Clownfish | 3 | 0 | Fish |
| Seahorse | 3 | 0 | Fish |
| Pufferfish | 3 | 0 | Fish |
| Tuna | 3 | 0 | Fish |
| CoralFish | 3 | 0 | Fish |
| Mammal | 4 | 4 | Animal |
| Dolphin | 3 | 0 | Mammal |
| Whale | 3 | 0 | Mammal |
| Seal | 3 | 0 | Mammal |
| Otter | 3 | 0 | Mammal |
| Penguin | 3 | 0 | Animal |
| Reptile | 3 | 0 | Animal |
| Turtle | 3 | 0 | Reptile |
| SeaSnake | 3 | 0 | Reptile |
| Crocodile | 3 | 0 | Reptile |
| Invertebrate | 3 | 0 | Animal |
| Octopus | 3 | 0 | Invertebrate |
| Jellyfish | 3 | 0 | Invertebrate |
| Lobster | 3 | 0 | Invertebrate |
| Squid | 3 | 0 | Invertebrate |
| Tank | 10 | 14 | Location, WaterParameters, Animal |
| ShowTank | 3 | 0 | Tank |
| QuarantineTank | 3 | 0 | Tank |
| NurseryTank | 3 | 0 | Tank |
| ReefTank | 3 | 0 | Tank |
| OpenOceanTank | 3 | 0 | Tank |
| Employee | 5 | 10 | Identifiable |
| Aquarist | 3 | 0 | Employee |
| Veterinarian | 3 | 0 | Employee |
| Biologist | 3 | 0 | Employee |
| Trainer | 3 | 0 | Employee |
| Cashier | 3 | 0 | Employee |
| SecurityGuard | 3 | 0 | Employee |
| MaintenanceWorker | 3 | 0 | Employee |
| Guide | 3 | 0 | Employee |
| FeedingSchedule | 5 | 7 | Tank, Identifiable |
| MedicalRecord | 5 | 8 | Animal, Identifiable |
| WaterTest | 5 | 5 | Tank, Identifiable |
| Supply | 4 | 7 | Identifiable |
| FishFood | 3 | 0 | Supply |
| CleaningSupply | 3 | 0 | Supply |
| Medicine | 3 | 0 | Supply |
| Ticket | 5 | 7 | Identifiable |
| AdultTicket | 1 | 0 | Ticket |
| ChildTicket | 2 | 0 | Ticket |
| FamilyTicket | 3 | 0 | Ticket |
| AnnualPass | 2 | 0 | Ticket |
| Show | 5 | 7 | Identifiable |
| DolphinShow | 2 | 0 | Show |
| FeedingShow | 2 | 0 | Show |
| AquariumSystem | 8 | 18 | Tank, Animal, Employee, FeedingSchedule, MedicalRecord, Ticket, Show |

Итоговая статистика модели:

| Показатель | Значение |
|---|---:|
| Классы предметной области | 58 |
| Поля | 198 |
| Методы, включая геттеры и сеттеры | 124 |
| Собственные классы исключений, включая базовый | 14 |

Количество методов выше включает простые аксессоры. Они не засчитываются как
содержательные поведения, поэтому их количество нужно оценивать отдельно по логике методов.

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
- `TicketNotFoundException`
- `SupplyNotFoundException`
- `ScheduleConflictException`

## Возможности консольного интерфейса

Программа позволяет просматривать состояние океанариума, переносить животных между аквариумами,
создавать и завершать график кормления, изменять состояние здоровья животного,
регистрировать сотрудников с выбранной должностью, проверять воду, продавать билеты,
запускать шоу и просматривать
содержимое аквариума. Новые сотрудники сохраняются в системе, а перенос животного
проверяет вместимость и не меняет исходный аквариум при ошибке.
