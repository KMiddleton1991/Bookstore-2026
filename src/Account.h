#pragma once
#include "MemoryRiver.h"
#include "BlockList.h"
#include "Log.h"
#include "Error.h"
#include <vector>
#include <cstring>
#include <string>
struct Account {
    char userID_[31] {};
    char username_[31] {};
    char password_[31] {};
    int privilege_ = -1;
};

struct Session {
    Account account_;
    int selectedBook_ = -1;
};

class AccountManager {
private:
    std::vector<Session> LoginStack;
    MemoryRiver<Account> accountManager;
    BlockList<30> userIDManager;
    LogManager& logs;
public:
    explicit AccountManager(LogManager& logs);
    void su(std::string userID, std::string password = "");
    void logout();
    void register_(std::string userID, std::string password, std::string username);
    void passwd(std::string userID, std::string newPassword, std::string currentPassword = "");
    void useradd(std::string userID, std::string password, int privilege, std::string username);
    void delete_(std::string userID);
    friend class BookManager;
    friend class LogManager;

    int getPrivilege() const;
};