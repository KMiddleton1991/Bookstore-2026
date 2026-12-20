#include "Log.h"
#include "Error.h"
#include <iostream>
#include <iomanip>
#include <cstring>

// AI使用：帮助实现report finance, report employee, log的命令行输出美化

LogManager::LogManager()
    : transactionManager("transaction"),
      operationManager("operation") {}

void LogManager::showFinance(int privilege, int count) {
    if (privilege < 7) return invalid();
    int n;
    transactionManager.get_info(n, 1);
    if (count > n) return invalid();
    if (count == 0) {
        std::cout << '\n';
        return;
    }
    if (count == -1) count = n;
    Transaction last;
    Transaction first;
    if (n > 0) {
        int pos = 2 * sizeof(int) + (n - 1) * sizeof(Transaction);
        transactionManager.read(last, pos);
    }
    if (n - count > 0) {
        int pos = 2 * sizeof(int) + (n - count - 1) * sizeof(Transaction);
        transactionManager.read(first, pos);
    }
    long long income = last.totalIncome_ - first.totalIncome_;
    long long expense = last.totalExpense_ - first.totalExpense_;
    std::cout << "+ " << income / 100 << '.'
              << std::setfill('0') << std::setw(2) << income % 100
              << " - " << expense / 100 << '.'
              << std::setfill('0') << std::setw(2) << expense % 100
              << '\n';
}

void LogManager::reportFinance(int privilege) {
    if (privilege < 7) return invalid();
    int n;
    transactionManager.get_info(n, 1);
    std::cout << "================ Financial Report ================\n";
    std::cout << "No.\tType\tUserID\tISBN\tQuantity\tPrice\tTotal\n";
    Transaction tmp;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Transaction);
        transactionManager.read(tmp, pos);
        std::cout << i << '\t';
        if (tmp.type_ == TransactionType::BUY) {
            std::cout << "BUY\t";
        } else {
            std::cout << "IMPORT\t";
        }
        long long price = tmp.sum_ / tmp.quantity_;
        if (2 * (tmp.sum_ % tmp.quantity_) >= tmp.quantity_) {
            price++;
        }
        std::cout << tmp.userID_ << '\t'
                  << tmp.isbn_ << '\t'
                  << tmp.quantity_ << '\t'
                  << price / 100 << '.'
                  << std::setfill('0') << std::setw(2)
                  << price % 100 << '\t'
                  << tmp.sum_ / 100 << '.'
                  << std::setfill('0') << std::setw(2)
                  << tmp.sum_ % 100 << '\n';
    }
    long long income = tmp.totalIncome_;
    long long expense = tmp.totalExpense_;
    long long profit = income - expense;
    std::cout << "--------------------------------------------------\n";
    std::cout << "Total Income: " << income / 100 << '.'
              << std::setfill('0') << std::setw(2)
              << income % 100 << '\n';
    std::cout << "Total Expense: " << expense / 100 << '.'
              << std::setfill('0') << std::setw(2)
              << expense % 100 << '\n';
    std::cout << "Total Profit: ";
    if (profit < 0) {
        std::cout << '-';
        profit = -profit;
    }
    std::cout << profit / 100 << '.'
              << std::setfill('0') << std::setw(2)
              << profit % 100 << '\n';
    std::cout << "==================================================\n";
}

void LogManager::reportEmployee(int privilege) {
    if (privilege < 7) return invalid();
    int n;
    operationManager.get_info(n, 1);
    const std::string operationName[] = {
        "SU",
        "LOGOUT",
        "REGISTER",
        "PASSWD",
        "USERADD",
        "DELETE",
        "BUY",
        "SELECT",
        "MODIFY",
        "IMPORT"
    };
    std::cout << "================ Employee Report =================\n";
    std::cout << "No.\tUserID\tOperation\tDetail\n";
    Operation tmp;
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Operation);
        operationManager.read(tmp, pos);
        if (tmp.privilege_ != 3) continue;
        cnt++;
        std::cout << cnt << '\t'
                  << tmp.userID_ << '\t'
                  << operationName[static_cast<int>(tmp.type_)] << '\t'
                  << tmp.detail_ << '\n';
    }
    std::cout << "==================================================\n";
}

void LogManager::log(int privilege) {
    if (privilege < 7) return invalid();
    int n;
    operationManager.get_info(n, 1);
    const std::string operationName[] = {
        "SU",
        "LOGOUT",
        "REGISTER",
        "PASSWD",
        "USERADD",
        "DELETE",
        "BUY",
        "SELECT",
        "MODIFY",
        "IMPORT"
    };
    std::cout << "================== System Log ====================\n";
    std::cout << "No.\tUserID\tPrivilege\tOperation\tDetail\n";
    Operation tmp;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Operation);
        operationManager.read(tmp, pos);
        std::cout << i << '\t'
                  << tmp.userID_ << '\t'
                  << tmp.privilege_ << '\t'
                  << operationName[static_cast<int>(tmp.type_)] << '\t'
                  << tmp.detail_ << '\n';
    }
    std::cout << "==================================================\n";
    std::cout << '\n';
    reportFinance(privilege);
}

void LogManager::addOperation(OperationType type, std::string userID,
                              int privilege, std::string detail) {
    Operation tmp;
    tmp.type_ = type;
    std::strcpy(tmp.userID_, userID.c_str());
    tmp.privilege_ = privilege;
    std::strcpy(tmp.detail_, detail.c_str());
    int n;
    operationManager.get_info(n, 1);
    operationManager.write(tmp);
    operationManager.write_info(n + 1, 1);
}

void LogManager::addTransaction(TransactionType type, std::string userID,
                                std::string isbn, int quantity, long long sum) {
    int n;
    transactionManager.get_info(n, 1);
    Transaction tmp;
    tmp.type_ = type;
    std::strcpy(tmp.userID_, userID.c_str());
    std::strcpy(tmp.isbn_, isbn.c_str());
    tmp.quantity_ = quantity;
    tmp.sum_ = sum;
    if (n > 0) {
        int pos = 2 * sizeof(int) + (n - 1) * sizeof(Transaction);
        Transaction last;
        transactionManager.read(last, pos);
        tmp.totalIncome_ = last.totalIncome_;
        tmp.totalExpense_ = last.totalExpense_;
    }
    if (type == TransactionType::BUY) {
        tmp.totalIncome_ += sum;
    } else {
        tmp.totalExpense_ += sum;
    }
    transactionManager.write(tmp);
    transactionManager.write_info(n + 1, 1);
}