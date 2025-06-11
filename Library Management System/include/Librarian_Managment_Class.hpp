#pragma once

#include <iostream>
#include <string>

using namespace std;

string trySetName(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only alphabets");
    }
    if (input.length() > 30) {
        throw InvalidInput("Invalid input. Please enter less characters (maximum is 30)");
    }
    for (char item: input) {
        if (!isalpha(item) || isspace(item)) {
            throw InvalidInput("Invalid input. Please enter only alphabets.");
        }
    }
    return input;
}

string trySetUserName(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only numbers");
    }
    if (input.length() > 5) {
        throw InvalidInput("Invalid input. Please enter less numbers (maximum is 5)");
    }
    for (char item: input) {
        if (!isdigit(item)) {
            throw InvalidInput("Invalid input. Please enter only numbers.");
        }
    }
    return input;
}

string trySetPassword(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only numbers");
    }
    if (input.length() > 5) {
        throw InvalidInput("Invalid input. Please enter less numbers (maximum is 5)");
    }
    for (char item: input) {
        if (!isdigit(item)) {
            throw InvalidInput("Invalid input. Please enter only numbers.");
        }
    }
    return input;
}

class RegularUsers {
protected:
    string name;
    string lastName;
    string username;
    string password;
public:
    void setFirstName();

    void setLastName();

    void setUserName();

    void setPassword();

    void reserveBook();

    void borrowBook();

    void returnBook();

    void borrowHistory();

    void fineSituation();

    void addGeneralUser() {
        setFirstName();
        setLastName();
        setUserName();
        setLastName();
    }

    static bool usernameExist(string usernameInput, int choice);

    static bool passwordExist(string passwordInput, int choice);

};

class Librarians : public RegularUsers, public TextBook, public Magazine, public ReferenceBook {
public:
    void userManagement();

    void fineManagement();

    void logView();

};
