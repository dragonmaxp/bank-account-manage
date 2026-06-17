#ifndef BANK_SERVICE_H
#define BANK_SERVICE_H

#include <vector>
#include <string>
#include "BankAccount.h"
#include "Constants.h"

class BankService {
private:
    std::vector<BankAccount> accounts;

public:
    TransactionResult createAccount(const std::string& accNum, const std::string& accHolder, double initialBalance);
    TransactionResult deposit(const std::string& accNum, double amount);
    TransactionResult withdraw(const std::string& accNum, double amount);
    
    // Tra cứu dữ liệu
    const BankAccount* findAccount(const std::string& accNum) const;
    const std::vector<BankAccount>& getAllAccounts() const;
};

#endif