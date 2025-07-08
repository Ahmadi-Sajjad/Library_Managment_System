#include "include/Book_Management_Class.hpp"
#include "Mainwindow_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <QTableWidget>
#include <QHeaderView>
using namespace std;

/*int validNumbers(int min, int max) {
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
}*/

int Book::BID = 1000;
double Book::TB_fine = 5;
double Book::M_fine = 2;

double timeDiff(const string& past_timestamp);

string cleanString(const string &s) {
    string result = s;
    result.erase(std::remove(result.begin(), result.end(), ' '), result.end());
    result.erase(std::remove(result.begin(), result.end(), ','), result.end());
    result.erase(std::remove(result.begin(), result.end(), '\n'), result.end());
    result.erase(std::remove(result.begin(), result.end(), '\r'), result.end());
    return result;
}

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

void Book::searchBook(const int& input_choice, const string& input, QTableWidget *tableWidget_TB, QTableWidget *tableWidget_M, QTableWidget *tableWidget_R) {
    tableWidget_TB->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Title" << "Writer" << "Category" << "Published"
            << "Pages" << "Available" << "Level" << "Major";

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
            std::string id, title, writer, category, published, pages, situation, level, major;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, level, ',');
            getline(ss, major, ',');

            bool match = false;
            if (input_choice == 1) {

                if (cleanString(input) == cleanString(id))
                    match = true;
            } else if (input_choice == 2) {

                if (cleanString(input) == cleanString(title))
                    match = true;
            }

            if (match) {
                int row = tableWidget_TB->rowCount();
                tableWidget_TB->insertRow(row);
                tableWidget_TB->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_TB->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_TB->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_TB->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_TB->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_TB->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_TB->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_TB->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(level))));
                tableWidget_TB->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(major))));
            }
        }
        inputFile_TB.close();
    }


    tableWidget_M->setColumnCount(8);
    QStringList headers_M;
    headers_M << "ID" << "Title" << "Writer" << "Category" << "Published"
            << "Pages" << "Available" << "Issue";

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
            std::string id, title, writer, category, published, pages, situation, issue;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue, ',');

            bool match = false;
            if (input_choice == 1) {

                if (cleanString(input) == cleanString(id))
                    match = true;
            } else if (input_choice == 2) {

                if (cleanString(input) == cleanString(title))
                    match = true;
            }

            if (match) {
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
            }
        }
        inputFile_M.close();
    }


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
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            bool match = false;
            if (input_choice == 1) {

                if (cleanString(input) == cleanString(id))
                    match = true;
            } else if (input_choice == 2) {

                if (cleanString(input) == cleanString(title))
                    match = true;
            }

            if (match) {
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

bool Book::deleteBook(string& BookID, const string& input) {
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
                        string individualFilePath = "CSVs Files/Book/BIDs/" + cleanString(bookId) + ".csv";
                        remove(individualFilePath.c_str());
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
                        string individualFilePath = "CSVs Files/Book/BIDs/" + cleanString(bookId) + ".csv";
                        remove(individualFilePath.c_str());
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
                        string individualFilePath = "CSVs Files/Book/BIDs/" + cleanString(bookId) + ".csv";
                        remove(individualFilePath.c_str());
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
        textBookTable->setColumnCount(11);
        QStringList headers = {"Book ID", "Title", "Writer", "Category", "Publication Date", "Pages", "Available", "Level", "Major", "Views", "Borrows"};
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
                std::string id, title, writer, category, pDate, pages, situation, level, major, view, borrow;
                getline(ss, id, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, pDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, level, ',');
                getline(ss, major, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');

                int row = textBookTable->rowCount();
                textBookTable->insertRow(row);
                textBookTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                textBookTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                textBookTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                textBookTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                textBookTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(pDate))));
                textBookTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                textBookTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                textBookTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(level))));
                textBookTable->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(major))));
                textBookTable->setItem(row, 9, new QTableWidgetItem(QString::fromStdString(cleanString(view))));
                textBookTable->setItem(row, 10, new QTableWidgetItem(QString::fromStdString(cleanString(borrow))));
            }
            inputFile.close();
        }
    }

    {
        magazineTable->setColumnCount(10);
        QStringList headers = {"Book ID", "Title", "Writer", "Category", "Publication Date", "Pages", "Available", "Issue", "Views", "Borrows"};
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
                std::string id, title, writer, category, pDate, pages, situation, issue, view, borrow;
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
                magazineTable->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(view))));
                magazineTable->setItem(row, 9, new QTableWidgetItem(QString::fromStdString(cleanString(borrow))));
            }
            inputFile.close();
        }
    }

    {
        referenceBookTable->setColumnCount(9);
        QStringList headers = {"Book ID", "Title", "Writer", "Category", "Publication Date", "Pages", "Available", "Views", "Borrows"};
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
                std::string id, title, writer, category, pDate, pages, situation, view, borrow;
                getline(ss, id, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, pDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');

                int row = referenceBookTable->rowCount();
                referenceBookTable->insertRow(row);
                referenceBookTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                referenceBookTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                referenceBookTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                referenceBookTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                referenceBookTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(pDate))));
                referenceBookTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                referenceBookTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                referenceBookTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(view))));
                referenceBookTable->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(borrow))));
            }
            inputFile.close();
        }
    }
}

void Book::searchByTitle(const std::string& searchInput, QTableWidget *tableWidget) {

    tableWidget->setColumnCount(8);
    QStringList headers;
    headers << "ID" << "Type" << "Title" << "Writer" << "Category" << "Published" << "Available" << "Issue";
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
            std::string id, title, writer, category, published, pages, situation;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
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
            std::string id, title, writer, category, published, pages, situation, issue;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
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
            std::string id, title, writer, category, published, pages, situation;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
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

string Book::findFileForBID(const string& bid) {
    const vector<string> files = {
        "CSVs Files/Book/AddTextBook.csv",
        "CSVs Files/Book/AddMagazine.csv",
        "CSVs Files/Book/AddReferenceBook.csv"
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
        }
    }
    return "";
}

string Book::getBookInfo(const string& bid) {
    string path = Book::findFileForBID(bid);
    if (path.empty()) {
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
    }
    return "";
}

double Book::fineCalculator(const string& bid, const string& time_stamp) {
    double timeDiff_hour = timeDiff(time_stamp);
    string type = Book::findFileForBID(bid);
    double fineAmount = 100;
    double daysHeld = timeDiff_hour / 24.0;
    int overDueDays = 0;

    if (type == "CSVs Files/Book/AddTextBook.csv") {
        if (daysHeld > 14) {
            overDueDays = static_cast<int>(daysHeld - 14);
            fineAmount = TB_fine * overDueDays;
        }
    } else if (type == "CSVs Files/Book/AddMagazine.csv") {
        if (daysHeld > 21) {
            overDueDays = static_cast<int>(daysHeld - 21);
            fineAmount = M_fine * overDueDays;
        }
    }

    // return (fineAmount > 0.0) ? fineAmount : 0.0;
    return fineAmount;
}


void Book::setCategory(const string& input) { this->category = input; }

void Book::setTitle(const string& input) { this->title = input;}

void Book::setWriter(const string& input) { this->writer = input; }

void Book::setPublicationDate(const string& input) { this->publicationDate = input; }

void Book::setPages(const string& input) { this->pages = input; }

void Book::setSituation(const bool& input) { this->situation = input; }

void Book::setBookIDManual(const string& input) { this->bookID = input; }

void Book::setView(const string &input) { this->view = stoi(input); }

void Book::setBorrow(const string &input) { this->borrow = stoi(input); }
