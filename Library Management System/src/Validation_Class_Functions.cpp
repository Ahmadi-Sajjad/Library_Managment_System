#include "include/Validation_Class.hpp"
#include <regex>
#include <sstream>
using namespace std;

bool Validation::isValidString(const string& str) {
    regex pattern(R"(^[a-zA-Z\s\-]+$)");
    return regex_match(str, pattern);
}

bool Validation::isValidUserName(const string& username) {
    regex pattern("^.{5,16}$");
    return regex_match(username, pattern);
}

bool Validation::isValidPassword(const string& password) {
    regex pattern(R"(^.{5,}$)");
    return regex_match(password, pattern);
}

bool Validation::isValidDate(const string& dateStr) {
    regex datePattern(R"(^\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12]\d|3[01])$)");
    
    if (!regex_match(dateStr, datePattern)) {
        return false;
    }

    int year, month, day;
    char dash1, dash2;
    std::stringstream ss(dateStr);
    ss >> year >> dash1 >> month >> dash2 >> day;

    if (dash1 != '-' || dash2 != '-' || ss.fail()) {
        return false;
    }

    if ((month < 1) || (month > 12)) {
        return false;
    }

    time_t now = time(nullptr);
    tm* currentTime = localtime(&now);
    int currentYear = currentTime->tm_year + 1900;
    int currentMonth = currentTime->tm_mon + 1;
    int currentDay = currentTime->tm_mday;

    if (year > currentYear || 
        (year == currentYear && month > currentMonth) || 
        (year == currentYear && month == currentMonth && day > currentDay)) {
        return false;
    }

    return true;
}

bool Validation::isValidLevel(const string& l_level) {
    regex pattern(R"(^10|[1-9]$)");
    return regex_match(l_level, pattern);
}

bool Validation::isValidIssue(const string& issue) {
    regex pattern(R"(^(?:[1-9]|[1-9][0-9]|[1-9][0-9]{2}|1000)$)");
    return regex_match(issue, pattern);
}

bool Validation::isValidPages(const string& page) {
    regex pattern(R"(^\d+$)");
    return regex_match(page, pattern);
}

bool Validation::isValidDouble(const string& str_to_check) {
    regex pattern(R"(^\+?(\d+(\.\d*)?|\.\d+)$)");
    return regex_match(str_to_check, pattern);
}
