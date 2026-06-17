#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

namespace BankConfig {
    constexpr double MIN_DEPOSIT_AMOUNT = 0.01;
    constexpr double MIN_WITHDRAW_AMOUNT = 0.01;
    constexpr double INITIAL_BALANCE_MIN = 0.00;
    constexpr int WIDTH_ACC_NUM = 15;
    constexpr int WIDTH_ACC_NAME = 25;
}

enum class TransactionResult {
    SUCCESS,
    INVALID_AMOUNT,
    INSUFFICIENT_FUNDS,
    ACCOUNT_NOT_FOUND,
    DUPLICATE_ACCOUNT
};

namespace ErrorMessages {
    const std::string INVALID_DEPOSIT = "Loi: So tien nap phai lon hon 0!";
    const std::string INVALID_WITHDRAW = "Loi: So tien rut phai lon hon 0!";
    const std::string INSUFFICIENT_FUNDS = "Loi: So du tai khoan khong du!";
    const std::string NOT_FOUND = "Loi: Khong tim thay so tai khoan yeu cau!";
    const std::string DUPLICATE = "Loi: So tai khoan da ton tai tren he thong!";
}

#endif