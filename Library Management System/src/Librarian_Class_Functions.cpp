#include <iostream>
#include "include/Librarian_Managment_Class.hpp"
#include <string>
using namespace std;

void RegularUsers::setFirstName() {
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

bool RegularUsers::usernameExist(string usernameInput, int choice) {
    bool check = false;
    if (choice == 1) {
        fstream inputFile("Library Management System/CSVs Files/Regular Users/RegularUsers.csv", ios::in);
        if (inputFile.is_open()) {
            string line, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, first_name);
                getline(ss, last_name);
                getline(ss, user_name);
                getline(ss, pass_word);
                if (user_name == usernameInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    else if (choice == 2) {
        fstream inputFile("Library Management System/CSVs Files/Librarians/Librarian.csv", ios::in);
        if (inputFile.is_open()) {
            string line, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, first_name);
                getline(ss, last_name);
                getline(ss, user_name);
                getline(ss, pass_word);
                if (user_name == usernameInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    if (check) {
        return true;
    } else {
        return false;
    }
}

bool RegularUsers::passwordExist(string passwordInput, int choice) {
    bool check = false;
    if (choice == 1) {
        fstream inputFile("Library Management System/CSVs Files/Regular Users/RegularUsers.csv", ios::in);
        if (inputFile.is_open()) {
            string line, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, first_name);
                getline(ss, last_name);
                getline(ss, user_name);
                getline(ss, pass_word);
                if (pass_word == passwordInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    else if (choice == 2) {
        fstream inputFile("Library Management System/CSVs Files/Librarians/Librarian.csv", ios::in);
        if (inputFile.is_open()) {
            string line, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, first_name);
                getline(ss, last_name);
                getline(ss, user_name);
                getline(ss, pass_word);
                if (pass_word == passwordInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    if (check) {
        return true;
    } else {
        return false;
    }
}

