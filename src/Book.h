#pragma once

#include "MemoryRiver.h"
#include "BlockList.h"
#include "Account.h"
#include "Log.h"
#include "Error.h"
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <iomanip>
struct Book {
    char isbn_[21] {};
    char bookName_[61] {};
    char author_[61] {};
    char keyword_[61] {};
    long long price_ = 0; // unit: cents
    int stock_ = 0;
    bool operator<(const Book& other) const {
        return std::strcmp(isbn_, other.isbn_) < 0;
    }
    void print() const {
        std::cout << isbn_ << '\t' << bookName_ << '\t' << author_ << '\t'
                  << keyword_ << '\t' << price_ / 100 << '.' << std::setfill('0')
                  << std::setw(2) << price_ % 100 << '\t' << stock_ << '\n';
    }
};

class BookManager {
private:
    AccountManager& accounts;
    LogManager& logs;
    MemoryRiver<Book> bookManager;
    BlockList<20> isbnManager;
    BlockList<60> bookNameManager;
    BlockList<60> authorManager;
    BlockList<60> keywordManager;
public:
    explicit BookManager(AccountManager& accounts, LogManager& logs)
        : accounts(accounts),
          logs(logs),
          bookManager("book"),
          isbnManager("isbn"),
          bookNameManager("bookName"),
          authorManager("author"),
          keywordManager("keyword") {}
    void show(std::string type = "", std::string info = "");
    void buy(std::string isbn, int quantity);
    void select(std::string isbn);
    void modify(std::string isbn = "", std::string bookName = "",
                std::string author = "", std::string keyword = "",
                long long price = -1);
    void import(int quantity, long long totalCost);
    friend class AccountManager;
    friend class LogManager;
};