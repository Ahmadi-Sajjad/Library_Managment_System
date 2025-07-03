#pragma once
#include <string>
using namespace std;

class Validation {
    public:
        static bool isValidString(const string& str);
        static bool isValidUserName(const string& username);
        static bool isValidPassword(const string& password);
        static bool isValidDate(const string& dateStr);
        static bool isValidLevel(const string& l_level);
        static bool isValidIssue(const string& issue);
        static bool isValidPages(const string& page);
        static bool isValidDouble(const string& str_to_check);
};
