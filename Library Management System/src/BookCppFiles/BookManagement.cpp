#include "include/Book_Management_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <vector>
using namespace std;

int validNumbers(int min, int max) {
    while (true) {
        string input;
        getline(cin, input);
        stringstream ss(input);
        int number;
        if (ss >> number && !(ss >> input)) {
            if (number >= min && number <= max)
                return number;
            else
                cout << "Number out of valid range. Try again: ";
        } else {
            cout << "Invalid input. Please enter a number: ";
        }
    }
}

string DateEditing() {
    bool check = true;
    int year, month, day;
    while (check) {
        string date;
        getline(cin, date);
        stringstream ss(date);
        if (!(ss >> year >> month >> day)) {
            cout << ("Invalid format. Please enter like this: YYYY MM DD\n");
            continue;
        } else if (month > 12 || month < 1) {
            cout << ("Invalid month. Please enter like a number between 1 to 12\n");
            continue;
        } else if (day > 30 || day < 1) {
            cout << ("Invalid day. Please enter like a number between 1 to 30\n");
            continue;
        }
        check = false;
    }
    stringstream formatted;
    formatted << setfill('0') << setw(4) << year << '/' << setw(2) << month << '/' << setw(2) << day;
    return formatted.str();
}

string trueOrFalseEditing() {
    bool check = true;
    string result;
    while (check) {
        getline(cin, result);
        result[0] = toupper(result[0]);
        for (int i = 1; i < result.length(); i++) {
            result[i] = tolower(result[i]);
        }
        if (result != "True" && result != "False") {
            cout << ("Invalid input. Please enter only True or False");
            continue;
        }
        else{
            check = false;
        }
    }
    if (result == "True") {
        return "True";
    } else
        return "False";
}

string textEditing(){
    while (true) {
        string input;
        getline(cin, input);
        try {
            input = trySetText(input);
            return input;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

string numbersEditing(){
    while (true) {
        string input;
        getline(cin, input);
        try {
            input = trySetNumbers(input);
            return input;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Book::setTitle() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->title = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Book::setWriter() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->writer = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Book::setPublicationDate() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->publicationDate = trySetDate(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Book::setPages() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->pages = trySetNumbers(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Book::setSituation() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->situation = trySetTrueOrFalse(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}