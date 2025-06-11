#include "include/Validation_Class.hpp"
#include <regex>

bool Validation::isValidName(const string& name) {
    regex pattern(R"(^[a-zA-Z\s]+$)");
    return regex_match(name, pattern);
}

bool Validation::isValidUserName(const string& username) {
    regex pattern("^.{8,16}$");
    return regex_match(username, pattern);
}

bool Validation::isValidPassword(const string& password) {
    regex pattern(R"(^.{5,}$)");
    return regex_match(password, pattern);
}
