#include "include/Book_Management_Class.hpp"
#include "Mainwindow_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <QLineEdit>
#include <QHeaderView>
using namespace std;

string cleanString(const string &s);

void Magazine::setIssue(const string& input) { this->issue = input; }

bool Magazine::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& i_issue) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setIssue(i_issue);

    fstream inputFile("CSVs Files/Book/AddMagazine.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddMagazine.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Available,Issue,View,Borrow\n";
            outputFileAdd << string(96, '-') << '\n';
        }
        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << issue << ","
                      << to_string(view) << ","
                      << to_string(borrow) << "\n";
        outputFileAdd.close();
    } else {
        return false;
    }

    string IDFilePath = "CSVs Files/Book/BIDs/" + bookID + ".csv";
    fstream outputFileIndividual(IDFilePath, ios::out);
    if (outputFileIndividual.is_open()) {
        outputFileIndividual << "Magazine"
                             << bookID << ","
                             << title << ","
                             << writer << ","
                             << category << ","
                             << (publicationDate + ",")
                             << pages << ","
                             << "\n";
        outputFileIndividual << string(96, '-') << '\n';
        outputFileIndividual.close();
    } else {
        return false;
    }
    return true;
}

void Magazine::searchBook(const string& input, QTableWidget *tableWidget_M) {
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
            getline(ss, id, ',');         // Column 0: ID
            getline(ss, title, ',');       // Column 1: Title
            getline(ss, writer, ',');      // Column 2: Writer
            getline(ss, category, ',');    // Column 3: Category
            getline(ss, published, ',');   // Column 4: Published
            getline(ss, pages, ',');       // Column 5: Pages
            getline(ss, situation, ',');   // Column 6: Situation
            getline(ss, issue, ',');       // Column 7: Issue

            if (cleanString(input) == cleanString(title)) {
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
}

bool Magazine::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages,QLineEdit *P_Issue, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow) {

    bool pass = false;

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
            std::string id, title, writer, category, published, pages, situation, issue,view, borrow;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue,',' );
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
                P_Issue->setText(QString::fromStdString(cleanString(issue)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
            }
        }
        inputFile_M.close();
    }

    return pass;
}

bool Magazine::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_issue, const string& p_view, const string& p_borrow) {
    bool deletion_succeeded = Book::deleteBook(BookID, "2");
    if (!deletion_succeeded) { return false; }
    setBookIDManual(BookID);
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setIssue(p_issue);
    setView(p_view);
    setBorrow(p_borrow);

    fstream inputFile("CSVs Files/Book/AddMagazine.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddMagazine.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Available,Issue,View,Borrow\n";
            outputFileAdd << string(96, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << issue << ","
                      << to_string(view) << ","
                      << to_string(borrow) << "\n";

        outputFileAdd.close();
        return true;
    } else {
        return false;
    }
}


/*
void Magazine::sortBook() {
    cout << "Sort books by:\n"
         << "1. Title\n"
         << "2. Writer\n"
         << "3. Publication Date (descending)\n";
    int choice = validNumbers(1, 3);

    vector<string> records;
    fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
    if (!inputFile.is_open()) return;

    string header, separatorLine, line;
    int lineCount = 0;

    while (getline(inputFile, line)) {
        if (lineCount == 0) {
            header = line;
            lineCount++;
            continue;
        }
        if (lineCount == 1) {
            separatorLine = line;
            lineCount++;
            continue;
        }
        if (!line.empty())
            records.push_back(line);
    }
    inputFile.close();

    auto getField = [](const string &record, int index) -> string {
        stringstream ss(record);
        string field;
        for (int i = 0; i <= index; ++i) {
            getline(ss, field, ',');
        }
        field.erase(0, field.find_first_not_of(" \t"));
        field.erase(field.find_last_not_of(" \t") + 1);
        return field;
    };

    if (choice == 1) {
        sort(records.begin(), records.end(), [&](const string &a, const string &b) {
            return getField(a, 1) < getField(b, 1);
        });
    } else if (choice == 2) {
        sort(records.begin(), records.end(), [&](const string &a, const string &b) {
            return getField(a, 2) < getField(b, 2);
        });
    } else if (choice == 3) {
        sort(records.begin(), records.end(), [&](const string &a, const string &b) {
            string dateA = getField(a, 4);
            string dateB = getField(b, 4);

            dateA.erase(remove(dateA.begin(), dateA.end(), '/'), dateA.end());
            dateB.erase(remove(dateB.begin(), dateB.end(), '/'), dateB.end());

            return dateA > dateB;
        });
    }

    fstream outputFile("Temp.csv", ios::out | ios::trunc);
    if (!outputFile.is_open()) return;

    outputFile << header << '\n';
    outputFile << separatorLine << '\n';
    for (const string &rec: records) {
        outputFile << rec << '\n';
    }
    outputFile.close();

    remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
    rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
}
*/

