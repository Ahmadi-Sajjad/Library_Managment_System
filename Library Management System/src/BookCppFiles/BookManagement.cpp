#include "include/Book_Management_Class.hpp"
#include "include/Log_And_Validation_Class.hpp"
#include "Mainwindow_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <QTableWidget>
#include <QHeaderView>
#include <QSettings>
#include <exception>
using namespace std;

int Book::BID = 1000;

double timeDiff(const string& past_timestamp);

string cleanString(const string &s) {
    string result = s;
    result.erase(std::remove(result.begin(), result.end(), ' '), result.end());
    result.erase(std::remove(result.begin(), result.end(), ','), result.end());
    result.erase(std::remove(result.begin(), result.end(), '\n'), result.end());
    result.erase(std::remove(result.begin(), result.end(), '\r'), result.end());
    return result;
}

const string getRate(const string& p_sum, const string& p_count);

bool containsCaseInsensitive(const string& t_title, const string& search) {
    if (search.empty()) {
        return true;
    }
    std::string lowerTitle = t_title;
    std::string lowerSearch = search;
    std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
    return lowerTitle.find(lowerSearch) != std::string::npos;
}


void Book::setSum(const int& input) { this->sum = input; }

void Book::setCount(const int &input) { this->count = input; }

void Book::setCategory(const string& input) { this->category = input; }

void Book::setTitle(const string& input) { this->title = input;}

void Book::setWriter(const string& input) { this->writer = input; }

void Book::setPublicationDate(const string& input) { this->publicationDate = input; }

void Book::setPages(const string& input) { this->pages = input; }

void Book::setSituation(const bool& input) { this->situation = input; }

void Book::setBookIDManual(const string& input) { this->bookID = input; }

void Book::setView(const string &input) { this->view = stoi(input); }

void Book::setBorrow(const string &input) { this->borrow = stoi(input); }



void Book::searchBook(const int& input_choice, const string& input, QTableWidget *tableWidget_TB, QTableWidget *tableWidget_M, QTableWidget *tableWidget_R) {
    tableWidget_TB->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Title" << "Writer" << "Category" << "Published"
            << "Pages" << "Available" << "Major" << "Rating";

    tableWidget_TB->setHorizontalHeaderLabels(headers);
    tableWidget_TB->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    std::fstream inputFile_TB("CSVs Files/Book/AddTextBook.csv", std::ios::in);
    if (inputFile_TB.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_TB, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, major, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, major, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            bool match = false;
            if (input_choice == 1) {

                if (cleanString(input) == cleanString(id))
                    match = true;
            } else if (input_choice == 2) {

                if (containsCaseInsensitive(cleanString(title), input))
                    match = true;
            }

            if (match) {
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget_TB->rowCount();
                tableWidget_TB->insertRow(row);
                tableWidget_TB->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_TB->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_TB->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_TB->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_TB->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_TB->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_TB->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_TB->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(major))));
                tableWidget_TB->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_TB.close();
    }


    tableWidget_M->setColumnCount(9);
    QStringList headers_M;
    headers_M << "ID" << "Title" << "Writer" << "Category" << "Published"
              << "Pages" << "Available" << "Issue" << "Rating";

    tableWidget_M->setHorizontalHeaderLabels(headers_M);
    tableWidget_M->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    std::fstream inputFile_M("CSVs Files/Book/AddMagazine.csv", std::ios::in);
    if (inputFile_M.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_M, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, issue, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            bool match = false;
            if (input_choice == 1) {

                if (cleanString(input) == cleanString(id))
                    match = true;
            } else if (input_choice == 2) {

                if (containsCaseInsensitive(cleanString(title), input))
                    match = true;
            }

            if (match) {
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget_M->rowCount();
                tableWidget_M->insertRow(row);
                tableWidget_M->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_M->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_M->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_M->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_M->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_M->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_M->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_M->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(issue))));
                tableWidget_M->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_M.close();
    }


    tableWidget_R->setColumnCount(8);
    QStringList headers_R;
    headers_R << "ID" << "Title" << "Writer" << "Category" << "Published"
              << "Pages" << "Available" << "Rating";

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
            std::string id, title, writer, category, published, pages, situation, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            bool match = false;
            if (input_choice == 1) {

                if (cleanString(input) == cleanString(id))
                    match = true;
            } else if (input_choice == 2) {

                if (containsCaseInsensitive(cleanString(title), input))
                    match = true;
            }

            if (match) {
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget_R->rowCount();
                tableWidget_R->insertRow(row);
                tableWidget_R->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_R->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_R->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_R->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_R->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_R->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_R->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_R->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_R.close();
    }
}

