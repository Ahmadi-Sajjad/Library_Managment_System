#pragma once
#include <iostream>
#include <string>
#include "BookManagement.hpp"
using namespace std;


class RegularUsers {
protected:
    string name;
    string lastName;
    string username;
    string password;
public:
    void setName();

    void setLastName();

    void setUserName();

    void setPassword();

    void reserveBook();

    void borrowBook();

    void returnBook();

    void borrowHistory();

    void fineSituation();

};

class Librarians: public RegularUsers, public TextBook, public Magazine, public ReferenceBook{
public:
    void userManagement();

    void fineManagement();

    void logView();
};

