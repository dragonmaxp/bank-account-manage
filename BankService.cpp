#include "BankService.h"

TransactionResult BankService::createAccount(const std::string& accNum, const std::string& accHolder, double initialBalance) {
    if (findAccount(accNum) != nullptr) {
        return TransactionResult::DUPLICATE_ACCOUNT;
    }
    if (initialBalance < BankConfig::INITIAL_BALANCE_MIN) {
        return TransactionResult::INVALID_AMOUNT;
    }
    
    accounts.emplace_back(accNum, accHolder, initialBalance);
    return TransactionResult::SUCCESS;
}

TransactionResult BankService::deposit(const std::string& accNum, double amount) {
    if (amount < BankConfig::MIN_DEPOSIT_AMOUNT) {
        return TransactionResult::INVALID_AMOUNT;
    }
    
    for (auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            acc.credit(amount);
            return TransactionResult::SUCCESS;
        }
    }
    return TransactionResult::ACCOUNT_NOT_FOUND;
}

TransactionResult BankService::withdraw(const std::string& accNum, double amount) {
    if (amount < BankConfig::MIN_WITHDRAW_AMOUNT) {
        return TransactionResult::INVALID_AMOUNT;
    }
    
    for (auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            if (acc.getBalance() < amount) {
                return TransactionResult::INSUFFICIENT_FUNDS;
            }
            acc.debit(amount);
            return TransactionResult::SUCCESS;
        }
    }
    return TransactionResult::ACCOUNT_NOT_FOUND;
}

const BankAccount* BankService::findAccount(const std::string& accNum) const {
    for (const auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            return &acc;
        }
    }
    return nullptr;
}

const std::vector<BankAccount>& BankService::getAllAccounts() const {
    return accounts;
}