int Book::deleteBookSearch(const string& BID, QLabel *P_BID, QLabel *P_Title, QLabel *P_Writer, QLabel *P_Category, QLabel *P_PDate, QLabel *P_Pages, QLabel *P_Exist) {
    int pass = 4;

    std::fstream inputFile_TB("CSVs Files/Book/AddTextBook.csv", std::ios::in);
    if (inputFile_TB.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_TB, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            if (cleanString(BID) == cleanString(id)) {
                pass = 1;
                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));

            }

        }
        inputFile_TB.close();
    }
    std::fstream inputFile_M("CSVs Files/Book/AddMagazine.csv", std::ios::in);
    if (inputFile_M.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_M, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            if (cleanString(BID) == cleanString(id)) {
                pass = 2;
                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));

            }

        }
        inputFile_M.close();
    }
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
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            if (cleanString(BID) == cleanString(id)) {
                pass = 3;
                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));

            }

        }
        inputFile_R.close();
    }
    return pass;
}

bool Book::deleteBook(string& BookID, const string& input, bool deleteIndividualFile) {
    bool check = false;
    int choice = stoi(cleanString(input));
    switch(choice) {
        case 1:{
            fstream inputFile_TB("CSVs Files/Book/AddTextBook.csv", ios::in);
            fstream inputTempFile_TB("CSVs Files/Book/Temp_TB.csv", ios::out);
            if (inputFile_TB.is_open() && inputTempFile_TB.is_open()) {
                bool isFirstLine = true;
                string line;
                while (getline(inputFile_TB, line)) {
                    stringstream ss(line);
                    string bookId;

                    if (isFirstLine) {
                        inputTempFile_TB << line << '\n';
                        isFirstLine = false;
                        continue;
                    }

                    getline(ss, bookId, ',');
                    bookId.erase(std::remove_if(bookId.begin(), bookId.end(), [](char c) { return c == ' ' || c == ','; }), bookId.end());
                    BookID.erase(std::remove_if(BookID.begin(), BookID.end(), [](char c) { return c == ' ' || c == ','; }), BookID.end());

                    if (cleanString(BookID) == cleanString(bookId)) {
                        check = true;
                        if(deleteIndividualFile) {
                            string individualFilePath = "CSVs Files/Book/BIDs/" + cleanString(bookId) + ".csv";
                            remove(individualFilePath.c_str());
                        }
                        continue;
                    }
                    inputTempFile_TB << line << "\n";
                }
                inputFile_TB.close();
                inputTempFile_TB.close();
            }
            remove("CSVs Files/Book/AddTextBook.csv");
            rename("CSVs Files/Book/Temp_TB.csv", "CSVs Files/Book/AddTextBook.csv");
            break;
        }
        case 2:{
            fstream inputFile_M("CSVs Files/Book/AddMagazine.csv", ios::in);
            fstream inputTempFile_M("CSVs Files/Book/Temp_M.csv", ios::out);
            if (inputFile_M.is_open() && inputTempFile_M.is_open()) {
                bool isFirstLine = true;
                string line;
                while (getline(inputFile_M, line)) {
                    stringstream ss(line);
                    string bookId;

                    if (isFirstLine) {
                        inputTempFile_M << line << '\n';
                        isFirstLine = false;
                        continue;
                    }

                    getline(ss, bookId, ',');
                    bookId.erase(std::remove_if(bookId.begin(), bookId.end(), [](char c) { return c == ' ' || c == ','; }), bookId.end());
                    BookID.erase(std::remove_if(BookID.begin(), BookID.end(), [](char c) { return c == ' ' || c == ','; }), BookID.end());

                    if (cleanString(BookID) == cleanString(bookId)) {
                        check = true;
                        if(deleteIndividualFile) {
                            string individualFilePath = "CSVs Files/Book/BIDs/" + cleanString(bookId) + ".csv";
                            remove(individualFilePath.c_str());
                        }
                        continue;
                    }
                    inputTempFile_M << line << "\n";
                }
                inputFile_M.close();
                inputTempFile_M.close();
            }
            remove("CSVs Files/Book/AddMagazine.csv");
            rename("CSVs Files/Book/Temp_M.csv", "CSVs Files/Book/AddMagazine.csv");
            break;
        }
        case 3:{
            fstream inputFile_R("CSVs Files/Book/AddReferenceBook.csv", ios::in);
            fstream inputTempFile_R("CSVs Files/Book/Temp_R.csv", ios::out);
            if (inputFile_R.is_open() && inputTempFile_R.is_open()) {
                bool isFirstLine = true;
                string line;
                while (getline(inputFile_R, line)) {
                    stringstream ss(line);
                    string bookId;

                    if (isFirstLine) {
                        inputTempFile_R << line << '\n';
                        isFirstLine = false;
                        continue;
                    }

                    getline(ss, bookId, ',');
                    bookId.erase(std::remove_if(bookId.begin(), bookId.end(), [](char c) { return c == ' ' || c == ','; }), bookId.end());
                    BookID.erase(std::remove_if(BookID.begin(), BookID.end(), [](char c) { return c == ' ' || c == ','; }), BookID.end());

                    if (cleanString(BookID) == cleanString(bookId)) {
                        check = true;
                        if(deleteIndividualFile) {
                            string individualFilePath = "CSVs Files/Book/BIDs/" + cleanString(bookId) + ".csv";
                            remove(individualFilePath.c_str());
                        }
                        continue;
                    }
                    inputTempFile_R << line << "\n";
                }
                inputFile_R.close();
                inputTempFile_R.close();
            }
            remove("CSVs Files/Book/AddReferenceBook.csv");
            rename("CSVs Files/Book/Temp_R.csv", "CSVs Files/Book/AddReferenceBook.csv");
            break;
        }
    }
    return check;
}

