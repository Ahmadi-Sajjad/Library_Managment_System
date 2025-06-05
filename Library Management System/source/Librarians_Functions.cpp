#include <iostream>
#include "include/Librarians_Class.hpp"
#include <string>
using namespace std;

void RegularUsers::setName() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->name = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void RegularUsers::setLastName() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->lastName = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void RegularUsers::setUserName() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->username = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void RegularUsers::setPassword() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->password = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}
