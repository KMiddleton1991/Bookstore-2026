#include "Account.h"
AccountManager::AccountManager() : accountManager("account"), userIDManager("userID") {
    if (userIDManager.find("root").empty()) {
        Account root;
        std::strcpy(root.userID_, "root");
        std::strcpy(root.password_, "sjtu");
        std::strcpy(root.username_, "root");
        root.privilege_ = 7;
        int rootIndex = accountManager.write(root);
        userIDManager.insert("root", rootIndex);
    }
}

void AccountManager::su(std::string userID, std::string password) {
    auto result = userIDManager.find(userID);
    if (result.empty()) {
        return invalid();
    }
    int tmpIndex = result.front();
    Account tmpAccount;
    Account curAccount;
    if (!LoginStack.empty()) {
        curAccount = LoginStack.back().account_;
    }
    accountManager.read(tmpAccount, tmpIndex);
    if (curAccount.privilege_ <= tmpAccount.privilege_ && password != tmpAccount.password_) {
        return invalid();
    }
    if (curAccount.privilege_ > tmpAccount.privilege_ && password != "" && password != tmpAccount.password_) {
        return invalid();
    }
    LoginStack.push_back({tmpAccount, -1});
    return;
}

void AccountManager::logout() {
    if (LoginStack.empty()) {
            return invalid();
    }
    if (LoginStack.back().account_.privilege_ < 1) {
        return invalid();
    }
    LoginStack.pop_back();
    return;
}

void AccountManager::register_(std::string userID, std::string password, std::string username) {
    auto result = userIDManager.find(userID);
    if (!result.empty()) {
        return invalid();
    }
    Account newAccount;
    std::strcpy(newAccount.userID_, userID.c_str());
    std::strcpy(newAccount.password_, password.c_str());
    std::strcpy(newAccount.username_, username.c_str());
    newAccount.privilege_ = 1;
    int newValue = accountManager.write(newAccount);
    userIDManager.insert(userID, newValue);
    return;
}

void AccountManager::passwd(std::string userID, std::string newPassword, std::string currentPassword) {
    if (LoginStack.empty()) return invalid();
    const Account& curAccount = LoginStack.back().account_;
    if (curAccount.privilege_ < 1) {
        return invalid();
    }
    auto result = userIDManager.find(userID);
    if (result.empty()) {
        return invalid();
    }
    int targetIndex = result.front();
    Account targetAccount;
    accountManager.read(targetAccount, targetIndex);
    if (curAccount.privilege_ != 7 && targetAccount.password_ != currentPassword) {
        return invalid();
    }
    if (curAccount.privilege_ == 7 && currentPassword != "" && targetAccount.password_ != currentPassword) {
        return invalid();
    }
    std::strcpy(targetAccount.password_, newPassword.c_str());
    accountManager.update(targetAccount, targetIndex);
    return;
}

void AccountManager::useradd(std::string userID, std::string password, int privilege, std::string username) {
    if (LoginStack.empty()) return invalid();
    const Account& curAccount = LoginStack.back().account_;
    if (curAccount.privilege_ < 3) {
        return invalid();
    }
    if (privilege >= curAccount.privilege_) {
        return invalid();
    }
    auto result = userIDManager.find(userID);
    if (!result.empty()) {
        return invalid();
    }
    Account newAccount;
    std::strcpy(newAccount.userID_, userID.c_str());
    std::strcpy(newAccount.password_, password.c_str());
    std::strcpy(newAccount.username_, username.c_str());
    newAccount.privilege_ = privilege;
    int newValue = accountManager.write(newAccount);
    userIDManager.insert(userID, newValue);
    return;
}

void AccountManager::delete_(std::string userID) {
    if (LoginStack.empty()) return invalid();
    const Account& curAccount = LoginStack.back().account_;
    if (curAccount.privilege_ < 7) {
        return invalid();
    }
    auto result = userIDManager.find(userID);
    if (result.empty()) {
        return invalid();
    }
    for (const auto& i : LoginStack) {
        if (i.account_.userID_ == userID) {
            return invalid();
        }
    }
    int targetIndex = result.front();
    userIDManager.erase(userID, targetIndex);
    accountManager.Delete(targetIndex);
    return;
}
