#pragma once
#include <string>
#include <vector>

enum class CommandType {
    EMPTY,
    INVALID,
    EXIT,
    SU,
    LOGOUT,
    REGISTER,
    PASSWD,
    USERADD,
    DELETE,
    SHOW,
    BUY,
    SELECT,
    MODIFY,
    IMPORT,
    SHOW_FINANCE,
    REPORT_FINANCE,
    REPORT_EMPLOYEE,
    LOG
};

class Command {
private:
    bool checkUserID(const std::string& str);
    bool checkUsername(const std::string& str);
    bool checkISBN(const std::string& str);
    bool checkBookName(const std::string& str);
    bool checkKeyword(const std::string& str);
    bool parseInteger(const std::string& str, int& value);
    bool parseMoney(const std::string& str, long long& value);
    bool parseOption(const std::string& str, std::string& type, std::string& value);
public:
    CommandType commandType_ = CommandType::INVALID;
    // Account
    std::string userID_;
    std::string password_;
    std::string username_;
    std::string currentPassword_;
    std::string newPassword_;
    int privilege_ = -1;
    // Book
    std::string isbn_;
    std::string bookName_;
    std::string author_;
    std::string keyword_;
    std::string type_;
    std::string info_;
    int quantity_ = -1;
    long long price_ = -1;
    long long totalCost_ = -1;
    // Log
    int count_ = -1;
    explicit Command(const std::string& line);
};