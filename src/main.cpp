#include <iostream>
#include <string>
#include "Account.h"
#include "Book.h"
#include "Log.h"
#include "Parser.h"
#include "Error.h"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    LogManager logs;
    AccountManager accounts(logs);
    BookManager books(accounts, logs);
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        Command command(line);
        switch (command.commandType_) {
            case CommandType::EMPTY:
                continue;
            case CommandType::INVALID:
                invalid();
                break;
            case CommandType::EXIT:
                return 0;
            case CommandType::SU:
                accounts.su(command.userID_, command.password_);
                break;
            case CommandType::LOGOUT:
                accounts.logout();
                break;
            case CommandType::REGISTER:
                accounts.register_(command.userID_, command.password_,
                                   command.username_);
                break;
            case CommandType::PASSWD:
                accounts.passwd(command.userID_, command.newPassword_,
                                command.currentPassword_);
                break;
            case CommandType::USERADD:
                accounts.useradd(command.userID_, command.password_,
                                 command.privilege_, command.username_);
                break;
            case CommandType::DELETE:
                accounts.delete_(command.userID_);
                break;
            case CommandType::SHOW:
                books.show(command.type_, command.info_);
                break;
            case CommandType::BUY:
                books.buy(command.isbn_, command.quantity_);
                break;
            case CommandType::SELECT:
                books.select(command.isbn_);
                break;
            case CommandType::MODIFY:
                books.modify(command.isbn_, command.bookName_,
                             command.author_, command.keyword_, command.price_);
                break;
            case CommandType::IMPORT:
                books.import(command.quantity_, command.totalCost_);
                break;
            case CommandType::SHOW_FINANCE:
                logs.showFinance(accounts.getPrivilege(), command.count_);
                break;
            case CommandType::REPORT_FINANCE:
                logs.reportFinance(accounts.getPrivilege());
                break;
            case CommandType::REPORT_EMPLOYEE:
                logs.reportEmployee(accounts.getPrivilege());
                break;
            case CommandType::LOG:
                logs.log(accounts.getPrivilege());
                break;
        }
    }
    return 0;
}