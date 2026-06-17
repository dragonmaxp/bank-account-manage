#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "BankService.h"

class ConsoleUI {
private:
    BankService& service;

    // Các hàm tiện ích giao diện
    void handleCreateAccount();
    void handleDeposit();
    void handleWithdraw();
    void handleViewAccount();
    void handleSearchAccount();
    void handleDisplayAll() const;
    void printAccountRow(const BankAccount& acc) const;
    void printResultNotification(TransactionResult result) const;

public:
    explicit ConsoleUI(BankService& svc);
    void start();
};

#endif