void Book::listAllBooks(QTableWidget* textBookTable, QTableWidget* magazineTable, QTableWidget* referenceBookTable) {

    {
        textBookTable->setColumnCount(9);
        QStringList headers = {"Book ID", "Title", "Writer", "Category", "Publication Date", "Pages", "Available", "Major", "Rating"};
        textBookTable->setHorizontalHeaderLabels(headers);
        textBookTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        textBookTable->setRowCount(0);

        std::fstream inputFile("CSVs Files/Book/AddTextBook.csv", std::ios::in);
        if (inputFile.is_open()) {
            std::string line;
            std::getline(inputFile, line);
            std::getline(inputFile, line);

            while (getline(inputFile, line)) {
                if (line.find("---") != std::string::npos) continue;

                std::stringstream ss(line);
                std::string id, title, writer, category, pDate, pages, situation, major, view, borrow, sum, count;
                getline(ss, id, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, pDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, major, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                getline(ss, sum, ',');
                getline(ss, count, ',');

                string rate = getRate(sum, count);
                rate += "  ⭐";
                int row = textBookTable->rowCount();
                textBookTable->insertRow(row);
                textBookTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                textBookTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                textBookTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                textBookTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                textBookTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(pDate))));
                textBookTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                textBookTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                textBookTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(major))));
                textBookTable->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
            inputFile.close();
        }
    }

    {
        magazineTable->setColumnCount(9);
        QStringList headers = {"Book ID", "Title", "Writer", "Category", "Publication Date", "Pages", "Available", "Issue", "Rating"};
        magazineTable->setHorizontalHeaderLabels(headers);
        magazineTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        magazineTable->setRowCount(0);

        std::fstream inputFile("CSVs Files/Book/AddMagazine.csv", std::ios::in);
        if (inputFile.is_open()) {
            std::string line;
            std::getline(inputFile, line);
            std::getline(inputFile, line);

            while (getline(inputFile, line)) {
                if (line.find("---") != std::string::npos) continue;

                std::stringstream ss(line);
                std::string id, title, writer, category, pDate, pages, situation, issue, view, borrow, sum, count;
                getline(ss, id, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, pDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, issue, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                getline(ss, sum, ',');
                getline(ss, count, ',');

                string rate = getRate(sum, count);
                rate += "  ⭐";
                int row = magazineTable->rowCount();
                magazineTable->insertRow(row);
                magazineTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                magazineTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                magazineTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                magazineTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                magazineTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(pDate))));
                magazineTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                magazineTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                magazineTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(issue))));
                magazineTable->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
            inputFile.close();
        }
    }

    {
        referenceBookTable->setColumnCount(8);
        QStringList headers = {"Book ID", "Title", "Writer", "Category", "Publication Date", "Pages", "Available", "Rating"};
        referenceBookTable->setHorizontalHeaderLabels(headers);
        referenceBookTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        referenceBookTable->setRowCount(0);

        std::fstream inputFile("CSVs Files/Book/AddReferenceBook.csv", std::ios::in);
        if (inputFile.is_open()) {
            std::string line;
            std::getline(inputFile, line);
            std::getline(inputFile, line);

            while (getline(inputFile, line)) {
                if (line.find("---") != std::string::npos) continue;

                std::stringstream ss(line);
                std::string id, title, writer, category, pDate, pages, situation, view, borrow, sum, count;
                getline(ss, id, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, pDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                getline(ss, sum, ',');
                getline(ss, count, ',');

                string rate = getRate(sum, count);
                rate += "  ⭐";
                int row = referenceBookTable->rowCount();
                referenceBookTable->insertRow(row);
                referenceBookTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                referenceBookTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                referenceBookTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                referenceBookTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                referenceBookTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(pDate))));
                referenceBookTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                referenceBookTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                referenceBookTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
            inputFile.close();
        }
    }
}

