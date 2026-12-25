#pragma once
#include "../../domain_common.hpp"
#include "../../exceptions.hpp"
#include "../../forward.hpp"
#include "../Trainer/Trainer.hpp"

namespace oceanarium {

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

}
