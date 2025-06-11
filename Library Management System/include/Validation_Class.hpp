#pragma once
#include <string>
using namespace std;

class Validation {
    public:
        static bool isValidName(const string& name);
        static bool isValidUserName(const string& username);
        static bool isValidPassword(const string& password);

};