#include "BankService.h"
#include "ConsoleUI.h"

int main() {
    BankService bankService;
    bankService.createAccount("123456", "Nguyen Van A", 1000.00);
    bankService.createAccount("789012", "Le Thi B", 500.50);
    ConsoleUI ui(bankService);
    ui.start();

    return 0;
}