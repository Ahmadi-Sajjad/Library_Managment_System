#pragma once

#include <iostream>
#include <string>

using namespace std;

class RegularUsers {
protected:
    string firstName;
    string lastName;
    string username;
    string password;
public:
    void setFirstName(const string &input);

    void setLastName(const string &input);

    void setUserName(const string &input);

    void setPassword(const string &input);

    void reserveBook(const string& userName, const string& type);

    void borrowBook();

    void returnBook();

    void borrowHistory();

    void fineSituation();

    void addGeneralUser(const int& choice);

    void addPrivateUser(const int &choice);

    bool usernameExist(const string &usernameInput, const int &choice);

    bool passwordExist(const string &passwordInput, const int &choice);

};

class Librarians : public RegularUsers, public TextBook, public Magazine, public ReferenceBook {
public:
    void userManagement();

    void fineManagement();

    void logView();

};