void Book::searchByTitle(const std::string& searchInput, QTableWidget *tableWidget) {
    tableWidget->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Type" << "Title" << "Writer" << "Category" << "Published" << "Available" << "Issue" << "Rating";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->setRowCount(0);

    std::fstream inputFile_TB("CSVs Files/Book/AddTextBook.csv", std::ios::in);
    if (inputFile_TB.is_open()) {
        std::string line;
        getline(inputFile_TB, line);

        while (getline(inputFile_TB, line)) {
            if (line.find("---") != std::string::npos) continue;

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, major, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, major, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);
                tableWidget->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 1, new QTableWidgetItem("TextBook"));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
                tableWidget->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_TB.close();
    }

    std::fstream inputFile_M("CSVs Files/Book/AddMagazine.csv", std::ios::in);
    if (inputFile_M.is_open()) {
        std::string line;
        getline(inputFile_M, line);

        while (getline(inputFile_M, line)) {
            if (line.find("---") != std::string::npos) continue;

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, issue, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);
                tableWidget->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 1, new QTableWidgetItem("Magazine"));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(issue))));
                tableWidget->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_M.close();
    }

    std::fstream inputFile_R("CSVs Files/Book/AddReferenceBook.csv", std::ios::in);
    if (inputFile_R.is_open()) {
        std::string line;
        getline(inputFile_R, line);

        while (getline(inputFile_R, line)) {
            if (line.find("---") != std::string::npos) continue;

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);
                tableWidget->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 1, new QTableWidgetItem("Reference"));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
                tableWidget->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_R.close();
    }
}

BookStatus Book::change_return_Availiblity(const int& choice, const string& bid, const bool& makeAvailable) {

    string path = findFileForBID(bid);
    if (path.empty()) {
        return GENERAL_ERROR;
    }

    switch(choice) {
    case 1: {
        fstream mainFile(path, ios::in);
        if (!mainFile.is_open()) { return FILE_ERROR; }
        string line;
        while(getline(mainFile, line)) {
            if (line.rfind(bid, 0) == 0) {
                stringstream ss(line);
                vector<string> parts;
                string part;
                while(getline(ss, part, ',')) { parts.push_back(part); }
                mainFile.close();
                if (parts.size() > 6) {
                    return (parts[6] == "YES") ? AVAILABLE : UNAVAILABLE;
                }
            }
        }
        mainFile.close();
        return GENERAL_ERROR;
    }
    case 2: {
        string tempPath = "CSVs Files/Book/temp_status_change.csv";
        fstream mainFile(path, ios::in);
        fstream tempFile(tempPath, ios::out);
        if (!mainFile.is_open() || !tempFile.is_open()) { return FILE_ERROR; }

        string status = makeAvailable ? "YES" : "NO";
        string line;
        bool found = false;
        while(getline(mainFile, line)) {
            if (line.rfind(bid, 0) == 0) {
                found = true;
                stringstream line_ss(line);
                vector<string> parts;
                string part;
                while(getline(line_ss, part, ',')) { parts.push_back(part); }
                if (parts.size() > 6) { parts[6] = status; }
                for (size_t i = 0; i < parts.size(); ++i) {
                    tempFile << parts[i] << (i == parts.size() - 1 ? "" : ",");
                }
                tempFile << "\n";
            } else {
                tempFile << line << "\n";
            }
        }
        mainFile.close();
        tempFile.close();

        if (found) {
            remove(path.c_str());
            rename(tempPath.c_str(), path.c_str());
            return SUCCESS;
        } else {
            remove(tempPath.c_str());
            return FILE_ERROR;
        }
    }
    default: {
        return GENERAL_ERROR;
    }
    }
}

