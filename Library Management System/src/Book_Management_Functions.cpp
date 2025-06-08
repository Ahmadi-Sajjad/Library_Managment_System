#include "include/Book_Management_Functions.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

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
            this->situation = trySeTrueOrFalse(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void TextBook::setCategory() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->category = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void TextBook::setLevel() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->level = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void TextBook::setMajor() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->major = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void TextBook::addBook() {
    Book::setBookID();
    cout << "Enter Book Title: ";
    setTitle();
    cout << "Enter Book Writer: ";
    setWriter();
    cout << "Enter Book Category: ";
    setCategory();
    cout << "Enter Book Publication Date: ";
    setPublicationDate();
    cout << "Enter Book Pages: ";
    setPages();
    cout << "Enter Book Situation: ";
    setSituation();
    cout << "Enter Book Level: ";
    setLevel();
    cout << "Enter Book Major: ";
    setMajor();

    fstream outputFile("AddTextBook.csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("AddTextBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left << setw(10) << "Book ID"
                          << setw(11) << "Title"
                          << setw(11) << "Writer"
                          << setw(15) << "Category"
                          << setw(20) << "PublicationDate"
                          << setw(10) << "Pages"
                          << setw(15) << "Situation"
                          << setw(13) << "Level"
                          << setw(12) << "Major"
                          << setw(10) << "View"
                          << setw(10) << "Borrow" << '\n';
            outputFileAdd << string(133, '-') << '\n';
        }
        outputFileAdd << left << setw(10) << bookID
                      << setw(11) << title
                      << setw(11) << writer
                      << setw(15) << category
                      << setw(20) << publicationDate
                      << setw(10) << pages
                      << setw(15) << (situation ? "True" : "False")
                      << setw(13) << level
                      << setw(12) << major
                      << setw(10) << view
                      << setw(10) << borrow << '\n';
        outputFileAdd.close();
    }

    cout << "Book added with below info : " << '\n';
    cout << left << setw(10) << "Book ID"
         << setw(11) << "Title"
         << setw(11) << "Writer"
         << setw(15) << "Category"
         << setw(20) << "PublicationDate"
         << setw(10) << "Pages"
         << setw(15) << "Situation"
         << setw(13) << "Level"
         << setw(12) << "Major"
         << setw(10) << "View"
         << setw(10) << "Borrow" << '\n';

    cout << string(133, '-') << '\n';

    cout << left << setw(10) << bookID
         << setw(11) << title
         << setw(11) << writer
         << setw(15) << category
         << setw(20) << publicationDate
         << setw(10) << pages
         << setw(15) << (situation ? "True" : "False")
         << setw(13) << level
         << setw(12) << major
         << setw(10) << view
         << setw(10) << borrow << '\n';
}

void TextBook::deleteBook() {}

void Magazine::setCategory() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->category = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Magazine::setIssue() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->issue = trySetNumbers(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Magazine::addBook() {
    Book::setBookID();
    cout << "Enter Book Title: ";
    setTitle();
    cout << "Enter Book Writer: ";
    setWriter();
    cout << "Enter Book Category: ";
    setCategory();
    cout << "Enter Book Publication Date: ";
    setPublicationDate();
    cout << "Enter Book Pages: ";
    setPages();
    cout << "Enter Book Situation: ";
    setSituation();
    cout << "Enter Book Issue: ";
    setIssue();

    fstream outputFile("AddMagazine.csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("AddMagazine.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left << setw(10) << "Book ID"
                          << setw(11) << "Title"
                          << setw(11) << "Writer"
                          << setw(15) << "Category"
                          << setw(20) << "PublicationDate"
                          << setw(10) << "Pages"
                          << setw(15) << "Situation"
                          << setw(12) << "Issue"
                          << setw(10) << "View"
                          << setw(10) << "Borrow" << '\n';
            outputFileAdd << string(120, '-') << '\n';
        }
        outputFileAdd << left << setw(10) << bookID
                      << setw(11) << title
                      << setw(11) << writer
                      << setw(15) << category
                      << setw(20) << publicationDate
                      << setw(10) << pages
                      << setw(15) << (situation ? "True" : "False")
                      << setw(12) << issue
                      << setw(10) << view
                      << setw(10) << borrow << '\n';
        outputFileAdd.close();
    }

    cout << "Book added with below info : " << '\n';
    cout << left << setw(10) << "Book ID"
         << setw(11) << "Title"
         << setw(11) << "Writer"
         << setw(15) << "Category"
         << setw(20) << "PublicationDate"
         << setw(10) << "Pages"
         << setw(15) << "Situation"
         << setw(12) << "Issue"
         << setw(10) << "View"
         << setw(10) << "Borrow" << '\n';

    cout << string(120, '-') << '\n';

    cout << left << setw(10) << bookID
         << setw(11) << title
         << setw(11) << writer
         << setw(15) << category
         << setw(20) << publicationDate
         << setw(10) << pages
         << setw(15) << (situation ? "True" : "False")
         << setw(12) << issue
         << setw(10) << view
         << setw(10) << borrow << '\n';
}

void Magazine::deleteBook() {}

void ReferenceBook::setCategory() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->category = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void ReferenceBook::addBook() {
    Book::setBookID();
    cout << "Enter Book Title: ";
    setTitle();
    cout << "Enter Book Writer: ";
    setWriter();
    cout << "Enter Book Category: ";
    setCategory();
    cout << "Enter Book Publication Date: ";
    setPublicationDate();
    cout << "Enter Book Pages: ";
    setPages();
    cout << "Enter Book Situation: ";
    setSituation();

    fstream outputFile("AddReferenceBook.csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("AddReferenceBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left << setw(10) << "Book ID"
                          << setw(11) << "Title"
                          << setw(11) << "Writer"
                          << setw(15) << "Category"
                          << setw(20) << "PublicationDate"
                          << setw(10) << "Pages"
                          << setw(15) << "Situation"
                          << setw(12) << "borrowPossibility" << '\n';

            outputFileAdd << string(109, '-') << '\n';
        }
        outputFileAdd << left << setw(10) << bookID
                      << setw(11) << title
                      << setw(11) << writer
                      << setw(15) << category
                      << setw(20) << publicationDate
                      << setw(10) << pages
                      << setw(15) << (situation ? "True" : "False")
                      << setw(12) << "False" << '\n';
        outputFileAdd.close();
    }

    cout << "Book added with below info : " << '\n';
    cout << left << setw(10) << "Book ID"
            << setw(11) << "Title"
            << setw(11) << "Writer"
            << setw(15) << "Category"
            << setw(20) << "PublicationDate"
            << setw(10) << "Pages"
            << setw(15) << "Situation"
            << setw(12) << "borrowPossibility" << '\n';

    cout << string(109, '-') << '\n';

    cout << left << setw(10) << bookID
         << setw(11) << title
         << setw(11) << writer
         << setw(15) << category
         << setw(20) << publicationDate
         << setw(10) << pages
         << setw(15) << (situation ? "True" : "False")
         << setw(12) << "False" << '\n';
}

void ReferenceBook::deleteBook() {}

