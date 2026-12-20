#include "Parser.h"
#include <sstream>
#include <set>
#include <climits>
bool Command::checkUserID(const std::string& str) {
    if (str.empty() || str.size() > 30) return false;
    for (char c : str) {
        if (c >= '0' && c <= '9') continue;
        if (c >= 'a' && c <= 'z') continue;
        if (c >= 'A' && c <= 'Z') continue;
        if (c == '_') continue;
        return false;
    }
    return true;
}

bool Command::checkUsername(const std::string& str) {
    if (str.empty() || str.size() > 30) return false;
    for (char c : str) {
        if (c < 33 || c > 126) return false;
    }
    return true;
}

bool Command::checkISBN(const std::string& str) {
    if (str.empty() || str.size() > 20) return false;
    for (char c : str) {
        if (c < 33 || c > 126) return false;
    }
    return true;
}

bool Command::checkBookName(const std::string& str) {
    if (str.empty() || str.size() > 60) return false;
    for (char c : str) {
        if (c < 33 || c > 126 || c == '"') return false;
    }
    return true;
}

bool Command::checkKeyword(const std::string& str) {
    if (!checkBookName(str) || str.back() == '|') return false;
    std::istringstream input(str);
    std::set<std::string> keywords;
    std::string tmp;
    while (std::getline(input, tmp, '|')) {
        if (tmp.empty() || keywords.count(tmp)) return false;
        keywords.insert(tmp);
    }
    return true;
}

bool Command::parseInteger(const std::string& str, int& value) {
    if (str.empty() || str.size() > 10) return false;
    long long tmp = 0;
    for (char c : str) {
        if (c < '0' || c > '9') return false;
        tmp = tmp * 10 + c - '0';
    }
    if (tmp > INT_MAX) return false;
    value = tmp;
    return true;
}

bool Command::parseMoney(const std::string& str, long long& value) {
    if (str.empty() || str.size() > 13) return false;
    if (str.front() == '.' || str.back() == '.') return false;
    long long tmp = 0;
    bool hasDot = false;
    int cnt = 0;
    for (char c : str) {
        if (c == '.') {
            if (hasDot) return false;
            hasDot = true;
            continue;
        }
        if (c < '0' || c > '9') return false;
        tmp = tmp * 10 + c - '0';
        if (hasDot) cnt++;
    }
    if (cnt > 2) return false;
    if (cnt == 0) tmp *= 100;
    if (cnt == 1) tmp *= 10;
    value = tmp;
    return true;
}

bool Command::parseOption(const std::string& str, std::string& type, std::string& value) {
    if (str.empty() || str[0] != '-') return false;
    if (str.find("=") == std::string::npos) return false;
    auto pos = str.find("=");
    type = str.substr(1, pos - 1);
    value = str.substr(pos + 1);
    if (type == "ISBN" || type == "price") return true;
    if (type == "name" || type == "author" || type == "keyword") {
        if (value.size() < 3) return false;
        if (value.front() != '"' || value.back() != '"') return false;
        value = value.substr(1, value.size() - 2);
        return true;
    }
    return false;
}

