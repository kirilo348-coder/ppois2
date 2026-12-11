#pragma once

#include <stdexcept>
#include <string>

namespace oceanarium {

class OceanariumException : public std::runtime_error {
public:
    explicit OceanariumException(const std::string& message) : std::runtime_error(message) {}
};

class TankNotFoundException : public OceanariumException {
public:
    explicit TankNotFoundException(const std::string& message) : OceanariumException(message) {}
};

class AnimalNotFoundException : public OceanariumException {
public:
    explicit AnimalNotFoundException(const std::string& message) : OceanariumException(message) {}
};

class AnimalAlreadyInTankException : public OceanariumException {
public:
    explicit AnimalAlreadyInTankException(const std::string& message) : OceanariumException(message) {}
};

class InvalidAnimalDataException : public OceanariumException {
public:
    explicit InvalidAnimalDataException(const std::string& message) : OceanariumException(message) {}
};

class TankOvercapacityException : public OceanariumException {
public:
    explicit TankOvercapacityException(const std::string& message) : OceanariumException(message) {}
};

class WaterParametersException : public OceanariumException {
public:
    explicit WaterParametersException(const std::string& message) : OceanariumException(message) {}
};

class FeedingScheduleException : public OceanariumException {
public:
    explicit FeedingScheduleException(const std::string& message) : OceanariumException(message) {}
};

class MedicalRecordException : public OceanariumException {
public:
    explicit MedicalRecordException(const std::string& message) : OceanariumException(message) {}
};

class EmployeeNotFoundException : public OceanariumException {
public:
    explicit EmployeeNotFoundException(const std::string& message) : OceanariumException(message) {}
};

class InsufficientBudgetException : public OceanariumException {
public:
    explicit InsufficientBudgetException(const std::string& message) : OceanariumException(message) {}
};

class TicketNotFoundException : public OceanariumException {
public:
    explicit TicketNotFoundException(const std::string& message) : OceanariumException(message) {}
};

class SupplyNotFoundException : public OceanariumException {
public:
    explicit SupplyNotFoundException(const std::string& message) : OceanariumException(message) {}
};

class ScheduleConflictException : public OceanariumException {
public:
    explicit ScheduleConflictException(const std::string& message) : OceanariumException(message) {}
};

}
