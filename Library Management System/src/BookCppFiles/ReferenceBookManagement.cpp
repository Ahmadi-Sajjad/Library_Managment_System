#include "include/Book_Management_Class.hpp"
#include "ui_mainwindow.h"
#include "Mainwindow_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
using namespace std;

string cleanString(const string &s);

/*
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
    while (check) {
        string result;
        getline(cin, result);
        result[0] = toupper(result[0]);
        for (int i = 1; i < result.length(); i++) {
            result[i] = tolower(result[i]);
        }
        if (result != "True" && result != "False") {
            cout << ("Invalid input. Please enter only True or False");
            continue;
        }
        if (result == "True") {
            return "True";
        } else
            return "False";
    }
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
*/


bool ReferenceBook::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);

    fstream outputFile("CSVs Files/Book/AddReferenceBook.csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddReferenceBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left << setw(10) << "Book ID"
                          << setw(11) << "Title"
                          << setw(11) << "Writer"
                          << setw(15) << "Category"
                          << setw(20) << "PublicationDate"
                          << setw(10) << "Pages"
                          << setw(15) << "Available"
                          << setw(10) << "View"
                          << setw(10) << "Borrow" << '\n';

            outputFileAdd << string(109, '-') << '\n';
        }
        outputFileAdd << left << setw(10) << (bookID + ",")
                      << setw(11) << (title + ",")
                      << setw(11) << (writer + ",")
                      << setw(15) << (category + ",")
                      << setw(20) << (publicationDate + ",")
                      << setw(10) << (pages + ",")
                      << setw(15) << (situation ? "YES" : "NO") + string(",")
                      << setw(10) << (to_string(view) + ",")
                      << setw(10) << (to_string(borrow) + ",") << '\n';
        outputFileAdd.close();
        return true;
    } else { return false; }
}

bool ReferenceBook::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow) {
    bool pass = false;

    std::fstream inputFile_R("CSVs Files/Book/AddReferenceBook.csv", std::ios::in);
    if (inputFile_R.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_R, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, view, borrow;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, view,',' );
            getline(ss, borrow,',' );

            if (cleanString(BID) == cleanString(id)) {
                pass = true;
                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
            }
        }
        inputFile_R.close();
    }
    return pass;
}

void ReferenceBook::searchBook(const string& input, QTableWidget *tableWidget_R) {
    tableWidget_R->setColumnCount(7);
    QStringList headers_R;
    headers_R << "ID" << "Title" << "Writer" << "Category" << "Published"
              << "Pages" << "Available";

    tableWidget_R->setHorizontalHeaderLabels(headers_R);
    tableWidget_R->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    std::fstream inputFile_R("CSVs Files/Book/AddReferenceBook.csv", std::ios::in);
    if (inputFile_R.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_R, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation;
            getline(ss, id, ',');         // Column 0: ID
            getline(ss, title, ',');       // Column 1: Title
            getline(ss, writer, ',');      // Column 2: Writer
            getline(ss, category, ',');    // Column 3: Category
            getline(ss, published, ',');   // Column 4: Published
            getline(ss, pages, ',');       // Column 5: Pages
            getline(ss, situation, ',');   // Column 6: Situation

            if (cleanString(input) == cleanString(title)) {
                int row = tableWidget_R->rowCount();
                tableWidget_R->insertRow(row);
                tableWidget_R->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_R->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_R->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_R->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_R->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_R->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_R->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
            }
        }
        inputFile_R.close();
    }
}

bool ReferenceBook::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_view, const string& p_borrow) {
    bool pass;
    Book::deleteBook(BookID, "3") ? pass = true : pass = false;
    if(!pass) { return pass; }
    setBookIDManual(BookID);
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setView(p_view);
    setBorrow(p_borrow);

    fstream outputFile("CSVs Files/Book/AddReferenceBook.csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddReferenceBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left << setw(10) << "Book ID"
                          << setw(11) << "Title"
                          << setw(11) << "Writer"
                          << setw(15) << "Category"
                          << setw(20) << "PublicationDate"
                          << setw(10) << "Pages"
                          << setw(15) << "Available"
                          << setw(10) << "View"
                          << setw(10) << "Borrow" << '\n';
                        cout << "4" << endl;
            outputFileAdd << string(109, '-') << '\n';
        }
        outputFileAdd << left << setw(10) << (bookID + ",")
                      << setw(11) << (title + ",")
                      << setw(11) << (writer + ",")
                      << setw(15) << (category + ",")
                      << setw(20) << (publicationDate + ",")
                      << setw(10) << (pages + ",")
                      << setw(15) << (situation ? "YES" : "NO") + string(",")
                      << setw(10) << (to_string(view) + ",")
                      << setw(10) << (to_string(borrow) + ",") << '\n';
        outputFileAdd.close();
        pass = true;
    } else { pass = false; }
    return pass;
}