///complete
string Book::findFileForBID(const string& bid) {
    Logger::getInstance().log(DEBUG, "BookData", "Searching for source file for book ID: " + bid);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> files = {
        settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString()
    };

    for (const auto& file : files) {
        fstream inputFile(file, ios::in);
        if (inputFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                if (line.rfind(bid, 0) == 0) {
                    inputFile.close();
                    return file;
                }
            }
            inputFile.close();
        } else {
            Logger::getInstance().log(WARNING, "BookData", "Could not open book data file for searching: " + file);
        }
    }
    return "";
}

///complete
string Book::getBookInfo(const string& bid) {
    string path = Book::findFileForBID(bid);

    Logger::getInstance().log(DEBUG, "BookData", "Fetching info for book ID: " + bid);

    if (path.empty()) {
        Logger::getInstance().log(WARNING, "BookData", "Could not find a source file for book ID: " + bid);
        return "";
    }

    fstream inputFile(path, ios::in);
    if (inputFile.is_open()) {
        string line;
        while (getline(inputFile, line)) {
            if (line.rfind(bid, 0) == 0) {
                inputFile.close();

                stringstream ss(line);
                string part;
                vector<string> parts;
                while (getline(ss, part, ',')) {
                    parts.push_back(part);
                }

                if (parts.size() > 6) {
                    parts.erase(parts.begin() + 6);
                }

                string result;
                for (size_t i = 0; i < parts.size(); ++i) {
                    result += parts[i];
                    if (i < parts.size() - 1) {
                        result += ",";
                    }
                }
                return result;
            }
        }
        inputFile.close();
        Logger::getInstance().log(WARNING, "BookData", "Book ID " + bid + " not found in file: " + path);
    } else {
        Logger::getInstance().log(ERROR, "FileSystem", "Failed to open book data file: " + path);
    }
    return "";
}

/// complete
double Book::fineCalculator(const string& bid, const string& time_stamp) {
    double timeDiff_hour = timeDiff(time_stamp);
    string type = Book::findFileForBID(bid);

    QSettings settings("settings.ini", QSettings::IniFormat);
    int max_heldDays = settings.value("LibraryRules/MaxLoanDays", 14).toInt();
    double textBookFine = settings.value("LibraryRules/FinePerDay_TextBook", 5.0).toDouble();
    double magazineFine = settings.value("LibraryRules/FinePerDay_Magazine", 2.0).toDouble();

    double fineAmount = 0.0;
    double daysHeld = timeDiff_hour / 24.0;
    int overDueDays = 0;

    if(daysHeld > max_heldDays) {
        if (type == "CSVs Files/Book/AddTextBook.csv") {
            overDueDays = static_cast<int>(daysHeld - max_heldDays);
            fineAmount = textBookFine * overDueDays;
        } else if (type == "CSVs Files/Book/AddMagazine.csv") {
            overDueDays = static_cast<int>(daysHeld - max_heldDays);
            fineAmount = magazineFine * overDueDays;
        }
    }
    return (fineAmount > 0.0) ? fineAmount : 0.0;
}

