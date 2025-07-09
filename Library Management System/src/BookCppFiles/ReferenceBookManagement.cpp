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

bool ReferenceBook::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setSum(5);
    setCount(1);

    fstream inputFile("CSVs Files/Book/AddReferenceBook.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddReferenceBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Available,View,Borrow,Sum,Count\n";
            outputFileAdd << string(116, '-') << '\n';
        }
        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << to_string(view) << ","
                      << to_string(borrow) << ","
                      << to_string(sum) << ","
                      << to_string(count) << "\n";
        outputFileAdd.close();
    } else {
        return false;
    }

    string IDFilePath = "CSVs Files/Book/BIDs/" + bookID + ".csv";
    fstream outputFileIndividual(IDFilePath, ios::out);
    if (outputFileIndividual.is_open()) {
        outputFileIndividual << "ReferenceBook,"
                             << bookID << ","
                             << title << ","
                             << writer << ","
                             << category << ","
                             << (publicationDate + ",")
                             << pages << ","
                             << "\n";
        outputFileIndividual << string(116, '-') << '\n';
        outputFileIndividual.close();
    } else {
        return false;
    }
    return true;
}

bool ReferenceBook::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count) {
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
            std::string id, title, writer, category, published, pages, situation, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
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
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
                P_Sum->setText(QString::fromStdString(cleanString(sum)));
                P_Count->setText(QString::fromStdString(cleanString(count)));
            }
        }
        inputFile_R.close();
    }
    return pass;
}

void ReferenceBook::searchBook(const string& input, QTableWidget *tableWidget_R) {
    tableWidget_R->setColumnCount(8);
    QStringList headers_R;
    headers_R << "ID" << "Title" << "Writer" << "Category" << "Published" << "Pages" << "Available" << "Rating";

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
            std::string id, title, writer, category, published, pages, situation, borrow, view, sum, count;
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

            if (containsCaseInsensitive(title, input)) {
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

bool ReferenceBook::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count) {
    bool pass = Book::deleteBook(BookID, "3");
    if(!pass) { return false; }
    setBookIDManual(BookID);
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setView(p_view);
    setBorrow(p_borrow);
    setSum(stoi(cleanString(p_sum)));
    setCount(stoi(cleanString(p_count)));

    fstream inputFile("CSVs Files/Book/AddReferenceBook.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddReferenceBook.csv", ios::app);

    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Available,View,Borrow,Sum,Count\n";
            outputFileAdd << string(156, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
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

