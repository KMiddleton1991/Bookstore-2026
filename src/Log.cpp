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
    const std::string reset = "\033[0m";
    const std::string cyan = "\033[38;2;119;205;251m";
    const std::string green = "\033[38;2;103;226;182m";
    const std::string yellow = "\033[38;2;247;197;129m";
    const std::string red = "\033[38;2;255;147;141m";
    const std::string gray = "\033[38;2;155;173;197m";
    const std::string border = "\033[38;2;80;99;123m";
    const std::string bold = "\033[1m";
    const std::string bar = border + "│" + reset;
    auto oldFlags = std::cout.flags();
    char oldFill = std::cout.fill(' ');
    auto money = [](long long sum) {
        std::string result;
        if (sum < 0) {
            result = "-";
            sum = -sum;
        }
        result += std::to_string(sum / 100) + ".";
        if (sum % 100 < 10) result += "0";
        result += std::to_string(sum % 100);
        return result;
    };
    std::cout << cyan << bold << "FINANCIAL REPORT" << reset
              << gray << std::right << std::setw(72)
              << std::to_string(n) + " transactions" << reset << '\n';
    std::cout << border
              << "┌──────┬────────┬──────────────┬──────────────┬──────────┬─────────────┬───────────────┐\n"
              << reset;
    std::cout << bar << bold << "  No. " << bar
              << bold << " Type   " << bar
              << bold << " UserID       " << bar
              << bold << " ISBN         " << bar
              << bold << " Quantity " << bar
              << bold << "  Unit Price " << bar
              << bold << "         Total " << bar << '\n';
    std::cout << border
              << "├──────┼────────┼──────────────┼──────────────┼──────────┼─────────────┼───────────────┤\n"
              << reset;
    Transaction tmp;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Transaction);
        transactionManager.read(tmp, pos);
        long long price = tmp.sum_ / tmp.quantity_;
        if (2 * (tmp.sum_ % tmp.quantity_) >= tmp.quantity_) {
            price++;
        }
        std::string type = tmp.type_ == TransactionType::BUY ? "BUY" : "IMPORT";
        std::string color = tmp.type_ == TransactionType::BUY ? green : yellow;
        std::string cells[] = {
            std::to_string(i),
            type,
            tmp.userID_,
            tmp.isbn_,
            std::to_string(tmp.quantity_),
            money(price),
            money(tmp.sum_)
        };
        const int widths[] = {4, 6, 12, 12, 8, 11, 13};
        bool remain = true;
        while (remain) {
            remain = false;
            std::cout << bar;
            for (int j = 0; j < 7; j++) {
                std::string part = cells[j].substr(0, widths[j]);
                cells[j].erase(0, widths[j]);
                if (!cells[j].empty()) remain = true;
                std::cout << ' ';
                if (j == 0) std::cout << gray;
                if (j == 1) std::cout << color;
                if (j == 0 || j >= 4) {
                    std::cout << std::right;
                } else {
                    std::cout << std::left;
                }
                std::cout << std::setw(widths[j]) << part << reset << ' ' << bar;
            }
            std::cout << '\n';
        }
    }
    std::cout << border
              << "└──────┴────────┴──────────────┴──────────────┴──────────┴─────────────┴───────────────┘\n"
              << reset;
    long long income = tmp.totalIncome_;
    long long expense = tmp.totalExpense_;
    long long profit = income - expense;
    std::cout << std::string(55, ' ') << gray << std::left
              << std::setw(18) << "Total Income" << reset
              << green << bold << std::right << std::setw(13)
              << money(income) << reset << '\n';
    std::cout << std::string(55, ' ') << gray << std::left
              << std::setw(18) << "Total Expense" << reset
              << yellow << bold << std::right << std::setw(13)
              << money(expense) << reset << '\n';
    std::cout << std::string(55, ' ') << gray << std::left
              << std::setw(18) << "Net Profit" << reset
              << (profit < 0 ? red : green) << bold << std::right
              << std::setw(13) << money(profit) << reset << '\n';
    std::cout.flags(oldFlags);
    std::cout.fill(oldFill);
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
    const std::string reset = "\033[0m";
    const std::string cyan = "\033[38;2;119;205;251m";
    const std::string green = "\033[38;2;103;226;182m";
    const std::string yellow = "\033[38;2;247;197;129m";
    const std::string gray = "\033[38;2;155;173;197m";
    const std::string border = "\033[38;2;80;99;123m";
    const std::string bold = "\033[1m";
    const std::string bar = border + "│" + reset;
    auto oldFlags = std::cout.flags();
    char oldFill = std::cout.fill(' ');
    Operation tmp;
    int total = 0;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Operation);
        operationManager.read(tmp, pos);
        if (tmp.privilege_ == 3) total++;
    }
    std::cout << cyan << bold << "EMPLOYEE REPORT" << reset
              << gray << std::right << std::setw(73)
              << std::to_string(total) + " operations" << reset << '\n';
    std::cout << border
              << "┌──────┬──────────────┬───────────┬────────────────────────────────────────────────────┐\n"
              << reset;
    std::cout << bar << bold << "  No. " << bar
              << bold << " UserID       " << bar
              << bold << " Operation " << bar
              << bold << " " << std::left << std::setw(50)
              << "Detail" << " " << bar << '\n';
    std::cout << border
              << "├──────┼──────────────┼───────────┼────────────────────────────────────────────────────┤\n"
              << reset;
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Operation);
        operationManager.read(tmp, pos);
        if (tmp.privilege_ != 3) continue;
        cnt++;
        std::string color = cyan;
        if (tmp.type_ == OperationType::BUY) color = green;
        if (tmp.type_ == OperationType::IMPORT) color = yellow;
        std::string cells[] = {
            std::to_string(cnt),
            tmp.userID_,
            operationName[static_cast<int>(tmp.type_)],
            tmp.detail_[0] == '\0' ? "-" : tmp.detail_
        };
        const int widths[] = {4, 12, 9, 50};
        bool remain = true;
        while (remain) {
            remain = false;
            std::cout << bar;
            for (int j = 0; j < 4; j++) {
                std::string part = cells[j].substr(0, widths[j]);
                cells[j].erase(0, widths[j]);
                if (!cells[j].empty()) remain = true;
                std::cout << ' ';
                if (j == 0) std::cout << gray;
                if (j == 2) std::cout << color;
                if (j == 0) {
                    std::cout << std::right;
                } else {
                    std::cout << std::left;
                }
                std::cout << std::setw(widths[j]) << part << reset << ' ' << bar;
            }
            std::cout << '\n';
        }
    }
    std::cout << border
              << "└──────┴──────────────┴───────────┴────────────────────────────────────────────────────┘\n"
              << reset;
    std::cout.flags(oldFlags);
    std::cout.fill(oldFill);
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
    const std::string reset = "\033[0m";
    const std::string cyan = "\033[38;2;119;205;251m";
    const std::string green = "\033[38;2;103;226;182m";
    const std::string yellow = "\033[38;2;247;197;129m";
    const std::string gray = "\033[38;2;155;173;197m";
    const std::string border = "\033[38;2;80;99;123m";
    const std::string bold = "\033[1m";
    const std::string bar = border + "│" + reset;
    auto oldFlags = std::cout.flags();
    char oldFill = std::cout.fill(' ');
    std::cout << cyan << bold << "SYSTEM LOG" << reset
              << gray << std::right << std::setw(78)
              << std::to_string(n) + " operations" << reset << '\n';
    std::cout << border
              << "┌──────┬────────────┬───────────┬───────────┬──────────────────────────────────────────┐\n"
              << reset;
    std::cout << bar << bold << "  No. " << bar
              << bold << " UserID     " << bar
              << bold << " Privilege " << bar
              << bold << " Operation " << bar
              << bold << " " << std::left << std::setw(40)
              << "Detail" << " " << bar << '\n';
    std::cout << border
              << "├──────┼────────────┼───────────┼───────────┼──────────────────────────────────────────┤\n"
              << reset;
    Operation tmp;
    for (int i = 1; i <= n; i++) {
        int pos = 2 * sizeof(int) + (i - 1) * sizeof(Operation);
        operationManager.read(tmp, pos);
        std::string color = cyan;
        if (tmp.type_ == OperationType::BUY) color = green;
        if (tmp.type_ == OperationType::IMPORT) color = yellow;
        std::string cells[] = {
            std::to_string(i),
            tmp.userID_,
            std::to_string(tmp.privilege_),
            operationName[static_cast<int>(tmp.type_)],
            tmp.detail_[0] == '\0' ? "-" : tmp.detail_
        };
        const int widths[] = {4, 10, 9, 9, 40};
        bool remain = true;
        while (remain) {
            remain = false;
            std::cout << bar;
            for (int j = 0; j < 5; j++) {
                std::string part = cells[j].substr(0, widths[j]);
                cells[j].erase(0, widths[j]);
                if (!cells[j].empty()) remain = true;
                std::cout << ' ';
                if (j == 0) std::cout << gray;
                if (j == 3) std::cout << color;
                if (j == 0 || j == 2) {
                    std::cout << std::right;
                } else {
                    std::cout << std::left;
                }
                std::cout << std::setw(widths[j]) << part << reset << ' ' << bar;
            }
            std::cout << '\n';
        }
    }
    std::cout << border
              << "└──────┴────────────┴───────────┴───────────┴──────────────────────────────────────────┘\n"
              << reset;
    std::cout.flags(oldFlags);
    std::cout.fill(oldFill);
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