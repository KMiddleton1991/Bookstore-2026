#pragma once
#include "MemoryRiver.h"
#include "BlockList.h"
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
public:
    explicit AccountManager();
    bool su(std::string userID, std::string password = "");
    bool logout();
    bool register_(std::string userID, std::string password, std::string username);
    bool passwd(std::string userID, std::string newPassword, std::string currentPassword = "");
    bool useradd(std::string userID, std::string password, int privilege, std::string username);
    bool delete_(std::string userID);
};