void Book::increment_decrement_function(const string& bookID, const BookStatus& type, const BookStatus& choice, const int& amount) {
    string path = findFileForBID(bookID);
    if (path.empty()) { return; }

    fstream file(path, ios::in);
    if (!file.is_open()) { return; }

    vector<string> lines;
    string line;
    while (getline(file, line)) { lines.push_back(line); }
    file.close();

    int index = -1;
    if (path.find("AddTextBook.csv") != string::npos || path.find("AddMagazine.csv") != string::npos) {
        switch(type) {
            case VIEW: index = 9; break;
            case BORROW: index = 8; break;
            case SUM: index = 10; break;
            case COUNT: index = 11; break;
            default: return;
        }
    } else if (path.find("AddReferenceBook.csv") != string::npos) {
        switch(type) {
            case VIEW: index = 8; break;
            case BORROW: index = 7; break;
            case SUM: index = 9; break;
            case COUNT: index = 10; break;
            default: return;
        }
    }

    bool bookFound = false;
    for (size_t i = 2; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        string currentId;
        getline(ss, currentId, ',');

        if (cleanString(currentId) == cleanString(bookID)) {
            bookFound = true;
            vector<string> parts;
            string part;

            ss.clear();
            ss.str(lines[i]);

            while(getline(ss, part, ',')) {
                parts.push_back(part);
            }

            if (parts.size() > index) {
                try {
                    int currentCount = stoi(cleanString(parts[index]));
                    if(choice == ADD) {
                        currentCount+= amount;
                    } else if(choice == SUBTRACT) {
                        currentCount-= amount;
                    }
                    parts[index] = to_string(currentCount);

                    stringstream updatedLine;
                    for (size_t j = 0; j < parts.size(); ++j) {
                        updatedLine << parts[j] << (j == parts.size() - 1 ? "" : ",");
                    }
                    lines[i] = updatedLine.str();
                } catch (const std::invalid_argument& ia) {
                    cout << "error converting stoi in increment decrement function" << endl;
                    return;
                }
            }
            break;
        }
    }

    if (bookFound) {
        ofstream outFile(path, ios::out | ios::trunc);
        if (outFile.is_open()) {
            for (const auto& l : lines) {
                outFile << l << endl;
            }
            outFile.close();
        } else {
            cout << "writing in file in increment decrement function failed" << endl;
        }
    }
}

///complete
void Book::showAllBooks(QTableWidget *table, const BookStatus& sort_type) {

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> bookFiles = {
        settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString()
    };

    vector<BookSortData> allBooks;
     Logger::getInstance().log(DEBUG, "BookData", "Starting to load all books for display. Sort type: " + to_string(sort_type));

    for (const auto& filePath : bookFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(WARNING, "BookData", "Could not open book data file: " + filePath);
            continue;
        }

        string h1, h2, line;
        getline(inputFile, h1);
        getline(inputFile, h2);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id, title, writer, category, published, p, s, specific_field, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, p, ',');
            getline(ss, s, ',');

            if (filePath.find("Reference") == string::npos) getline(ss, specific_field, ',');

            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            BookSortData book;
            book.id = cleanString(id);
            book.title = cleanString(title);
            book.writer = cleanString(writer);
            book.category = cleanString(category);
            book.published = cleanString(published);
            book.views_str = cleanString(view);
            book.borrows_str = cleanString(borrow);
            book.formatted_rating = getRate(sum, count);

            try {
                book.numeric_views = stoi(book.views_str);
                book.numeric_borrows = stoi(book.borrows_str);
                book.numeric_rating = stod(getRate(sum, count));
            } catch (const exception& e) {
                Logger::getInstance().log(ERROR, "BookData", "Failed to parse numeric data for book ID " + id + ". Error: " + e.what());
                book.numeric_views = 0;
                book.numeric_borrows = 0;
                book.numeric_rating = 0.0;
            }

            if (filePath.find("TextBook") != string::npos) book.type = "Text Book";
            else if (filePath.find("Magazine") != string::npos) book.type = "Magazine";
            else book.type = "Reference Book";

            allBooks.push_back(book);
        }
        inputFile.close();
    }

    switch (sort_type) {
    case VIEW:
        sort(allBooks.begin(), allBooks.end(), [](const BookSortData& a, const BookSortData& b) {
            return a.numeric_views > b.numeric_views;
        });
        break;
    case BORROW:
        sort(allBooks.begin(), allBooks.end(), [](const BookSortData& a, const BookSortData& b) {
            return a.numeric_borrows > b.numeric_borrows;
        });
        break;
    case RATE:
        sort(allBooks.begin(), allBooks.end(), [](const BookSortData& a, const BookSortData& b) {
            return a.numeric_rating > b.numeric_rating;
        });
        break;
    case ALL:
    default:
        break;
    }

    table->setRowCount(0);
    for (const auto& bookData : allBooks) {
        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(bookData.type)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(bookData.id)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(bookData.title)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(bookData.writer)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(bookData.category)));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(bookData.published)));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(bookData.views_str)));
        table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(bookData.borrows_str)));
        table->setItem(row, 8, new QTableWidgetItem(QString::fromStdString((bookData.formatted_rating + " ⭐"))));
    }
    Logger::getInstance().log(DEBUG, "BookData", "Finished loading and displaying " + to_string(allBooks.size()) + " books.");
}

