#pragma once
#define BOOK_H

#include <iostream>
#include <string>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

class InvalidInput : public exception {
private:
    string message;
public:
    InvalidInput(string message) : message(message) {}

    const char *what() const noexcept override {
        return message.c_str();
    }
};

string trySetText(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only alphabets");
    }
    if (input.length() > 30) {
        throw InvalidInput("Invalid input. Please enter less characters (maximum is 30)");
    }
    for (char item: input) {
        if (!isalpha(item) && !isspace(item)) {
            throw InvalidInput("Invalid input. Please enter only alphabets.");
        }
    }
    return input;
}

string trySetNumbers(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only numbers");
    }
    if (input.length() > 5) {
        throw InvalidInput("Invalid input. Please enter less numbers (maximum is 5)");
    }
    for (char item: input) {
        if (!isdigit(item) && !isspace(item)) {
            throw InvalidInput("Invalid input. Please enter only numbers.");
        }
    }
    return input;
}

string trySetDate(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only numbers");
    }
    if (input.length() > 10) {
        throw InvalidInput("Invalid input. Please enter less numbers (maximum is 10)");
    }
    for (char item: input) {
        if (!isdigit(item) && !isspace(item)) {
            throw InvalidInput("Invalid input. Please enter only numbers.");
        }
    }

    stringstream ss(input);
    int year, month, day;
    if (!(ss >> year >> month >> day)) {
        throw InvalidInput("Invalid format. Please enter like this: YYYY MM DD");
    }
    if (month > 12 || month < 1) {
        throw InvalidInput("Invalid month. Please enter like a number between 1 to 12");
    }
    if (day > 30 || day < 1) {
        throw InvalidInput("Invalid day. Please enter like a number between 1 to 30");
    }
    return input;
}

bool trySeTrueOrFalse(const string &input) {
    if (input.empty()) {
        throw InvalidInput("Invalid input. Input cannot be empty. Please enter only True or False");
    }
    if (input.length() > 5) {
        throw InvalidInput("Invalid input. Please enter less characters (maximum is 5)");
    }
    string result = input;
    result[0] = toupper(result[0]);
    for (int i = 1; i < result.length(); i++) {
        result[i] = tolower(result[i]);
    }
    if (result != "True" && result != "False") {
        throw InvalidInput("Invalid input. Please enter only True or False");
    }
    if (result == "True")
        return true;
    else
        return false;
}

class Book {
protected:
    string title;
    string writer;
    string category;
    string publicationDate;
    string pages;
    int view = 0;
    int borrow = 0;
    bool situation;
    static int bookID;
public:

    static void setBookID() {
        bookID++;
    }

    void setTitle();

    void setWriter();

    virtual void setCategory() = 0;

    void setPublicationDate();

    void setPages();

    void setSituation();

    virtual void addBook() = 0;

    virtual void deleteBook() = 0;
};

int Book::bookID = -1;

class TextBook : public Book {
private:
    string level;
    string major;
public:

    void setCategory() override;

    void setLevel();

    void setMajor();

    void addBook() override;

    void deleteBook() override;

};


class Magazine : public Book {
private:
    string issue;
public:
    void setCategory() override;

    void setIssue();

    void addBook() override;

    void deleteBook() override;
};

class ReferenceBook : public Book {
private:
    bool borrowPossibility = false;
public:
    void setCategory() override;

    void addBook() override;

    void deleteBook() override;
};