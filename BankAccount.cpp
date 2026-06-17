#include "BankAccount.h"

BankAccount::BankAccount(std::string accNum, std::string accHolder, double initialBalance)
    : accountNumber(accNum), accountHolder(accHolder), balance(initialBalance) {}

std::string BankAccount::getAccountNumber() const { return accountNumber; }
std::string BankAccount::getAccountHolder() const { return accountHolder; }
double BankAccount::getBalance() const { return balance; }

void BankAccount::credit(double amount) {
    balance += amount;
}

void BankAccount::debit(double amount) {
    balance -= amount;
}