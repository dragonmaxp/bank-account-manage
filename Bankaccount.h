#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <string>

class BankAccount {
private:
    std::string accountNumber;
    std::string accountHolder;
    double balance;

public:
    BankAccount(std::string accNum, std::string accHolder, double initialBalance);

    std::string getAccountNumber() const;
    std::string getAccountHolder() const;
    double getBalance() const;

    void credit(double amount); // Nạp tiền vào tài khoản
    void debit(double amount);  // Trừ tiền khỏi tài khoản
};

#endif
