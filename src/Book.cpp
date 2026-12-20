#include "Book.h"
#include <algorithm>
#include <sstream>
void BookManager::show(std::string type, std::string info) {
    if (accounts.LoginStack.empty()) return invalid();
    if (accounts.LoginStack.back().account_.privilege_ < 1) {
        return invalid();
    }
    if (type == "ISBN") {
        if (info == "") {
            return invalid();
        }
        auto result = isbnManager.find(info);
        if (result.empty()) {
            std::cout << "\n";
            return;
        }
        Book targetBook;
        bookManager.read(targetBook, result.front());
        targetBook.print();
        return;
    } else if (type == "name" || type == "author" || type == "keyword") {
        if (info == "") {
            return invalid();
        }
        BlockList<60>* manager = nullptr;
        if (type == "name") {
            manager = &bookNameManager;
        } else if (type == "author") {
            manager = &authorManager;
        } else {
            manager = &keywordManager;
        }
        auto result = manager->find(info);
        if (result.empty()) {
            std::cout << "\n";
            return;
        }
        std::vector<Book> targetBooks;
        for (auto& i : result) {
            Book tmpBook;
            bookManager.read(tmpBook, i);
            targetBooks.push_back(tmpBook);
        }
        std::sort(targetBooks.begin(), targetBooks.end());
        for (auto& targetBook : targetBooks) {
            targetBook.print();
        }
        return;
    } else if (type == "") {
        int pos;
        isbnManager.blocks.get_info(pos, 1);
        if (pos == 0) {
            std::cout << '\n';
            return;
        }
        BlockList<20>::Block tmp;
        while (pos != -1) {
            isbnManager.blocks.read(tmp, pos);
            for (int i = 0; i < tmp.size; i++) {
                int index = tmp.block[i].value;
                Book targetBook;
                bookManager.read(targetBook, index);
                targetBook.print();
            }
            pos = tmp.next;
        }
        return;
    }
}

void BookManager::buy(std::string isbn, int quantity) {
    if (accounts.LoginStack.empty()) return invalid();
    auto& curAccount = accounts.LoginStack.back().account_;
    if (curAccount.privilege_ < 1) {
        return invalid();
    }
    if (quantity <= 0) return invalid();
    auto result = isbnManager.find(isbn);
    if (result.empty()) return invalid();
    int pos = result.front();
    Book targetBook;
    bookManager.read(targetBook, pos);
    if (quantity > targetBook.stock_) return invalid();
    long long sum = targetBook.price_ * quantity;
    targetBook.stock_ -= quantity;
    bookManager.update(targetBook, pos);
    std::cout << sum / 100 << '.' << std::setfill('0')
              << std::setw(2) << sum % 100 << '\n';
    logs.addTransaction(TransactionType::BUY,
                        curAccount.userID_, isbn, quantity, sum);
    std::ostringstream detail;
    detail << "ISBN=" << isbn << " quantity=" << quantity
           << " total=" << sum / 100 << '.'
           << std::setfill('0') << std::setw(2) << sum % 100;
    logs.addOperation(OperationType::BUY, curAccount.userID_,
                      curAccount.privilege_, detail.str());
}

void BookManager::select(std::string isbn) {
    if (accounts.LoginStack.empty()) return invalid();
    auto& curSession = accounts.LoginStack.back();
    if (curSession.account_.privilege_ < 3) {
        return invalid();
    }
    auto result = isbnManager.find(isbn);
    if (!result.empty()) {
        curSession.selectedBook_ = result.front();
    } else {
        Book newBook;
        std::strcpy(newBook.isbn_, isbn.c_str());
        int pos = bookManager.write(newBook);
        isbnManager.insert(isbn, pos);
        curSession.selectedBook_= pos;
    }
    logs.addOperation(OperationType::SELECT, curSession.account_.userID_,
                  curSession.account_.privilege_, "ISBN=" + isbn);
    return;
}

void BookManager::modify(std::string isbn, std::string bookName,
                         std::string author, std::string keyword,
                         long long price) {
    if (accounts.LoginStack.empty()) return invalid();
    auto& curSession = accounts.LoginStack.back();
    if (curSession.account_.privilege_ < 3) {
        return invalid();
    }
    if (curSession.selectedBook_ == -1) {
        return invalid();
    }
    int pos = curSession.selectedBook_;
    Book targetBook;
    bookManager.read(targetBook, pos);
    std::string oldISBN = targetBook.isbn_;
    if (!isbn.empty() && !isbnManager.find(isbn).empty()) {
        return invalid();
    }
    if (!isbn.empty()) {
        isbnManager.erase(targetBook.isbn_, pos);
        isbnManager.insert(isbn, pos);
        std::strcpy(targetBook.isbn_, isbn.c_str());
    }
    if (!bookName.empty()) {
        if (targetBook.bookName_[0] != '\0') {
            bookNameManager.erase(targetBook.bookName_, pos);
        }
        bookNameManager.insert(bookName, pos);
        std::strcpy(targetBook.bookName_, bookName.c_str());
    }
    if (!author.empty()) {
        if (targetBook.author_[0] != '\0') {
            authorManager.erase(targetBook.author_, pos);
        }
        authorManager.insert(author, pos);
        std::strcpy(targetBook.author_, author.c_str());
    }
    if (!keyword.empty()) {
        std::string tmp;
        if (targetBook.keyword_[0] != '\0') {
            std::istringstream oldKeywords(targetBook.keyword_);
            while (std::getline(oldKeywords, tmp, '|')) {
                keywordManager.erase(tmp, pos);
            }
        }
        std::istringstream newKeywords(keyword);
        while (std::getline(newKeywords, tmp, '|')) {
            keywordManager.insert(tmp, pos);
        }
        std::strcpy(targetBook.keyword_, keyword.c_str());
    }
    if (price != -1) {
        targetBook.price_ = price;
    }
    bookManager.update(targetBook, pos);
    std::ostringstream detail;
    detail << "ISBN=" << oldISBN;
    if (!isbn.empty()) detail << " newISBN=" << isbn;
    if (!bookName.empty()) detail << " name=" << bookName;
    if (!author.empty()) detail << " author=" << author;
    if (!keyword.empty()) detail << " keyword=" << keyword;
    if (price != -1) {
        detail << " price=" << price / 100 << '.'
               << std::setfill('0') << std::setw(2) << price % 100;
    }
    logs.addOperation(OperationType::MODIFY, curSession.account_.userID_,
                      curSession.account_.privilege_, detail.str());
    return;
}

void BookManager::import(int quantity, long long totalCost) {
    if (accounts.LoginStack.empty()) return invalid();
    const auto& curSession = accounts.LoginStack.back();
    if (curSession.account_.privilege_ < 3) {
        return invalid();
    }
    if (curSession.selectedBook_ == -1) {
        return invalid();
    }
    if (quantity <= 0 || totalCost <= 0) {
        return invalid();
    }
    int pos = curSession.selectedBook_;
    Book targetBook;
    bookManager.read(targetBook, pos);
    targetBook.stock_ += quantity;
    bookManager.update(targetBook, pos);
    logs.addTransaction(TransactionType::IMPORT, curSession.account_.userID_,
                        targetBook.isbn_, quantity, totalCost);
    std::ostringstream detail;
    detail << "ISBN=" << targetBook.isbn_ << " quantity=" << quantity
           << " cost=" << totalCost / 100 << '.'
           << std::setfill('0') << std::setw(2) << totalCost % 100;
    logs.addOperation(OperationType::IMPORT, curSession.account_.userID_,
                      curSession.account_.privilege_, detail.str());
}