Command::Command(const std::string& line) {
    for (char c : line) {
        if (c < 32 || c > 126) return;
    }
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string tmp;
    while (input >> tmp) {
        tokens.push_back(tmp);
        if (tokens.size() > 6) {
            commandType_ = CommandType::INVALID;
            return;
        }
    }
    if (tokens.empty()) {
        commandType_ = CommandType::EMPTY;
        return;
    }
    if (tokens[0] == "quit" || tokens[0] == "exit") {
        if (tokens.size() != 1) return;
        commandType_ = CommandType::EXIT;
        return;
    }
    if (tokens[0] == "su") {
        if (tokens.size() != 2 && tokens.size() != 3) return;
        if (!checkUserID(tokens[1])) return;
        userID_ = tokens[1];
        if (tokens.size() == 3) {
            if (!checkUserID(tokens[2])) return;
            password_ = tokens[2];
        }
        commandType_ = CommandType::SU;
        return;
    }
    if (tokens[0] == "logout") {
        if (tokens.size() != 1) return;
        commandType_ = CommandType::LOGOUT;
        return;
    }
    if (tokens[0] == "register") {
        if (tokens.size() != 4) return;
        if (!checkUserID(tokens[1])) return;
        if (!checkUserID(tokens[2])) return;
        if (!checkUsername(tokens[3])) return;
        userID_ = tokens[1];
        password_ = tokens[2];
        username_ = tokens[3];
        commandType_ = CommandType::REGISTER;
        return;
    }
    if (tokens[0] == "passwd") {
        if (tokens.size() != 3 && tokens.size() != 4) return;
        if (!checkUserID(tokens[1])) return;
        if (!checkUserID(tokens[2])) return;
        userID_ = tokens[1];
        if (tokens.size() == 3) {
            newPassword_ = tokens[2];
        } else {
            if (!checkUserID(tokens[3])) return;
            currentPassword_ = tokens[2];
            newPassword_ = tokens[3];
        }
        commandType_ = CommandType::PASSWD;
        return;
    }
    if (tokens[0] == "useradd") {
        if (tokens.size() != 5) return;
        if (!checkUserID(tokens[1])) return;
        if (!checkUserID(tokens[2])) return;
        if (tokens[3] != "1" && tokens[3] != "3" && tokens[3] != "7") return;
        if (!checkUsername(tokens[4])) return;
        userID_ = tokens[1];
        password_ = tokens[2];
        privilege_ = tokens[3][0] - '0';
        username_ = tokens[4];
        commandType_ = CommandType::USERADD;
        return;
    }
    if (tokens[0] == "delete") {
        if (tokens.size() != 2) return;
        if (!checkUserID(tokens[1])) return;
        userID_ = tokens[1];
        commandType_ = CommandType::DELETE;
        return;
    }
    if (tokens[0] == "show") {
        if (tokens.size() == 1) {
            commandType_ = CommandType::SHOW;
            return;
        }
        if (tokens[1] == "finance") {
            if (tokens.size() > 3) return;
            if (tokens.size() == 3) {
                if (!parseInteger(tokens[2], count_)) return;
            }
            commandType_ = CommandType::SHOW_FINANCE;
            return;
        }
        if (tokens.size() != 2) return;
        if (!parseOption(tokens[1], type_, info_)) return;
        if (type_ == "ISBN") {
            if (!checkISBN(info_)) return;
        } else if (type_ == "name" || type_ == "author") {
            if (!checkBookName(info_)) return;
        } else if (type_ == "keyword") {
            if (!checkKeyword(info_)) return;
            if (info_.find('|') != std::string::npos) return;
        } else {
            return;
        }
        commandType_ = CommandType::SHOW;
        return;
    }
    if (tokens[0] == "buy") {
        if (tokens.size() != 3) return;
        if (!checkISBN(tokens[1])) return;
        if (!parseInteger(tokens[2], quantity_)) return;
        isbn_ = tokens[1];
        commandType_ = CommandType::BUY;
        return;
    }
    if (tokens[0] == "select") {
        if (tokens.size() != 2) return;
        if (!checkISBN(tokens[1])) return;
        isbn_ = tokens[1];
        commandType_ = CommandType::SELECT;
        return;
    }
    if (tokens[0] == "modify") {
        if (tokens.size() < 2) return;
        for (size_t i = 1; i < tokens.size(); i++) {
            std::string type, value;
            if (!parseOption(tokens[i], type, value)) return;
            if (type == "ISBN") {
                if (!isbn_.empty()) return;
                if (!checkISBN(value)) return;
                isbn_ = value;
            } else if (type == "name") {
                if (!bookName_.empty()) return;
                if (!checkBookName(value)) return;
                bookName_ = value;
            } else if (type == "author") {
                if (!author_.empty()) return;
                if (!checkBookName(value)) return;
                author_ = value;
            } else if (type == "keyword") {
                if (!keyword_.empty()) return;
                if (!checkKeyword(value)) return;
                keyword_ = value;
            } else if (type == "price") {
                if (price_ != -1) return;
                if (!parseMoney(value, price_)) return;
            }
        }
        commandType_ = CommandType::MODIFY;
        return;
    }
    if (tokens[0] == "import") {
        if (tokens.size() != 3) return;
        if (!parseInteger(tokens[1], quantity_)) return;
        if (!parseMoney(tokens[2], totalCost_)) return;
        commandType_ = CommandType::IMPORT;
        return;
    }
    if (tokens[0] == "report") {
        if (tokens.size() != 2) return;
        if (tokens[1] == "finance") {
            commandType_ = CommandType::REPORT_FINANCE;
        } else if (tokens[1] == "employee") {
            commandType_ = CommandType::REPORT_EMPLOYEE;
        }
        return;
    }
    if (tokens[0] == "log") {
        if (tokens.size() != 1) return;
        commandType_ = CommandType::LOG;
        return;
    }
}