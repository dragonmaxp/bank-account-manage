// src/ConsoleUI.cpp
#include "ConsoleUI.h"
#include <iostream>
#include <iomanip>
#include <limits>

ConsoleUI::ConsoleUI(BankService& svc) : service(svc) {}

void ConsoleUI::start() {
    int choice;
    do {
        std::cout << "\n================ HETHONG QUAN LY NGAN HANG ================\n"
                  << "1. Tao tai khoan moi\n"
                  << "2. Nap tien vao tai khoan\n"
                  << "3. Rut tien tu tai khoan\n"
                  << "4. Xem chi tiet thong tin tai khoan\n"
                  << "5. Tim kiem tai khoan theo so\n"
                  << "6. Xuat danh sach tat ca tai khoan\n"
                  << "0. Thoat chuong trinh\n"
                  << "-----------------------------------------------------------\n"
                  << "Nhap lua chon cua ban: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "Lua chon khong hop le! Vui long nhap so.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: handleCreateAccount(); break;
            case 2: handleDeposit(); break;
            case 3: handleWithdraw(); break;
            case 4: handleViewAccount(); break;
            case 5: handleSearchAccount(); break;
            case 6: handleDisplayAll(); break;
            case 0: std::cout << "Tam biet! Cam on ban da su dung dich vu.\n"; break;
            default: std::cout << "Tinh nang khong ton tai. Vui long chon lai!\n";
        }
    } while (choice != 0);
}

void ConsoleUI::handleCreateAccount() {
    std::string accNum, accHolder;
    double balance;
    std::cout << "Nhap so tai khoan: "; std::getline(std::cin, accNum);
    std::cout << "Nhap ten chu tai khoan: "; std::getline(std::cin, accHolder);
    std::cout << "Nhap so du khoi tao: "; std::cin >> balance;

    TransactionResult res = service.createAccount(accNum, accHolder, balance);
    printResultNotification(res);
}

void ConsoleUI::handleDeposit() {
    std::string accNum;
    double amount;
    std::cout << "Nhap so tai khoan can nap: "; std::getline(std::cin, accNum);
    std::cout << "Nhap so tien nap: "; std::cin >> amount;

    TransactionResult res = service.deposit(accNum, amount);
    printResultNotification(res);
}

void ConsoleUI::handleWithdraw() {
    std::string accNum;
    double amount;
    std::cout << "Nhap so tai khoan can rut: "; std::getline(std::cin, accNum);
    std::cout << "Nhap so tien rut: "; std::cin >> amount;

    TransactionResult res = service.withdraw(accNum, amount);
    printResultNotification(res);
}

void ConsoleUI::handleViewAccount() {
    std::string accNum;
    std::cout << "Nhap so tai khoan: "; std::getline(std::cin, accNum);
    const BankAccount* acc = service.findAccount(accNum);
    if (!acc) {
        printResultNotification(TransactionResult::ACCOUNT_NOT_FOUND);
    } else {
        std::cout << "\n" << std::left << std::setw(BankConfig::WIDTH_ACC_NUM) << "SO TAI KHOAN" 
                  << std::setw(BankConfig::WIDTH_ACC_NAME) << "TEN CHU TAI KHOAN" << "SO DU\n";
        printAccountRow(*acc);
    }
}

void ConsoleUI::handleSearchAccount() {
    std::string accNum;
    std::cout << "Nhap so tai khoan can kiem tra: "; std::getline(std::cin, accNum);
    const BankAccount* acc = service.findAccount(accNum);
    if (acc) {
        std::cout << "=> Ket qua: Tai khoan TON TAI [Chu TK: " << acc->getAccountHolder() << "]\n";
    } else {
        std::cout << "=> Ket qua: Tai khoan KHONG ton tai tren he thong.\n";
    }
}

void ConsoleUI::handleDisplayAll() const {
    const auto& list = service.getAllAccounts();
    if (list.empty()) {
        std::cout << "He thong chua co tai khoan nao.\n";
        return;
    }
    std::cout << "\n" << std::left << std::setw(BankConfig::WIDTH_ACC_NUM) << "SO TAI KHOAN" 
              << std::setw(BankConfig::WIDTH_ACC_NAME) << "TEN CHU TAI KHOAN" << "SO DU\n";
    std::cout << std::string(55, '-') << "\n";
    for (const auto& acc : list) {
        printAccountRow(acc);
    }
}

void ConsoleUI::printAccountRow(const BankAccount& acc) const {
    std::cout << std::left << std::setw(BankConfig::WIDTH_ACC_NUM) << acc.getAccountNumber()
              << std::setw(BankConfig::WIDTH_ACC_NAME) << acc.getAccountHolder()
              << std::fixed << std::setprecision(2) << acc.getBalance() << "\n";
}

void ConsoleUI::printResultNotification(TransactionResult result) const {
    switch (result) {
        case TransactionResult::SUCCESS: std::cout << "=> Giao dich THANH CONG!\n"; break;
        case TransactionResult::INVALID_AMOUNT: std::cout << "=> " << ErrorMessages::INVALID_DEPOSIT << "\n"; break;
        case TransactionResult::INSUFFICIENT_FUNDS: std::cout << "=> " << ErrorMessages::INSUFFICIENT_FUNDS << "\n"; break;
        case TransactionResult::ACCOUNT_NOT_FOUND: std::cout << "=> " << ErrorMessages::NOT_FOUND << "\n"; break;
        case TransactionResult::DUPLICATE_ACCOUNT: std::cout << "=> " << ErrorMessages::DUPLICATE << "\n"; break;
    }
}