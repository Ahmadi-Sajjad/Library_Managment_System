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

const string getRate(const string& p_sum, const string& p_count);

bool containsCaseInsensitive(const string& t_title, const string& search);

void TextBook::setMajor(const string& input) { this->major = input; }

bool TextBook::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_major) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setMajor(p_major);
    setSum(5);
    setCount(1);

    fstream inputFile("CSVs Files/Book/AddTextBook.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddTextBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Situation,Major,View,Borrow,Sum,Count\n";
            outputFileAdd << string(140, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << major << ","
                      << to_string(view) << ","
                      << to_string(borrow) << ","
                      << to_string(sum) << ","
                      << to_string(count) << "\n";

        outputFileAdd.close();
    }  else {
        return false;
    }

    string IDFilePath = "CSVs Files/Book/BIDs/" + bookID + ".csv";
    fstream outputFileIndividual(IDFilePath, ios::out);

    if (outputFileIndividual.is_open()) {
        outputFileIndividual << "TextBook,"
                             << bookID << ","
                             << title << ","
                             << writer << ","
                             << category << ","
                             << (publicationDate + ",")
                             << pages << ","
                             << "\n";

        outputFileIndividual << string(140, '-') << '\n';

        outputFileIndividual.close();
    } else {
        return false;
    }
return true;
}

bool TextBook::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_Major, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count) {

    bool pass = false;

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
            getline(ss, major,',' );
            getline(ss, view,',' );
            getline(ss, borrow,',' );
            getline(ss, sum,',' );
            getline(ss, count,',' );

            if (cleanString(BID) == cleanString(id)) {
                pass = true;
                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_Major->setText(QString::fromStdString(cleanString(major)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
                P_Sum->setText(QString::fromStdString(cleanString(sum)));
                P_Count->setText(QString::fromStdString(cleanString(count)));
            }
        }
        inputFile_TB.close();
    }

    return pass;
}

void TextBook::searchBook(const string &input, QTableWidget *tableWidget_TB) {
    tableWidget_TB->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Title" << "Writer" << "Category" << "Published"
            << "Pages" << "Situation" << "Major" << "Rating";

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

            if (containsCaseInsensitive(cleanString(title), input)) {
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
}

bool TextBook::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_major, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count) {
    bool deletion_succeeded = Book::deleteBook(BookID, "1");
    if (!deletion_succeeded) { return false; }
    setBookIDManual(BookID);
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setMajor(p_major);
    setView(p_view);
    setBorrow(p_borrow);
    setSum(stoi(cleanString(p_sum)));
    setCount(stoi(cleanString(p_count)));

    fstream inputFile("CSVs Files/Book/AddTextBook.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddTextBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Situation,Major,View,Borrow,Sum,Count\n";
            outputFileAdd << string(177, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << major << ","
                      << to_string(view) << ","
                      << to_string(borrow) << ","
                      << to_string(sum) << ","
                      << to_string(count) << "\n";

        outputFileAdd.close();
        return true;
    } else {
        return false;
    }
}


