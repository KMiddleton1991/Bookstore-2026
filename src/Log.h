#pragma once
#include "MemoryRiver.h"
#include <string>
#include <cstring>

enum class TransactionType {
    BUY, IMPORT
};
struct Transaction {
    TransactionType type_ = TransactionType::BUY;
    char userID_[31] {};
    char isbn_[21] {};
    int quantity_ = -1;
    long long sum_ = -1; // unit: cents
    long long totalIncome_ = 0; // unit: cents
    long long totalExpense_ = 0; //unit: cents
};

enum class OperationType {
    SU,
    LOGOUT,
    REGISTER,
    PASSWD,
    USERADD,
    DELETE,
    BUY,
    SELECT,
    MODIFY,
    IMPORT
};
struct Operation {
    OperationType type_ = OperationType::SU;
    char userID_[31] {};
    int privilege_ = -1;
    char detail_[300] {};
};

class LogManager {
private:
    MemoryRiver<Transaction> transactionManager;
    MemoryRiver<Operation> operationManager;
public:
    explicit LogManager();
    void showFinance(int privilege, int count = -1);
    void reportFinance(int privilege);
    void reportEmployee(int privilege);
    void log(int privilege);
    void addOperation(OperationType type,
                      std::string userID,
                      int privilege,
                      std::string detail = "");
    void addTransaction(TransactionType type,
                        std::string userID,
                        std::string isbn,
                        int quantity,
                        long long sum);
};